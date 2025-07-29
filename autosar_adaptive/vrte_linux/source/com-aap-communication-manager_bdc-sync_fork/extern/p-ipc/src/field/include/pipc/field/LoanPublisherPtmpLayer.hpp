/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_FIELD_FIELDLOANPUBLISHERPTMPLAYER_HPP
#define PIPC_FIELD_FIELDLOANPUBLISHERPTMPLAYER_HPP

#include "pipc/pub_sub/LoanPublisherPtmpLayer.hpp"

namespace pipc
{
namespace field
{
/**
 * @brief Publisher implementation for loan-restitute messaging.
 *
 * Similar to the PublisherImpl for self-contained messages
 * with the following adaptions:
 * - Contains the creditor logic for managing loaned sample ptrs
 * - Holds a bitfield with the bit set for each valid subscriber in the list
 *   (used for initial debitor states when sending loans)
 *
 * @remark
 * Thread safety: Not thread-safe!
 * Operations modifying or reading from the endpoints must be protected by a
 * lock.
 * Operations related to restitutions can happen concurrently.
 *
 */
template<size_t NLoans>
class LoanPublisherPtmpLayer : public pub_sub::LoanPublisherPtmpLayer<NLoans>
{
    using BaseClass = pub_sub::LoanPublisherPtmpLayer<NLoans>;
    using LoanId    = loan::LoanId;
    template<typename T>
    using SamplePtr = loan::SamplePtr<T>;

public:
    /**
     * @brief @TODO
     *
     * @tparam NEndpoints
     * @tparam T0
     * @tparam T1
     * @tparam T2
     * @tparam T3
     * @tparam T4
     * @tparam T5
     * @tparam T6
     * @tparam T7
     * @param endpoint
     * @param idx
     * @return true
     * @return false
     */
    template<size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7>
    bool activateSubscriber(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint, size_t idx)
    {
        bool ret = BaseClass::activateSubscriber(endpoint, idx);
        // isOffering is always true, because in this situation we have already receive()'d a subscription, means
        // startOffer was triggered.
        if (currentLoanId_.hasValue() && this->isOfferingSubscription_)
        {
            // Set the new subscriber as debitor that the callback can restitute the loan.
            this->getCreditor().addDebitors(currentLoanId_.value(), (1UL << idx));

            auto currentDebitor  = currentLoanId_->get(idx);
            auto subscriberEntry = &endpoint.getEndpointEntries()[idx];

            auto ret = subscriberEntry->getEndpoint().sendDatagram(currentDebitor);
            if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
            {
                this->restitute(currentDebitor);
                // @TODO we need an error here.
                return false;
            }
        }
        // There was no active subscribers yet, but one was activated
        return ret;
    }

    /**
     * @brief Send a datagram to the subscribers.
     */
    template<typename TMsg,
             size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7>
    inline void sendData(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                         SamplePtr<TMsg>& samplePtr,
                         bool isOffering)
    {
        if (currentLoanId_.hasValue())
        {
            this->restitute(currentLoanId_->get(InternalDebitorIdx));
        }

        currentLoanId_ = this->getCreditor().loan(samplePtr, this->activeSubscribers_ | InternalDebitorState);
        if (EXPECT_UNLIKELY(!this->activeSubscribers_))
        {
            return;
        }

        if (EXPECT_LIKELY(isOffering && this->isOfferingSubscription_))
        {
            this->sendLoans(endpoint, currentLoanId_.value(), this->activeSubscribers_);
        }
    }

    /**
     * @brief Stop the subscription offer of the publisher.
     */
    template<typename TPtmpEndpoint>
    void stopOfferSubscription(TPtmpEndpoint& endpoint)
    {
        BaseClass::stopOfferSubscription(endpoint);

        if (currentLoanId_.hasValue())
        {
            this->restitute(currentLoanId_->get(InternalDebitorIdx));
            currentLoanId_.reset();
        }
    }

    /**
     * @brief Receive a message (from a subscriber).
     */
    template<size_t NLayer,
             typename TMsg,
             size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7>
    inline ReturnCode receive(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                              TMsg& pdu,
                              protocol::PtpEndpoint<T0, T1, T2, T3>& subscriber)
    {
        bool callSubscribersCbk = false;
        bool hasSubscribers     = false;
        {
            pub_sub::PublisherMsg reply;
            uint8_t msgIndex = pdu.payload().index();
            PIPC_LOG_DEBUG() << "PublisherPtmpLayer: Received a msg with id " << static_cast<size_t>(msgIndex)
                             << std::endl;
            switch (msgIndex)
            {
            case pub_sub::SubscriberMsgs::kSubscriptionIndication:
            {
                if (this->isOfferingSubscription_)
                {
                    reply.emplace<pub_sub::PublisherMsgs::SubscriptionAcknowledge>();
                    subscriber.send(reply);
                }
                callSubscribersCbk = this->activateSubscriber(endpoint, endpoint.idx(subscriber));
                hasSubscribers     = true;
                break;
            }
            case pub_sub::SubscriberMsgs::kUnsubscriptionIndication:
            {
                reply.emplace<pub_sub::PublisherMsgs::UnsubscriptionAcknowledge>();
                callSubscribersCbk = this->deactivateSubscriber(endpoint.idx(subscriber));
                hasSubscribers     = false;
                subscriber.send(reply);
                break;
            }
            default:
            {
                PIPC_LOG_ERROR() << "PublisherPtmpLayer: Received invalid subscriber message." << std::endl;
                return ReturnCode::kInvalidSubscriptionMsg;
            }
            }
        }
        // The call should be done out the mutex lock
        // TODO: Potential race condition between SD thread and endpoint disconnect!
        if (this->hasSubscribersCbk_ && callSubscribersCbk)
        {
            this->hasSubscribersCbk_(hasSubscribers);
        }

        return ReturnCode::kOk;
    }

private:
    /** @brief Use the MSB to set the field publisher as subscriber of its own for the initial update. */
    static constexpr uint64_t InternalDebitorState = (1UL << 63U);

    /** @brief Internal Debitor Index to identify the own Loans for Update. */
    static constexpr size_t InternalDebitorIdx = PIPC_MAX_USERS_PER_PROVIDER - 1U;

    /** @brief The creditor logic. */
    utils::Optional<LoanId> currentLoanId_;
};

} // namespace field
} // namespace pipc

#endif // PIPC_FIELD_FIELDLOANPUBLISHERPTMPLAYER_HPP
