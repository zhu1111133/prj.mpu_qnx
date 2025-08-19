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

#ifndef PIPC_SESSION_PROVIDERPTMPLAYER_HPP
#define PIPC_SESSION_PROVIDERPTMPLAYER_HPP

#include "ProviderId.hpp"
#include "ProviderMsg.hpp"
#include "SessionId.hpp"
#include "UserMsg.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/protocol/Protocol.hpp"
#include "pipc/protocol/PtmpEndpoint.hpp"
#include "pipc/transport/Port.hpp"
#include "pipc/utils/Expect.hpp"

namespace pipc
{
namespace session
{
/**
 * @brief Ptmp Layer for a Service Provider.
 *
 * The Provider PtmpLayer provides means to use the single endpoint
 * of a Provider for multiple client connections.
 * Incoming messages to the provider's endpoint are checked by this layer
 * first and then either routed to an existing endpoint or a new one is allocated.
 *
 * @param NUsers The max no. of users that can be connected to the provider.
 * @param TUser  The datatype to be used for a user slot.
 */
class ProviderPtmpLayer : public protocol::DefaultLayer
{
public:
    using PayloadRx = UserMsg;
    using Socket    = network::Socket;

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

    /**
     * @brief Default constructor.
     *
     * @remark
     * By convention, the provider always starts with asking for registration.
     */
    ProviderPtmpLayer() : protocol::DefaultLayer(), state_(State::kBusy)
    {
    }

    /** @brief Deinitialization. */
    // void deinit()
    // {
    //     // We leave out shut down notifications for now and let the daemon handle it
    //     ProviderMsg msg{ProviderMsg::Id::kShutdownNotification};
    //     for (SessionId id = 0; id < NUsers; id++)
    //     {
    //         auto user = getUser(id);
    //         if (user)
    //         {
    //             user->endpoint.sendCtrl(msg);
    //         }
    //     }
    // }

    /** @brief Initalization with a ProviderId. */
    constexpr void init(ProviderId providerId)
    {
        providerId_ = providerId;
    }

    /**
     * @brief Get the underlying ProviderId.
     *
     * @todo
     * Not sure where to put this best yet.
     */
    const ProviderId& getProviderId() const
    {
        return providerId_;
    }

    State getState() const
    {
        return state_;
    }

    /** @brief Process a state change notification (usually initiated from the runtime, NOT from transport). */
    template<size_t N, typename TEndpoint, typename... TArgs>
    inline void onNotification(TEndpoint& endpoint, StateChange change, TArgs&&... args)
    {
        bool notificationUnderstood = false;
        switch (state_)
        {
        // We are waiting for a registration reply
        case State::kBusy:
            // Permission granted :-)
            if (change == StateChange::kValid)
            {
                state_                 = State::kIdle;
                notificationUnderstood = true;
            }
            // Permission denied :-(
            else if (change == StateChange::kInvalid)
            {
                state_                 = State::kInvalid;
                notificationUnderstood = true;
            }
            break;
        // Any other state/change combination would be unexpected
        case State::kValid:
        case State::kInvalid:
        case State::kIdle:
        default:
            break;
        }
        // This should never happen
        if (!notificationUnderstood)
        {
            PIPC_LOG_ERROR() << "ProviderPtmpLayer: Couldn't map unexpected state change from lower layer.";
            return;
        }
        protocol::ForwardNotification<N>(endpoint, change, std::forward<TArgs>(args)...);
    }

