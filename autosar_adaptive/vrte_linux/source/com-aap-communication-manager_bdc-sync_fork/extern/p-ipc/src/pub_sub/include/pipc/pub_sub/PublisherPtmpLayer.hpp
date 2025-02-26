/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PUB_SUB_PUBLISHERPTMPLAYER_HPP
#define PIPC_PUB_SUB_PUBLISHERPTMPLAYER_HPP

#include "PublisherMsg.hpp"
#include "SubscriberMsg.hpp"
#include "pipc/Logger.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/EndpointId.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Expect.hpp"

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
 * @todo
 * onNotification needs to be implemented (unsubscribe upon disconnect).
 */
class PublisherPtmpLayer : public protocol::DefaultLayer
{
public:
    using HasSubscribersCmd = utils::Command<void*, void(void*, bool)>;
    using PayloadRx         = SubscriberMsg;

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
    bool activateSubscriber(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>&, size_t idx)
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
    inline bool deactivateSubscriber(size_t idx)
    {
        uint64_t bitmask = (1UL << idx);
        if (activeSubscribers_ & bitmask)
        {
            activeSubscribers_ = (activeSubscribers_ & ~bitmask);
            // The last subscriber was deactivated
            return (activeSubscribers_ == 0UL);
        }
        return false;
    }

    /**
     * @brief Function used to check if there are any active subscribers
     */
    bool hasSubscribers()
    {
        return (activeSubscribers_ != 0UL);
    }

    /**
     * @brief Set a callback to be invoked when the publisher has subscribers.
     */
    void registerHasSubscribersCbk(const HasSubscribersCmd& callback)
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
            PublisherMsg msg;
            msg.emplace<PublisherMsgs::SubscriptionAcknowledge>();
            auto activeSubscribers  = activeSubscribers_;
            protocol::EndpointId id = 0;
            while (activeSubscribers)
            {
                if (activeSubscribers & 1U)
                {
                    auto subscriber = endpoint.get(id);
                    subscriber->send(msg);
                }
                activeSubscribers >>= 1U;
                id = static_cast<protocol::EndpointId>(id + 1U);
            }
            isOfferingSubscription_ = true;
        }
    }

    /**
     * @brief Stop the subscription offer of the publisher.
     *
     */
    template<typename TPtmpEndpoint>
    void stopOfferSubscription(TPtmpEndpoint& endpoint)
    {
        if (isOfferingSubscription_)
        {
            PublisherMsg msg;
            msg.emplace<PublisherMsgs::UnsubscriptionNotification>();
            auto activeSubscribers  = activeSubscribers_;
            protocol::EndpointId id = 0;
            while (activeSubscribers)
            {
                if (activeSubscribers & 1U)
                {
                    auto subscriber = endpoint.get(id);
                    subscriber->send(msg);
                }
                activeSubscribers >>= 1U;
                id = static_cast<protocol::EndpointId>(id + 1U);
            }
            isOfferingSubscription_ = false;
        }
    }

    /**
     * We need this method because there are onNotifications with different parameters
     */
    template<size_t NLayer, typename TPtmpEndpoint>
    constexpr void onNotification(TPtmpEndpoint& endpoint, StateChange change)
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
            PIPC_LOG_INFO() << "Deactivated subscriber " << static_cast<uint32_t>(subscriberIdx) << " due to disconnect"
                            << std::endl;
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
        {
            PublisherMsg reply;
            uint8_t msgIndex = pdu.payload().index();
            PIPC_LOG_DEBUG() << "PublisherPtmpLayer: Received a msg with id " << static_cast<size_t>(msgIndex)
                             << std::endl;
            switch (msgIndex)
            {
            case SubscriberMsgs::kSubscriptionIndication:
            {
                if (isOfferingSubscription_)
                {
                    reply.emplace<PublisherMsgs::SubscriptionAcknowledge>();
                    subscriber.send(reply);
                }
                callSubscribersCbk = activateSubscriber(endpoint, endpoint.idx(subscriber));
                hasSubscribers     = true;
                break;
            }
            case SubscriberMsgs::kUnsubscriptionIndication:
            {
                reply.emplace<PublisherMsgs::UnsubscriptionAcknowledge>();
                callSubscribersCbk = deactivateSubscriber(endpoint.idx(subscriber));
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
        if (hasSubscribersCbk_ && callSubscribersCbk)
        {
            hasSubscribersCbk_(hasSubscribers);
        }

        return ReturnCode::kOk;
    }

    /**
     * @brief Send a datagram to the subscribers.
     *
     * @remark
     * Data messages are only sent to subscribers, which are actively subscribed.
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
                         const TMsg& msg,
                         bool isOffering)
    {
        if (EXPECT_UNLIKELY(!isOffering))
        {
            PIPC_LOG_WARN() << "PublisherPtmpLayer: Tried to send an event while not offering subscription."
                            << std::endl;
            return;
        }

        auto activeSubscribers = this->activeSubscribers_;
        if (EXPECT_UNLIKELY(!activeSubscribers))
        {
            return;
        }

        auto subscriberEntry = &endpoint.getEndpointEntries()[0];
        do
        {
            if (activeSubscribers & 1UL)
            {
                auto ret = subscriberEntry->getEndpoint().sendDatagram(msg);
                if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
                {
                    PIPC_LOG_ERROR() << "Error sending to socket: " << ToString(ret) << std::endl;
                    // std::abort();
                }
            }
            subscriberEntry++;
            activeSubscribers >>= 1UL;
        } while (activeSubscribers != 0UL);
    }

protected:
    /**
     * @brief Callback invoked when the publisher has subscribers.
     *
     * This callback is invoked everytime the no. of subscribers
     * changes from none to some or vice versa.
     */
    HasSubscribersCmd hasSubscribersCbk_;
    /**
     * @brief Bitmask with each bit set for an active subscriber.
     */
    uint64_t activeSubscribers_{0};
    /** @brief Flag whether the publisher is currently offering subscription. */
    bool isOfferingSubscription_{true};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_PUBLISHERPTMPLAYER_HPP
