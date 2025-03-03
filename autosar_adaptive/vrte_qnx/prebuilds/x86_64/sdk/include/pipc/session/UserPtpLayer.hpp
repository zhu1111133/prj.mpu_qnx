//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SESSION_USERPTPLAYER_HPP
#define PIPC_SESSION_USERPTPLAYER_HPP

#include "ProviderId.hpp"
#include "ProviderMsg.hpp"
#include "SessionId.hpp"
#include "UserMsg.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/Protocol.hpp"

namespace pipc
{
namespace session
{
/**
 * @brief A Service User on the session layer.
 *
 * Encapsulates session handling.
 */
class UserPtpLayer : public protocol::DefaultLayer
{
public:
    using PayloadRx = ProviderMsg;
    using PayloadTx = UserMsg;

    struct Header
    {
        /** @brief Equal operator (used mainly for testing). */
        inline bool operator==(Header other) const
        {
            return (sessionId == other.sessionId);
        }

        /** @brief Session ID (255 is reserved for session layer messages). */
        SessionId sessionId{};
    };

    /** @brief Default constructor. */
    UserPtpLayer() : protocol::DefaultLayer(), sessionId_(NO_SESSION_ID), state_(State::kInvalid)
    {
    }

    /**
     * @brief Deinitialize this layer.
     *
     * Sends a disconnect message, if a session is currently active.
     * In contrast to a requestDeactivation callback, this function does not
     * forward any state change notification to the upper layers, as
     * this call is expected to be used shortly before destruction of the
     * owning object.
     *
     * @remark
     * This is explicitly not handled in the destructor due to 2 reasons:
     * In the destructor the additional endpoint information would be missing.
     * Also a proper destruction order of the layers within the component
     * is not ensured.
     */
    template<size_t NLayer, typename... TLayers>
    void deinit(PtpEndpoint<TLayers...>& endpoint)
    {
        if ((state_ == State::kValid) || (state_ == State::kBusy))
        {
            Message<UserMsg, NLayer, TLayers...> pdu;
            pdu.header().sessionId = NO_SESSION_ID;
            static_cast<void>(pdu.payload().template emplace<UserMsgs::DisconnectNotification>());
            state_          = State::kInvalid;
            auto resultSend = endpoint.send(pdu);
            if (resultSend != ReturnCode::kOk)
            {
                PIPC_LOG_ERROR() << "UserPtpLayer: could not send DisconnectNotification: " << ToString(resultSend);
            }
        }
    }

    /** @brief Initialize this layer. */
    void init(ProviderId providerId, State state = State::kInvalid)
    {
        providerId_ = providerId;
        state_      = state;
    }

    /** @brief Initialize this layer. */
    void init()
    {
        state_ = State::kIdle;
    }

    /** @brief Put this layer's header into place. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void prepare(Header& header) const
    {
        // PIPC_LOG_DEBUG() << "Session: Inserting header (Session Id " << (int)sessionId_ << ")" ;
        header.sessionId = sessionId_;
    }

    /** @brief Check that the endpoint is valid on this layer. */
    bool valid() const
    {
        return state_ == State::kValid;
    }

    /** @brief Get the ProviderId we want to connect to. */
    ProviderId& getProviderId()
    {
        return providerId_;
    }

    /** @brief Get the connection state. */
    State getState() const
    {
        return state_;
    };

    /** @brief Get the session Id. */
    SessionId getSessionId() const
    {
        return sessionId_;
    }

    /** @brief Process a state change in the transport layer. */
    template<size_t N, typename... TLayers>
    inline void onNotification(PtpEndpoint<TLayers...>& endpoint, StateChange change)
    {
        PIPC_LOG_VERBOSE() << "UserPtpLayer: Received notification " << protocol::ToString(change) << ": "
                           << providerId_.toString();
        bool notificationUnderstood = false;
        switch (state_)
        {
        // We were connected or could connect
        case State::kValid:
        case State::kIdle:
        case State::kBusy:
            if (change == StateChange::kInvalid)
            {
                state_ = State::kInvalid;
                protocol::ForwardNotification<N>(endpoint, StateChange::kInvalid);
                notificationUnderstood = true;
            }
            // A state change from !invalid to valid could happen in case
            // we have multiple users for the same ProviderId
            // TODO: Filter this in the transport layer instead of here
            else if ((state_ != State::kInvalid) && (change == StateChange::kValid))
            {
                notificationUnderstood = true;
            }
            break;
        // The endpoint wasn't valid
        case State::kInvalid:
            if (change == StateChange::kValid)
            {
                state_ = State::kIdle;
                protocol::ForwardNotification<N>(endpoint, StateChange::kIdle);
                notificationUnderstood = true;
            }
            // A state change from invalid to invalid could happen in case
            // we get a ProviderIdOfflineNotification and a SocketOfflineNotification
            // TODO: Filter this in the transport layer instead of here
            else if (change == StateChange::kInvalid)
            {
                notificationUnderstood = true;
            }
            break;
        default:
            break;
        }
        // Received a StateChange::kIdle, this should never happen
        if (!notificationUnderstood)
        {
            PIPC_LOG_ERROR() << "UserPtpLayer " << providerId_.toString()
                             << ": Couldn't map unexpected state change (session " << static_cast<size_t>(state_)
                             << ", transport " << static_cast<size_t>(change) << ")";
        }
    }

