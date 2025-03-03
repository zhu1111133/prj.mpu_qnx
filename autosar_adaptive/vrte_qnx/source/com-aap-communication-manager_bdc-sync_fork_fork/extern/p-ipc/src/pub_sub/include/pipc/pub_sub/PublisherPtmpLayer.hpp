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

#ifndef PIPC_PUB_SUB_PUBLISHERPTMPLAYER_HPP
#define PIPC_PUB_SUB_PUBLISHERPTMPLAYER_HPP

#include "PublisherMsg.hpp"
#include "SubscriberMsg.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/EndpointId.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Expect.hpp"

#include <limits>
#include <type_traits>

namespace pipc
{
namespace pub_sub
{
/**
 * @brief PublisherPtmpLayer for all publishers.
 *
 * Contains the following type-independent elements:
 * - Subscription handling
 * - The subscriber bitmask
 * - State management of the Publisher
 * - Base functions for sending data of type T
 *
 * @tparam TPublisherImplementation Child class on which the required methods get called.
 * If none provided, the class will use its own methods: (de)activateSubscriber.
 *
 * @todo
 * onNotification needs to be implemented (unsubscribe upon disconnect).
 */
template<class TPublisherImplementation = void>
class PublisherPtmpLayer : public protocol::DefaultLayer
{
public:
    using HasSubscribersCmd       = utils::Command<void(utils::Placeholder&, bool)>;
    using PayloadRx               = SubscriberMsg;
    using PublisherImplementation = typename std::
        conditional<std::is_void<TPublisherImplementation>::value, PublisherPtmpLayer, TPublisherImplementation>::type;

    /**
     * @brief Activate a subscriber.
     *
     * Redirects to the class implementation.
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
    bool activateSubscriber(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint, uint32_t idx)
    {
        return static_cast<PublisherImplementation*>(this)->activateSubscriberImpl(endpoint, idx);
    }

    /**
     * @brief Deactivate a subscriber.
     *
     * Redirects to the class implementation.
     *
     * @return True if the last subscriber was deactivated.
     */
    inline bool deactivateSubscriber(uint32_t idx)
    {
        return static_cast<PublisherImplementation*>(this)->deactivateSubscriberImpl(idx);
    }

    /**
     * @brief Function used to check if there are any active subscribers
     */
    bool hasSubscribers() const
    {
        return (activeSubscribers_ != 0UL);
    }

    /**
     * @brief Set a callback to be invoked when the publisher has subscribers.
     */
    void registerHasSubscribersCbk(HasSubscribersCmd callback)
    {
        hasSubscribersCbk_ = callback;
    }

    /**
     * @brief Unregister the hasSubscribers callback.
     */
    void unregisterHasSubscribersCbk()
    {
        hasSubscribersCbk_.reset();
    }

    /**
     * @brief Start the subscription offer of the publisher.
     */
    template<typename TPtmpEndpoint>
    void startOfferSubscription(TPtmpEndpoint& endpoint)
    {
        if (!isOfferingSubscription_)
        {
            uint64_t activeSubscribers = activeSubscribers_;
            protocol::EndpointId id    = 0U;
            protocol::EndpointId incrementalId{1U};
            auto nEndPoints = endpoint.getEndpointEntries().size();
            while (activeSubscribers && (id < nEndPoints)
                   && (id <= (std::numeric_limits<protocol::EndpointId>::max() - incrementalId)))
            {
                if ((activeSubscribers & 1U) != 0U)
                {
                    // The former check (id < nEndPoints) ensures that subscriber cannot become nullptr.
                    auto subscriber = endpoint.get(id);
                    sendSubscriptionAcknowledgement(*subscriber);
                }
                activeSubscribers >>= 1U;
                id = static_cast<protocol::EndpointId>(id + incrementalId);
            }
            isOfferingSubscription_ = true;
        }
    }

