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

#ifndef PIPC_PUB_SUB_SUBSCRIBERPTPLAYER_HPP
#define PIPC_PUB_SUB_SUBSCRIBERPTPLAYER_HPP

#include "PublisherMsg.hpp"
#include "SubscriberInternalState.hpp"
#include "SubscriberMsg.hpp"
#include "SubscriberPublicState.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/queue/DeferredWriter.hpp"
#include "pipc/utils/Command.hpp"

#include <mutex>

namespace pipc
{
namespace pub_sub
{
/**
 * @brief SubscriberPtpLayer for all subscribers.
 *
 * This layer is the app layer for pub_sub component subscriber part.
 *
 * @todo
 * Do we call subscriptionStateChangeHandler only upon receiving notifications and
 * messages, or also in requestActivation and requestDeactivation?
 *
 * @todo
 * Reconsider thread-safe handling in the layers altogether. It might make more sense to wrap the
 * endpoint's receive function into a mutex and add onNotification in endpoint,
 * which locks the same mutex (for notifications coming from the runtime).
 */
template<class TSubscriberImplementation = void>
class SubscriberPtpLayer : public protocol::DefaultLayer
{
    using SubscriberImplementation = typename std::conditional<std::is_void<TSubscriberImplementation>::value,
                                                               SubscriberPtpLayer<>,
                                                               TSubscriberImplementation>::type;

public:
    using PayloadRx = PublisherMsg;

    /**
     * @brief Initialize the layer.
     */
    void init()
    {
        state_             = SubscriberInternalState::kInvalid;
        subscriptionState_ = SubscriberPublicState::kNotSubscribed;
    }

    /** @brief Get the internal state. */
    SubscriberInternalState getState() const
    {
        return state_;
    };

    /** @brief Get the public subscription state. */
    inline SubscriberPublicState getSubscriptionState() const
    {
        return subscriptionState_;
    }

    /** @brief Process a state change from the session layer. */
    template<size_t N, typename... TLayers>
    inline void onNotification(PtpEndpoint<TLayers...>& endpoint, StateChange change)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "SubscriberPtpLayer: Received notification " << protocol::ToString(change) ;
        // clang-format on
        // We were not connected yet
        if (state_ == SubscriberInternalState::kInvalid)
        {
            // We are able to request a connection now
            if (change == StateChange::kIdle)
            {
                // Check if we want to subscribe, in that case trigger an
                // immediate connection request
                if (subscriptionState_ == SubscriberPublicState::kSubscriptionPending)
                {
                    // clang-format off
                    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                    PIPC_LOG_DEBUG() << "SubscriberPtpLayer: Requesting connection" ;
                    // clang-format on
                    static_cast<void>(endpoint.template getLayer<N - 1U>().template requestActivation<N - 1U>(endpoint));
                }
            }
            // We are are successfully connected
            else if (change == StateChange::kValid)
            {
                state_ = SubscriberInternalState::kNotSubscribed;
                if (subscriptionState_ == SubscriberPublicState::kSubscriptionPending)
                {
                    // clang-format off
                    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                    PIPC_LOG_DEBUG() << "SubscriberPtpLayer: Sending subscription request" ;
                    // clang-format on
                    state_             = SubscriberInternalState::kSubscriptionPending;
                    subscriptionState_ = SubscriberPublicState::kSubscriptionPending;
                    static_cast<void>(this->sendSubscriptionIndication<N>(endpoint));
                }
            }
        }
        // We were connected and possibly also subscribed
        else
        {
            if (change == StateChange::kInvalid)
            {
                state_ = SubscriberInternalState::kInvalid;
                if (subscriptionState_ == SubscriberPublicState::kSubscribed)
                {
                    // clang-format off
                    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                    PIPC_LOG_DEBUG() << "SubscriberPtpLayer: Switching to subscription pending" ;
                    // clang-format on
                    subscriptionState_ = SubscriberPublicState::kSubscriptionPending;
                    auto& callback     = subscriptionStateChangeCbk_.read();
                    if (callback)
                    {
                        callback(subscriptionState_);
                    }
                }
            }
            else
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "SubscriberPtpLayer: Unexpected ConnectionIdle notification while already connected";
                // clang-format on
            }
        }
    }