    /** @brief Receive a message. */
    // clang-format off
    /* RULECHECKER_comment(2, 14, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
    // clang-format on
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
                              Socket& socket)
    {
        PIPC_LOG_DEBUG() << "ProviderPtpLayer: Received a message: " << providerId_.toString();
        // TODO: Send error reply back?
        if (state_ != State::kValid)
        {
            PIPC_LOG_ERROR() << "ProviderPtmpLayer: Got message while not offering.";
            return ReturnCode::kSessionError;
        }

        ReturnCode result      = ReturnCode::kOk;
        SessionId msgSessionId = pdu.header().sessionId;
        // Fast path: Assume we get a message for the next layer
        if (msgSessionId != NO_SESSION_ID)
        {
            auto userEndpoint = endpoint.get(msgSessionId);
            // Fast path: Assume we get a correct Session Id
            if (userEndpoint != nullptr)
            {
                // Fast path: Assume the received session Id is valid
                auto ret = userEndpoint->receive(pdu, socket);
                if (ret == ReturnCode::kOk)
                {
                    result = protocol::Forward<NLayer>(endpoint, pdu, *userEndpoint);
                }
                else
                {
                    // If network or transport report an error it is due to a session id
                    // mismatch, so return a kSessionError.
                    // PIPC_LOG_DEBUG() << "Session layer: Received message with incorrect Session Id." ;
                    result = ReturnCode::kSessionError;
                }
            }
            else
            {
                // PIPC_LOG_DEBUG() << "Session layer: Received message with incorrect Session Id." ;
                result = ReturnCode::kSessionError;
            }
        }
        // We actually got a connection message
        else
        {
            UserMsg& userMsg = pdu.payload();
            UserMsgs::Type type{static_cast<UserMsgs::Type>(userMsg.index())};
            switch (type)
            {
            case UserMsgs::Type::kConnectionRequest:
            {
                result = processConnectionRequest<NLayer, TMsg, NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>(endpoint,
                                                                                                            pdu,
                                                                                                            socket);
                break;
            }
            case UserMsgs::Type::kDisconnectNotification:
            {
                processDisconnectNotification<NLayer, TMsg, NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>(endpoint,
                                                                                                        pdu,
                                                                                                        socket);
                break;
            }
            default:
                PIPC_LOG_DEBUG() << "ProviderPtmpLayer: Couldn't understand user msg.";
                result = ReturnCode::kSessionError;
                break;
            }
        }
        return result;
    }

    /** @brief Start offering. */
    ReturnCode startOffer()
    {
        ReturnCode returnCode = ReturnCode::kPermissionDenied;
        switch (state_)
        {
        // Already offering
        case State::kValid:
            returnCode = ReturnCode::kOk;
            break;
        // Ready to offer
        case State::kIdle:
            state_     = State::kValid;
            returnCode = ReturnCode::kOk;
            break;
        // Offer request in progress or not allowed to offer
        case State::kInvalid:
        case State::kBusy:
        default:
            break;
        }
        return returnCode;
    }