    /**
     * @brief Stop the subscription offer of the publisher.
     */
    template<typename TPtmpEndpoint>
    void stopOfferSubscription(TPtmpEndpoint& endpoint)
    {
        if (isOfferingSubscription_)
        {
            PublisherMsg msg;
            static_cast<void>(msg.emplace<PublisherMsgs::UnsubscriptionNotification>());
            uint64_t activeSubscribers = activeSubscribers_;
            protocol::EndpointId id    = 0U;
            protocol::EndpointId incrementalId{1U};
            auto nEndPoints = endpoint.getEndpointEntries().size();
            while (activeSubscribers && (id < nEndPoints)
                   && (id <= (std::numeric_limits<protocol::EndpointId>::max() - incrementalId)))
            {
                if ((activeSubscribers & 1U) != 0U)
                {
                    // The former check (id < nEndPoints) ensures that subscriber cannot become nullptr.
                    auto subscriber = endpoint.get(id);
                    sendMessage(*subscriber, msg);
                }
                activeSubscribers >>= 1U;
                id = static_cast<protocol::EndpointId>(id + incrementalId);
            }
            isOfferingSubscription_ = false;
        }
    }

    /**
     * We need this method because there are onNotifications with different parameters
     */
    template<size_t NLayer, typename TPtmpEndpoint>
    static constexpr void onNotification(TPtmpEndpoint& endpoint, StateChange change)
    {
        protocol::ForwardNotification<NLayer>(endpoint, change);
    }

    /**
     * Process notifications from:
     *  - Provider Endpoint disconnect
     *  - Provider Ptmp Layer received messages
     * If this version of onNotification is called with StateChange::kInvalid, then the subscriber must be
     * deactivated
     */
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
            bool callSubscribersCbk = deactivateSubscriber(subscriberIdx);
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_INFO() << "Deactivated subscriber " << static_cast<uint32_t>(subscriberIdx) << " due to disconnect";
            // clang-format on
            if (hasSubscribersCbk_ && callSubscribersCbk)
            {
                hasSubscribersCbk_(false);
            }
        }

        protocol::ForwardNotification<NLayer>(endpoint, change, subscriber);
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
        ReturnCode returnCode   = ReturnCode::kOk;
        {
            SubscriberMsg& subscriberMsg = pdu.payload();
            uint8_t msgIndex             = subscriberMsg.index();
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_DEBUG() << "PublisherPtmpLayer: Received a msg with id " << static_cast<size_t>(msgIndex);
            // clang-format on

            SubscriberMsgs::Type type{static_cast<SubscriberMsgs::Type>(msgIndex)};
            switch (type)
            {
            case SubscriberMsgs::Type::kSubscriptionIndication:
            {
                handleReceivedMaxSampleCountOfSubscriber(subscriber, subscriberMsg);
                if (isOfferingSubscription_)
                {
                    sendSubscriptionAcknowledgement(subscriber);
                }
                callSubscribersCbk = activateSubscriber(endpoint, endpoint.idx(subscriber));
                hasSubscribers     = true;
                break;
            }
            case SubscriberMsgs::Type::kUnsubscriptionIndication:
            {
                PublisherMsg reply;
                static_cast<void>(reply.emplace<PublisherMsgs::UnsubscriptionAcknowledge>());
                callSubscribersCbk = deactivateSubscriber(endpoint.idx(subscriber));
                hasSubscribers     = false;
                sendMessage(subscriber, reply);
                break;
            }
            default:
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "PublisherPtmpLayer: Received invalid subscriber message." ;
                // clang-format on
                returnCode = ReturnCode::kInvalidSubscriptionMsg;
                break;
            }
            }
        }
        if (hasSubscribersCbk_ && callSubscribersCbk)
        {
            hasSubscribersCbk_(hasSubscribers);
        }

