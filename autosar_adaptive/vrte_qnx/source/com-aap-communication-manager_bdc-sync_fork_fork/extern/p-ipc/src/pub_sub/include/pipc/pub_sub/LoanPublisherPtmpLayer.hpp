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

#ifndef PIPC_PUB_SUB_LOANPUBLISHERPTMPLAYER_HPP
#define PIPC_PUB_SUB_LOANPUBLISHERPTMPLAYER_HPP

#include "PublisherPtmpLayer.hpp"
#include "SubscriberPublicState.hpp"
#include "pipc/Config.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/Creditor.hpp"
#include "pipc/logger/Logger.hpp"

#include <limits>

namespace pipc
{
namespace pub_sub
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
 * @tparam TPublisherImplementation The class used for PublisherPtmpLayer's static polymorphism.
 * A conditional is used to determine whether the current or a child class should be used for CRTP.
 *
 * @remark
 * Thread safety: Not thread-safe!
 * Operations modifying or reading from the endpoints must be protected by a
 * lock.
 * Operations related to restitutions can happen concurrently.
 *
 */
template<size_t MaxLoans, class TPublisherImplementation = void>
class LoanPublisherPtmpLayer : public std::conditional<std::is_void<TPublisherImplementation>::value,
                                                       PublisherPtmpLayer<LoanPublisherPtmpLayer<MaxLoans>>,
                                                       PublisherPtmpLayer<TPublisherImplementation>>::type
{
    using Creditor = loan::Creditor<MaxLoans>;
    using LoanId   = loan::LoanId;
    template<typename T>
    using SamplePtr   = loan::SamplePtr<T>;
    using StateChange = protocol::LayerStateChange;

public:
    /**
     * We need this method because there are onNotifications with different parameters.
     */
    template<size_t NLayer, typename TPtmpEndpoint>
    static constexpr void onNotification(TPtmpEndpoint& endpoint, StateChange change)
    {
        protocol::ForwardNotification<NLayer>(endpoint, change);
    }

    /**
     * Process notifications from:
     *  - Provider Endpoint disconnect.
     *  - Provider Ptmp Layer received messages.
     * If this version of onNotification is called with StateChange::kInvalid, then the subscriber must be deactivated.
     */
    /* RULECHECKER_comment(1, 13, check_member_function_missing_static, "using class members in this function.", false); */
    template<size_t NLayer,
             size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7>
    inline void onNotification(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                               StateChange change,
                               protocol::PtpEndpoint<T0, T1, T2, T3>& subscriber)
    {
        if (change == StateChange::kInvalid)
        {
            auto subscriberIdx      = endpoint.idx(subscriber);
            bool callSubscribersCbk = this->deactivateSubscriber(subscriberIdx);
            creditor_.reclaim(static_cast<loan::DebitorId>(subscriberIdx));
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_INFO() << "Deactivated subscriber " << static_cast<uint32_t>(subscriberIdx) << " due to disconnect";
            // clang-format on
            if (this->hasSubscribersCbk_ && callSubscribersCbk)
            {
                this->hasSubscribersCbk_(false);
            }
        }

        protocol::ForwardNotification<NLayer>(endpoint, change, subscriber);
    }

    /** @brief Forward a restitution to the creditor logic. */
    constexpr ReturnCode restitute(LoanId loanId)
    {
        return creditor_.restitute(loanId);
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
        if (EXPECT_UNLIKELY(!isOffering || !this->isOfferingSubscription_))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_WARN() << "PublisherPtmpLayer: Tried to send an event while not offering subscription.";
            // clang-format on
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

        auto activeSubscribersWithFreeSlots = getActiveSubscribersWithFreeSlots(endpoint);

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

        auto loanId = creditor_.loan(samplePtr, activeSubscribersWithFreeSlots);
        return sendLoans(endpoint, loanId, activeSubscribersWithFreeSlots);
    }

    /**
     * @brief Returns the Subscriber's MaxSampleCount.
     *
     * Represents the CRTP Implementation of getMaxSampleCountForSubscriptionAcknowledgementImpl and returns the max
     * sample count of the subscriber.
     */
    template<typename T0, typename T1, typename T2, typename T3>
    size_t getMaxSampleCountForSubscriptionAcknowledgementImpl(protocol::PtpEndpoint<T0, T1, T2, T3>& subscriber)
    {
        return subscriber.template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().maxSampleCount().get();
    }

    /**
     * @brief Handles the required max Sample Count of the Subscriber.
     *
     * Represents the CRTP Implementation of handleReceivedMaxSampleCountOfSubscriberImpl and sets the supported max
     * sample count based on the request of the subscriber. The max sample count is modified, if necessary e.g. its not
     * supported.
     */
    template<typename T0, typename T1, typename T2, typename T3>
    void handleReceivedMaxSampleCountOfSubscriberImpl(protocol::PtpEndpoint<T0, T1, T2, T3>& subscriber,
                                                      SubscriberMsg& msg)
    {
        size_t maxSampleCount = utils::Get<static_cast<size_t>(SubscriberMsgs::Type::kSubscriptionIndication)>(msg)
                                    .maxSampleCount;

        static_cast<void>(
            subscriber.template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().maxSampleCount().set(
                maxSampleCount));
    }

    /** @brief Get the creditor. */
    Creditor& getCreditor()
    {
        return creditor_;
    }

protected:
    /**
     * @brief Get all active Subscribers with free Slots.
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
    uint64_t getActiveSubscribersWithFreeSlots(
        protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint)
    {
        uint64_t activeSubscribers       = this->activeSubscribers_;
        uint64_t subscriberWithFreeSlots = 0UL;
        uint64_t i                       = 0UL;

        while (activeSubscribers > 0UL)
        {
            if (activeSubscribers & 1UL)
            {
                if (endpoint.getEndpointEntries()[i].getEndpoint().getAppLayer().isSampleCountLimitNotReached())
                {
                    subscriberWithFreeSlots |= (1UL << i);
                }
                else
                {
                    // clang-format off
                    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                    PIPC_LOG_WARN() << "PublisherPtmpLayer: A subscribers sample queue is full. Can not send the "
                                       "sample to this subscriber, skipping this subscriber.";
                    // clang-format on
                }
            }
            activeSubscribers >>= 1UL;
            i++;
        }
        return subscriberWithFreeSlots;
    }

    /**
     * @brief Send a Loan to the subscribers.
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
    inline ReturnCode sendLoan(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                               LoanId& loanId,
                               uint32_t subscriberIdx)
    {
        auto subscriberEntry = &endpoint.getEndpointEntries()[subscriberIdx];

        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_VERBOSE() << "LoanPublisherPtmpLayer: Sending loan to subscriber no. " << subscriberIdx ;
        // clang-format on

        auto ret = subscriberEntry->getEndpoint().sendDatagram(loanId.get(subscriberIdx));
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "LoanPublisherPtmpLayer: Error sending to socket: " << ToString(ret) ;
            // clang-format on
            static_cast<void>(restitute(loanId.get(subscriberIdx)));
            return ret;
        }
        else
        {
            // The incrementation is done in the else branch, that if ret != kOk equals true does not restitute with
            // an incremented SampleCount. Another option would be to increment, sendDatagram and then, if false,
            // decrement. But this is not nice.
            subscriberEntry->getEndpoint()
                .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
                .incrementCurrentSampleCount();
            return ReturnCode::kOk;
        }
    }

    /**
     * @brief Send a Loan to the subscribers.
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
    inline ReturnCode sendLoans(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                                LoanId& loanId,
                                uint64_t activeSubscribers)
    {
        uint32_t i{0U};
        ReturnCode result{ReturnCode::kOk};

        do
        {
            if ((activeSubscribers & 1UL) != 0U)
            {
                auto resultSendLoan = sendLoan(endpoint, loanId, i);
                if (result == ReturnCode::kOk)
                {
                    result = resultSendLoan;
                }
            }
            activeSubscribers >>= 1UL;
            i++;
        } while ((activeSubscribers != 0UL) && (i <= NEndpoints));

        return result;
    }

private:
    /** @brief The creditor logic. */
    Creditor creditor_{};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANPUBLISHERPTMPLAYER_HPP
