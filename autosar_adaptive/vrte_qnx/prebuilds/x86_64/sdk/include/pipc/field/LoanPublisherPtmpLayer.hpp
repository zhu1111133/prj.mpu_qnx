//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_FIELD_FIELDLOANPUBLISHERPTMPLAYER_HPP
#define PIPC_FIELD_FIELDLOANPUBLISHERPTMPLAYER_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/pub_sub/LoanPublisherPtmpLayer.hpp"
#include "pipc/utils/Expect.hpp"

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
class LoanPublisherPtmpLayer : public pub_sub::LoanPublisherPtmpLayer<NLoans, LoanPublisherPtmpLayer<NLoans>>
{
    using BaseClass = pub_sub::LoanPublisherPtmpLayer<NLoans, LoanPublisherPtmpLayer<NLoans>>;
    using LoanId    = loan::LoanId;
    template<typename T>
    using SamplePtr = loan::SamplePtr<T>;

public:
    /**
     * @brief Activate a subscriber.
     *
     * @return True if there were no active subscribers before activating one.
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
    bool activateSubscriberImpl(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                                uint32_t idx)
    {
        bool ret = BaseClass::activateSubscriberImpl(endpoint, idx);
        // isOffering is always true, because in this situation we have already receive()'d a subscription, means
        // startOffer was triggered.
        if (currentLoanId_.hasValue() && this->isOfferingSubscription_)
        {
            // Set the new subscriber as debitor that the callback can restitute the loan.
            this->getCreditor().addDebitors(currentLoanId_.value(), (1UL << idx));
            static_cast<void>(this->sendLoan(endpoint, currentLoanId_.value(), idx));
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
    inline ReturnCode sendData(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                               SamplePtr<TMsg>& samplePtr,
                               bool isOffering)
    {
        if (currentLoanId_.hasValue())
        {
            this->restitute(currentLoanId_->get(InternalDebitorIdx));
        }
        auto activeSubscribersWithFreeSlots = this->getActiveSubscribersWithFreeSlots(endpoint);
        currentLoanId_ = this->getCreditor().loan(samplePtr, activeSubscribersWithFreeSlots | InternalDebitorState);

        if (EXPECT_UNLIKELY(!(isOffering && this->isOfferingSubscription_)))
        {
            return ReturnCode::kServiceNotOffered;
        }

        uint64_t activeSubscribers{this->activeSubscribers_};

        if (!activeSubscribers)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_VERBOSE()
                << "PublisherPtmpLayer: No active subscriber available, not sending the sample to any subscriber.";
            // clang-format on
            return ReturnCode::kOk;
        }

        if (EXPECT_UNLIKELY(!activeSubscribersWithFreeSlots))
        {
            PIPC_LOG_WARN() << "PublisherPtmpLayer: No subscriber with free slots available, not sending the sample to "
                               "any subscriber.";
            return ReturnCode::kBusy;
        }

        if (activeSubscribers > activeSubscribersWithFreeSlots)
        {
            PIPC_LOG_WARN() << "PublisherPtmpLayer: Not all active subscribers have free slots available, sending the "
                               "sample only to subscriber with free slots available.";
        }

        return this->sendLoans(endpoint, currentLoanId_.value(), activeSubscribersWithFreeSlots);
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

private:
    /** @brief Use the MSB to set the field publisher as subscriber of its own for the initial update. */
    static constexpr uint64_t InternalDebitorState = (1UL << 63U);

    /** @brief Internal Debitor Index to identify the own Loans for Update. */
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE] This static_cast should not cause any data loss.
    static constexpr uint32_t InternalDebitorIdx{static_cast<uint32_t>(PIPC_MAX_USERS_PER_PROVIDER - 1U)};

    /** @brief The creditor logic. */
    utils::Optional<LoanId> currentLoanId_{};
};

} // namespace field
} // namespace pipc

#endif // PIPC_FIELD_FIELDLOANPUBLISHERPTMPLAYER_HPP