        return returnCode;
    }

    /**
     * @brief Send a datagram to the subscribers.
     *
     * @remark
     * Data messages are only sent to subscribers, which are actively subscribed.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 13, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
    // clang-format on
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
                               const TMsg& msg,
                               bool isOffering)
    {
        if (EXPECT_UNLIKELY(!isOffering))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_WARN() << "PublisherPtmpLayer: Tried to send an event while not offering subscription.";
            // clang-format on
            return ReturnCode::kServiceNotOffered;
        }

        auto activeSubscribers = this->activeSubscribers_;
        if (EXPECT_UNLIKELY(!activeSubscribers))
        {
            return ReturnCode::kOk;
        }

        auto subscriberEntry = &endpoint.getEndpointEntries()[0];
        do
        {
            if (activeSubscribers & 1UL)
            {
                auto ret = subscriberEntry->getEndpoint().sendDatagram(msg);
                if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
                {
                    // clang-format off
                    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                    PIPC_LOG_ERROR() << "Error sending to socket: " << ToString(ret) ;
                    // clang-format on
                }
            }
            subscriberEntry++;
            activeSubscribers >>= 1UL;
        } while (activeSubscribers != 0UL);

        return ReturnCode::kOk;
    }

protected:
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
    bool activateSubscriberImpl(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>&, uint32_t idx)
    {
        uint64_t previousActiveSubscribers = activeSubscribers_;
        activeSubscribers_                 = (previousActiveSubscribers | (1UL << idx));
        // There was no active subscribers yet, but one was activated
        return (previousActiveSubscribers == 0UL);
    }

    /**
     * @brief Deactivate a subscriber.
     *
     * Also checks if the subscriber was already deactivated.
     * This could happen if deactivateSubscriber is called for an already unsubscribed subscriber,
     * which was disconnected.
     *
     * @return True if the last subscriber was deactivated.
     */
    inline bool deactivateSubscriberImpl(uint32_t idx)
    {
        uint64_t bitmask = (1UL << idx);
        if ((activeSubscribers_ & bitmask) != 0U)
        {
            activeSubscribers_ = (activeSubscribers_ & ~bitmask);
            // The last subscriber was deactivated
            return (activeSubscribers_ == 0UL);
        }
        return false;
    }

    /** @brief Send Subscription Indication message to the endpoint. */
    template<typename T0, typename T1, typename T2, typename T3>
    void sendSubscriptionAcknowledgement(PtpEndpoint<T0, T1, T2, T3>& subscriber)
    {
        PublisherMsg msg;
        static_cast<void>(msg.emplace<PublisherMsgs::SubscriptionAcknowledge>(
            {static_cast<PublisherImplementation*>(this)->getMaxSampleCountForSubscriptionAcknowledgementImpl(
                subscriber)}));
        sendMessage(subscriber, msg);
    }

    /**
     * @brief Returns the Subscriber's MaxSampleCount.
     *
     * Represents the CRTP Implementation of getMaxSampleCountForSubscriptionAcknowledgementImpl and returns 1UL for
     * this layer. Its not used for non shm communication.
     */
    template<typename T0, typename T1, typename T2, typename T3>
    size_t getMaxSampleCountForSubscriptionAcknowledgementImpl(protocol::PtpEndpoint<T0, T1, T2, T3>&)
    {
        return 1UL;
    }

    /**
     * @brief Sets the MaxSampleCount for the subscriber.
     */
    template<typename T0, typename T1, typename T2, typename T3>
    void handleReceivedMaxSampleCountOfSubscriber(protocol::PtpEndpoint<T0, T1, T2, T3>& subscriber, SubscriberMsg& msg)
    {
        static_cast<PublisherImplementation*>(this)->handleReceivedMaxSampleCountOfSubscriberImpl(subscriber, msg);
    }

    /**
     * @brief Handles the required max Sample Count of the Subscriber.
     *
     * Represents the CRTP Implementation of handleReceivedMaxSampleCountOfSubscriberImpl and does nothing for this
     * layer. Its not used for non shm communication.
     */
    template<typename T0, typename T1, typename T2, typename T3>
    void handleReceivedMaxSampleCountOfSubscriberImpl(protocol::PtpEndpoint<T0, T1, T2, T3>&, SubscriberMsg&)
    {
        // nothing to do here.
    }

    /**
     * @brief Helper function for sending a message and for logging a error.
     */
    template<typename T0, typename T1, typename T2, typename T3, typename TMessage>
    void sendMessage(protocol::PtpEndpoint<T0, T1, T2, T3>& subscriber, TMessage& msg)
    {
        auto ret = subscriber.send(msg);
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "PublisherPtmpLayer: Error during transmission! " << ToString(ret) ;
            // clang-format on
        }
    }

    /**
     * @brief Callback invoked when the publisher has subscribers.
     *
     * This callback is invoked everytime the no. of subscribers
     * changes from none to some or vice versa.
     */
    HasSubscribersCmd hasSubscribersCbk_{};

    /**
     * @brief Bitmask with each bit set for an active subscriber.
     */
    uint64_t activeSubscribers_{0U};
    /** @brief Flag whether the publisher is currently offering subscription. */
    bool isOfferingSubscription_{true};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_PUBLISHERPTMPLAYER_HPP