    /** @brief Subscribe to the publisher. */
    template<size_t N, typename... TLayers>
    ReturnCode requestActivation(PtpEndpoint<TLayers...>& endpoint)
    {
        ReturnCode returnCode;
        switch (state_)
        {
        case SubscriberInternalState::kSubscribed:
        case SubscriberInternalState::kSubscriptionPending:
        {
            returnCode = ReturnCode::kOk;
            break;
        }
        case SubscriberInternalState::kNotSubscribed:
        case SubscriberInternalState::kUnsubscriptionPending:
        {
            state_             = SubscriberInternalState::kSubscriptionPending;
            subscriptionState_ = SubscriberPublicState::kSubscriptionPending;
            returnCode         = this->sendSubscriptionIndication<N>(endpoint);
            break;
        }
        case SubscriberInternalState::kInvalid:
        default:
        {
            // Even if we aren't permitted to connect, we are officially pending
            subscriptionState_ = SubscriberPublicState::kSubscriptionPending;
            // Try to initiate a connection now
            returnCode = (endpoint.template getLayer<N - 1U>().template requestActivation<N - 1U>(endpoint));
            break;
        }
        }
        return returnCode;
    }

    /** @brief Unsubscribe from the publisher. */
    template<size_t N, typename... TLayers>
    ReturnCode requestDeactivation(PtpEndpoint<TLayers...>& endpoint)
    {
        switch (state_)
        {
        case SubscriberInternalState::kSubscribed:
        case SubscriberInternalState::kSubscriptionPending:
        {
            Message<SubscriberMsg, N, TLayers...> pdu;
            static_cast<void>(pdu.payload().template emplace<SubscriberMsgs::UnsubscriptionIndication>());
            auto resultSend    = endpoint.send(pdu);
            state_             = SubscriberInternalState::kUnsubscriptionPending;
            subscriptionState_ = SubscriberPublicState::kNotSubscribed;
            if (resultSend != ReturnCode::kOk)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "SubscriberPtpLayer: could not sent UnsubscriptionIndication: "
                                 << ToString(resultSend) ;
                // clang-format on
                return resultSend;
            }

            break;
        }
        case SubscriberInternalState::kNotSubscribed:
        case SubscriberInternalState::kUnsubscriptionPending:
        {
            break;
        }
        case SubscriberInternalState::kInvalid:
        default:
        {
            // Even if we aren't permitted to connect, we are officially pending
            subscriptionState_ = SubscriberPublicState::kNotSubscribed;
            break;
        }
        }
        return ReturnCode::kOk;
    }

    /** @brief Receive a message (from the publisher). */
    template<size_t NLayer, typename... TLayers>
    inline ReturnCode receive(PtpEndpoint<TLayers...>&, Message<PayloadRx, NLayer, TLayers...>& pdu)
    {
        auto oldSubscriptionState  = subscriptionState_;
        bool msgUnderstood         = false;
        PublisherMsg& publisherMsg = pdu.payload();
        auto msgIndex              = publisherMsg.index();
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "SubscriberPtpLayer: Received a message with idx " << static_cast<size_t>(msgIndex);
        // clang-format on
        if (state_ == SubscriberInternalState::kSubscriptionPending)
        {
            if (msgIndex == static_cast<uint8_t>(PublisherMsgs::Type::kSubscriptionAcknowledge))
            {
                handleReceivedMaxSampleCount(publisherMsg);
                msgUnderstood      = true;
                state_             = SubscriberInternalState::kSubscribed;
                subscriptionState_ = SubscriberPublicState::kSubscribed;
            }
            // Due to asynchronous messaging we could get an acknowledge of a previous unsubscription indication
            else if (msgIndex == static_cast<uint8_t>(PublisherMsgs::Type::kUnsubscriptionAcknowledge))
            {
                msgUnderstood = true;
            }
        }
        else if (state_ == SubscriberInternalState::kUnsubscriptionPending)
        {
            if (msgIndex == static_cast<uint8_t>(PublisherMsgs::Type::kUnsubscriptionAcknowledge))
            {
                msgUnderstood = true;
                state_        = SubscriberInternalState::kNotSubscribed;
            }
        }
        else if (state_ == SubscriberInternalState::kSubscribed)
        {
            if (msgIndex == static_cast<uint8_t>(PublisherMsgs::Type::kUnsubscriptionNotification))
            {
                msgUnderstood      = true;
                state_             = SubscriberInternalState::kSubscriptionPending;
                subscriptionState_ = SubscriberPublicState::kSubscriptionPending;
            }
        }

        if (oldSubscriptionState != subscriptionState_)
        {
            auto& callback = subscriptionStateChangeCbk_.read();
            if (callback)
            {
                callback(subscriptionState_);
            }
        }

        if (!msgUnderstood)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "SubscriberPtpLayer: Couldn't understand publisher message (internal state "
                             << static_cast<size_t>(state_) << ", publisher message " << static_cast<size_t>(msgIndex)
                             << ")" ;
            // clang-format on
            return ReturnCode::kAppError;
        }

        return ReturnCode::kOk;
    }

    /** @brief Set a subscription state change callback. */
    void registerSubscriptionStateChangeCbk(utils::Command<void(utils::Placeholder&, SubscriberPublicState)> callback)
    {
        subscriptionStateChangeCbk_.write(callback);
    }

    /** @brief Get the event receive callback. */
    inline queue::DeferredWriter<utils::Command<void(utils::Placeholder&)>>& getEventReceivedCbk()
    {
        return eventReceivedCbk_;
    }

    /** @brief Set an event receive callback. */
    void registerEventReceivedCbk(utils::Command<void(utils::Placeholder&)> callback)
    {
        eventReceivedCbk_.write(callback);
    }

