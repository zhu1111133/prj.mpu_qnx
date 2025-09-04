#ifndef PIPC_SD_SERVERMSG_HPP
#define PIPC_SD_SERVERMSG_HPP

#include "ProcSocketId.hpp"
#include "SdPort.hpp"
#include "pipc/network/NodeId.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/utils/TrivialVariant.hpp"

#include <cstdint>

namespace pipc
{
namespace sd
{
/**
 * @brief Namespace containing all messages sent by the SD server.
 */
namespace ServerMsgs
{
/**
 * @brief Reply for ClientMsgs::RegisterProviderRequest.
 *
 * Registration was successfull if retCode is kOk. See @ref ReturnCode.
 */
struct RegisterProviderReply
{
    /** @brief Default constructor. */
    RegisterProviderReply() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr RegisterProviderReply(session::ProviderId providerId, ReturnCode retCode)
        : providerId(providerId), retCode(retCode)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
    ReturnCode retCode;             /**< Return code. */
};

/**
 * @brief Reply for ClientMsgs::RegisterUserRequest.
 *
 * Request is accepted if retCode is kOk. See @ref ReturnCode.
 */
struct RegisterUserReply
{
    /** @brief Default constructor. */
    RegisterUserReply() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr RegisterUserReply(session::ProviderId providerId, ReturnCode retCode)
        : providerId(providerId), retCode(retCode)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
    ReturnCode retCode;             /**< Return code. */
};

/**
 * @brief Notification sent to client applications if the status of the provider changes.
 *
 * This will happen in case of ClientMsgs::StartOfferNotification.
 */
struct ProviderOnlineNotification
{
    /** @brief Default constructor. */
    ProviderOnlineNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr ProviderOnlineNotification(session::ProviderId providerId,
                                         transport::Port providerPort,
                                         ProcSocketId socketId)
        : providerId(providerId), providerPort(providerPort), socketId(socketId)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
    transport::Port providerPort;   /**< The provider port. */
    ProcSocketId socketId;          /**< The provider socket id. */
};

/**
 * @brief Notification sent to client applications if the status of the provider changes.
 *
 * This will happen in case of ClientMsgs::StopOfferNotification
 */
struct ProviderOfflineNotification
{
    /** @brief Default constructor. */
    ProviderOfflineNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr ProviderOfflineNotification(session::ProviderId providerId) : providerId(providerId)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
};

/**
 * @brief Notification sent to client applications to connect to a proc socket.
 */
struct SocketOnlineNotification
{
    /** @brief Default constructor. */
    SocketOnlineNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr SocketOnlineNotification(ProcSocketId socketId, network::NodeId nodeId, pimp::ConnectionMode connectionMode)
        : socketId(socketId), nodeId(nodeId), connectionMode(connectionMode)
    {
    }

    ProcSocketId socketId; /**< The socket Id to connect to. */
    network::NodeId nodeId;         /**< The nodeId on the other side of the socket. */
    pimp::ConnectionMode
        connectionMode; /**< Info whether the socket needs to be connected in normal, crossover or loopback mode. */
};

/**
 * @brief Notification sent to client applications to disconnect from a proc socket.
 */
struct SocketOfflineNotification
{
    /** @brief Default constructor. */
    SocketOfflineNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr SocketOfflineNotification(ProcSocketId socketId) : socketId(socketId)
    {
    }

    ProcSocketId socketId; /**< The socket Id to disconnect from. */
};

/**
 * @brief Acknowledge of a client's synchronization indication.
 */
struct SyncAcknowledge
{
};

enum Type
{
    kRegisterProviderReply,
    kRegisterUserReply,
    kProviderOnlineNotification,
    kProviderOfflineNotification,
    kSocketOnlineNotification,
    kSocketOfflineNotification,
    kSyncAcknowledge
};

using Container = utils::TrivialVariant<RegisterProviderReply,
                                        RegisterUserReply,
                                        ProviderOnlineNotification,
                                        ProviderOfflineNotification,
                                        SocketOnlineNotification,
                                        SocketOfflineNotification,
                                        SyncAcknowledge>;

/**
 * @brief Create a datagram for a ServerMsg of type T and return it.
 */
template<typename T, typename... Args>
static constexpr transport::Datagram<Container> CreateDatagram(Args&&... args)
{
    transport::Datagram<Container> msg;
    msg.header().dstPort = SdPort;
    msg.payload().template emplace<T>(std::forward<Args>(args)...);
    return msg;
}

} // namespace ServerMsgs
using ServerMsg = ServerMsgs::Container;

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_SERVERMSG_HPP