    /**
     * @brief Try to establish a connection.
     */
    template<size_t NLayer, typename... TLayers>
    ReturnCode requestActivation(PtpEndpoint<TLayers...>& endpoint)
    {
        // This return code should never be returned
        ReturnCode ret{ReturnCode::kGeneralError};
        switch (state_)
        {
        // We are already connected
        case State::kValid:
            ret = ReturnCode::kOk;
            break;
        // The endpoint is invalid or the connection has been denied
        // TODO: Be more precise?
        case State::kInvalid:
            ret = ReturnCode::kPermissionDenied;
            break;
        // We can request a connection
        case State::kIdle:
        {
            Message<UserMsg, NLayer, TLayers...> pdu;
            pdu.header().sessionId = NO_SESSION_ID;
            static_cast<void>(pdu.payload().template emplace<UserMsgs::ConnectionRequest>(providerId_));
            state_ = State::kBusy;
            // PIPC_LOG_DEBUG() << "UserPtpLayer: Sending connection request..." ;
            ret = endpoint.send(pdu);
            break;
        }
        // We have already requested a connection, return silently
        case State::kBusy:
            ret = ReturnCode::kOk;
            break;
        default:
            break;
        }

        return ret;
    }

    /**
     * @brief Disconnect from the provider.
     */
    template<size_t NLayer, typename... TLayers>
    ReturnCode requestDeactivation(PtpEndpoint<TLayers...>& endpoint)
    {
        if ((state_ == State::kValid) || (state_ == State::kBusy))
        {
            Message<UserMsg, NLayer, TLayers...> pdu;
            pdu.header().sessionId = NO_SESSION_ID;
            pdu.payload().template emplace<UserMsgs::DisconnectNotification>();
            state_ = State::kIdle;
            protocol::ForwardNotification<NLayer>(endpoint, StateChange::kIdle);
            endpoint.send(pdu);
        }
        return ReturnCode::kOk;
    }

    /** @brief Receive a message. */
    template<size_t NLayer, typename... TLayers>
    inline ReturnCode receive(PtpEndpoint<TLayers...>& endpoint, Message<PayloadRx, NLayer, TLayers...>& pdu)
    {
        PIPC_LOG_DEBUG() << "UserPtpLayer: Received a message: " << providerId_.toString();
        SessionId sessionId = pdu.header().sessionId;
        // Fast path: Assume we get a message for the next layer
        if (sessionId != NO_SESSION_ID)
        {
            // Fast path: Assume we get the correct Session Id
            if (sessionId == sessionId_)
            {
                // PIPC_LOG_DEBUG() << "Forwarding message..." ;
                return protocol::Forward<NLayer>(endpoint, pdu);
            }
            // Incorrect session Id = invalid message
            else
            {
                // PIPC_LOG_DEBUG() << "Session layer: Received message with incorrect Session Id." ;
                return ReturnCode::kSessionError;
            }
        }
        // We actually got a connection message
        else
        {
            ProviderMsg& providerMsg = pdu.payload();
            bool msgUnderstood       = false;
            switch (state_)
            {
            case State::kBusy:
            {
                ProviderMsgs::Type type{static_cast<ProviderMsgs::Type>(providerMsg.index())};
                switch (type)
                {
                case ProviderMsgs::Type::kConnectionAcknowledge:
                    sessionId_ = utils::Get<static_cast<size_t>(ProviderMsgs::Type::kConnectionAcknowledge)>(providerMsg)
                                     .sessionId;
                    state_ = State::kValid;
                    protocol::ForwardNotification<NLayer>(endpoint, StateChange::kValid);
                    msgUnderstood = true;
                    PIPC_LOG_DEBUG() << "UserPtpLayer: Connection successful: " << providerId_.toString();
                    break;
                case ProviderMsgs::Type::kConnectionDeny:
                    PIPC_LOG_ERROR() << "UserPtpLayer: Connection was denied: " << providerId_.toString();
                    state_ = State::kInvalid;
                    protocol::ForwardNotification<NLayer>(endpoint, StateChange::kInvalid);
                    msgUnderstood = true;
                    break;
                default:
                    break;
                }
                break;
            }
            case State::kValid:
            case State::kInvalid:
            case State::kIdle:
            default:
                break;
            }
            if (!msgUnderstood)
            {
                PIPC_LOG_ERROR() << "UserPtpLayer: Couldn't understand provider msg.: " << providerId_.toString();
                return ReturnCode::kSessionError;
            }
        }
        return ReturnCode::kOk;
    }

private:
    /** @brief Some Id to identify the provider. */
    ProviderId providerId_{};
    /** @brief Id of the session, if a connection has been established. */
    SessionId sessionId_;
    /**
     * @brief Current state of this layer.
     *
     * The state mappings are as as follows:
     *  - kValid   : Working connection
     *  - kInvalid : Connection denied
     *  - kIdle    : Connection can be requested
     *  - kBusy    : Waiting for reply to connection request
     */
    State state_;
};

} // namespace session
} // namespace pipc

#endif // PIPC_SESSION_USERPTPLAYER_HPP
