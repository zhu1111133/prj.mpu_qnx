//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SD_SERVERMSG_HPP
#define PIPC_SD_SERVERMSG_HPP

#include "ProcSocketId.hpp"
#include "SdPort.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/network/NodeId.hpp"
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

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect)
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

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect)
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

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect)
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

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect)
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

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect)
    SocketOnlineNotification() = default;

    // RULECHECKER_comment(2, 4, check_max_parameters, "Parameters cannot be grouped together.", true);
    /** @brief Constructor needed for emplacement semantics. */
    constexpr SocketOnlineNotification(uid_t peerUID,
                                       ProcSocketId socketId,
                                       network::NodeId nodeId,
                                       pimp::ConnectionMode connectionMode)
        : peerUID(peerUID), socketId(socketId), nodeId(nodeId), connectionMode(connectionMode)
    {
    }

    uid_t peerUID;          /**< The UID of the process on the other side of the socket. */
    ProcSocketId socketId;  /**< The socket Id to connect to. */
    network::NodeId nodeId; /**< The nodeId on the other side of the socket. */
    pimp::ConnectionMode
        connectionMode; /**< Info whether the socket needs to be connected in normal, crossover or loopback mode. */
};

/**
 * @brief Notification sent to client applications to disconnect from a proc socket.
 */
struct SocketOfflineNotification
{
    /** @brief Default constructor. */

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect)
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

/**
 * @brief Notification sent to client applications if the connection to another process was refused.
 */
struct ConnectionRefusedNotification
{
};

// coverity[autosar_cpp14_m3_4_1_violation] This is a locally defined enum class, should be kept here for better readability and maintenance.
enum class Type : uint8_t
{
    kRegisterProviderReply,
    kRegisterUserReply,
    kProviderOnlineNotification,
    kProviderOfflineNotification,
    kSocketOnlineNotification,
    kSocketOfflineNotification,
    kSyncAcknowledge,
    kConnectionRefusedNotification
};

using Container = utils::TrivialVariant<RegisterProviderReply,
                                        RegisterUserReply,
                                        ProviderOnlineNotification,
                                        ProviderOfflineNotification,
                                        SocketOnlineNotification,
                                        SocketOfflineNotification,
                                        SyncAcknowledge,
                                        ConnectionRefusedNotification>;

/**
 * @brief Create a datagram for a ServerMsg of type T and return it.
 */

// RULECHECKER_comment(1, 2, check_cheap_to_copy_in_parameter, "Cannot pass parameter by value with std::forward", true)
template<typename T, typename... Args>
transport::Datagram<Container> CreateDatagram(Args&&... args)
{
    transport::Datagram<Container> msg;
    msg.header().dstPort = SdPort;
    static_cast<void>(msg.payload().template emplace<T>(std::forward<Args>(args)...));
    return msg;
}

} // namespace ServerMsgs
using ServerMsg = ServerMsgs::Container;

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_SERVERMSG_HPP