    /** @brief Stop offering. */
    void stopOffer()
    {
        switch (state_)
        {
        // Already offering
        case State::kValid:
            state_ = State::kIdle;
            break;
        // For all other cases we are already not offering
        case State::kIdle:
        case State::kInvalid:
        case State::kBusy:
        default:
            break;
        }
    }

private:
    /** @brief Connect request processing */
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
    ReturnCode processConnectionRequest(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                                        TMsg& pdu,
                                        Socket& socket) const
    {
        // SessionId == EndpointId == index into user array
        SessionId sessionId;
        // TODO: We create the endpoint manually currently
        // Implement createEndpoint function from Layer N, which
        // fills the layer info backwards?
        protocol::PtpEndpoint<T0, T1, T2, T3> tmpEndpoint;
        auto dstPort = transport::GetPort(
            pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort);
        auto srcPort = transport::GetPort(
            pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort);
        tmpEndpoint.getNetworkLayer().init(socket);
        tmpEndpoint.getTransportLayer().init(dstPort, srcPort);
        UserMsg& userMsg = pdu.payload();

        PIPC_LOG_VERBOSE() << "Provider " << providerId_.toString() << ": Received connection request from node "
                           << static_cast<uint32_t>(socket.getNodeId()) << ", port " << dstPort;

        auto providerMsg               = protocol::CreateMessage<ProviderMsg, NLayer>(tmpEndpoint);
        providerMsg.header().sessionId = NO_SESSION_ID;
        // Check for the right ProviderId before proceeding
        bool valid = (providerId_
                      == utils::Get<static_cast<size_t>(UserMsgs::Type::kConnectionRequest)>(userMsg).providerId);
        if (valid)
        {
            // Only add a new entry if the endpoint isn't already there
            PtpEndpoint<T0, T1, T2, T3>* userEndpoint{
                endpoint.template find<static_cast<size_t>(protocol::LayerType::kTransport)>(tmpEndpoint, sessionId)};
            if (!userEndpoint)
            {
                PIPC_LOG_DEBUG() << "Provider " << providerId_.toString() << ": Creating new endpoint entry for node "
                                 << static_cast<uint32_t>(socket.getNodeId()) << ", port " << dstPort;

                // TODO: IAM callback can be put here
                userEndpoint = endpoint.allocate(sessionId);
                valid        = (userEndpoint != nullptr);
                if (valid)
                {
                    // After this assignment tmpEndpoint is moved into the user list,
                    // do not change it anymore!
                    *userEndpoint = std::move(tmpEndpoint);
                    userEndpoint->getSessionLayer().init(sessionId);
                    protocol::ForwardNotification<NLayer>(endpoint, StateChange::kValid, *userEndpoint);
                }
            }
        }
        // User has been added or already exists
        if (valid)
        {
            static_cast<void>(providerMsg.payload().template emplace<ProviderMsgs::ConnectionAcknowledge>(sessionId));
        }
        // No user slots available or wrong ProviderId
        else
        {
            PIPC_LOG_WARN() << "Provider " << providerId_.toString() << ": Endpoint entry could not be added for "
                            << static_cast<uint32_t>(socket.getNodeId()) << ", port " << dstPort;
            static_cast<void>(providerMsg.payload().template emplace<ProviderMsgs::ConnectionDeny>());
        }

        return tmpEndpoint.send(providerMsg);
    }

    /** @brief Disconnection notification processing */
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
    void processDisconnectNotification(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                                       TMsg& pdu,
                                       Socket& socket) const
    {
        PtpEndpoint<T0, T1, T2, T3>* userEndpoint;
        // SessionId == EndpointId == index into user array
        SessionId sessionId;
        // TODO: We create the endpoint manually currently
        // Implement createEndpoint function from Layer N, which
        // fills the layer info backwards?
        protocol::PtpEndpoint<T0, T1, T2, T3> tmpEndpoint;
        auto dstPort = transport::GetPort(
            pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort);
        auto srcPort = transport::GetPort(
            pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort);
        tmpEndpoint.getNetworkLayer().init(socket);
        tmpEndpoint.getTransportLayer().init(dstPort, srcPort);

        PIPC_LOG_VERBOSE() << "Provider " << providerId_.toString() << ": Received disconnect notification from node "
                           << static_cast<uint32_t>(socket.getNodeId()) << ", port " << dstPort;
        userEndpoint = endpoint.template find<static_cast<size_t>(protocol::LayerType::kTransport)>(tmpEndpoint,
                                                                                                    sessionId);
        if (userEndpoint != nullptr)
        {
            // Inform the upper layer first, after that it is safe to invalidate
            protocol::ForwardNotification<NLayer>(endpoint, StateChange::kInvalid, *userEndpoint);
            endpoint.invalidate(sessionId);
        }
    }

    /** @brief The ProviderId used by the service. */
    ProviderId providerId_{};
    /**
     * @brief Current state of this layer.
     *
     * The state mappings are as as follows:
     *  - kValid   : Provider is active (= offering)
     *  - kInvalid : Providing has been denied
     *  - kIdle    : Provider is inactive, but can be activated (= not offering)
     *  - kBusy    : Waiting for reply to registration request
     *
     * @todo
     * Implement the possiblity that we have been denied the provision
     * (due to IAM denial or duplicate ProviderId)
     */
    State state_{State::kBusy};
};

} // namespace session
} // namespace pipc

#endif // PIPC_SESSION_PROVIDERPTMPLAYER_HPP