protected:
    /** @brief Send Subscription Indication Pdu to the endpoint. */
    template<size_t N, typename... TLayers>
    ReturnCode sendSubscriptionIndication(PtpEndpoint<TLayers...>& endpoint)
    {
        Message<SubscriberMsg, N, TLayers...> pdu;
        static_cast<void>(pdu.payload().template emplace<SubscriberMsgs::SubscriptionIndication>(
            {static_cast<SubscriberImplementation*>(this)->getMaxSampleCountForSubscriptionIndicationImpl()}));

        auto resultSend = endpoint.send(pdu);
        if (resultSend != ReturnCode::kOk)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "SubscriberPtpLayer: could not sent SubscriptionIndication: " << ToString(resultSend);
            // clang-format on
        }
        return resultSend;
    }

    /** @brief Get the max sample Count for the Subscription Indication Pdu. */
    size_t getMaxSampleCountForSubscriptionIndicationImpl()
    {
        return 1UL;
    }

    /** @brief Handle the received max sample count encapsulated in the PublisherMsg. */
    void handleReceivedMaxSampleCount(PublisherMsg& msg)
    {
        static_cast<SubscriberImplementation*>(this)->handleReceivedMaxSampleCountImpl(msg);
    }

    /**
     *@brief Handle the received max sample count encapsulated in the PublisherMsg.
     *
     * Its the Impl function of handleReceivedMaxSampleCount().
     */
    void handleReceivedMaxSampleCountImpl(PublisherMsg&)
    {
        // nothing to do here.
    }

    /** @brief Subscription state change callback. */
    queue::DeferredWriter<utils::Command<void(utils::Placeholder&, SubscriberPublicState)>> subscriptionStateChangeCbk_{};
    /** @brief Event receive callback. */
    queue::DeferredWriter<utils::Command<void(utils::Placeholder&)>> eventReceivedCbk_{};
    /**
     * @brief Current state of this layer.
     *
     * @remark
     * Is modified and read always under the same mutex protection, locked by the calling method.
     */
    SubscriberInternalState state_{SubscriberInternalState::kInvalid};
    /**
     * @brief Subscription state.
     *
     * @remark
     * Is modified and read always under the same mutex protection, locked by the calling method.
     */
    SubscriberPublicState subscriptionState_{SubscriberPublicState::kNotSubscribed};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_SUBSCRIBERPTPLAYER_HPP
