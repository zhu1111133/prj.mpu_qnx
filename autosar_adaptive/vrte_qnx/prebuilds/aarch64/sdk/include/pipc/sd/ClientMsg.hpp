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

#ifndef PIPC_SD_CLIENTMSG_HPP
#define PIPC_SD_CLIENTMSG_HPP

#include "ProcSocketId.hpp"
#include "SdPort.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/utils/TrivialVariant.hpp"

#include <cstddef>
#include <cstdint>

namespace pipc
{
namespace sd
{
/**
 * @brief Namespace containing all messages sent by client applications.
 */
namespace ClientMsgs
{
/**
 * @brief Request to register a provider.
 */
struct RegisterProviderRequest
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    RegisterProviderRequest() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr RegisterProviderRequest(session::ProviderId providerId, transport::Port providerPort, size_t segmentSize)
        : providerId(providerId), providerPort(providerPort), segmentSize(segmentSize)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
    transport::Port providerPort;   /**< The provider port. */
    size_t segmentSize;             /**< Sample pool size to be created. No sample pool will be created in case
                                       this value is 0 */
};

/**
 * @brief Request to register a user.
 *
 * The requester will receive ServerMsgs::ProviderOnlineNotification and ServerMsgs::ProviderOfflineNotification
 * in case the status of the provider will change.
 */
struct RegisterUserRequest
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    RegisterUserRequest() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr RegisterUserRequest(session::ProviderId providerId, size_t segmentSize, uint16_t segmentSuffix)
        : providerId(providerId), segmentSize(segmentSize), segmentSuffix(segmentSuffix)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
    size_t segmentSize;             /**< Sample pool size to be created. No sample pool will be created in case
                             this value is 0 */
    uint16_t segmentSuffix;         /**< Suffix that will be used to create the sample pool */
};

/**
 * @brief Notification to stop find provider.
 *
 * The requester will no longer receive ServerMsgs::ProviderOnlineNotification
 * and ServerMsgs::ProviderOfflineNotification.
 */
struct StopFindProviderNotification
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    StopFindProviderNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StopFindProviderNotification(session::ProviderId providerId) : providerId(providerId)
    {
    }

    session::ProviderId providerId; /**< The provider id to stop find. */
};

/**
 * @brief Notification to unregister a provider.
 *
 * This will lead to a ServerMsgs::ProviderOfflineNotification, in case the provider is still offered.
 */
struct UnregisterProviderNotification
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    UnregisterProviderNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr UnregisterProviderNotification(session::ProviderId providerId) : providerId(providerId)
    {
    }

    session::ProviderId providerId; /**< The provider id */
};

/**
 * @brief Notification to start offering.
 *
 * This will lead to a ServerMsgs::ProviderOnlineNotification.
 */
struct StartOfferNotification
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    StartOfferNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StartOfferNotification(session::ProviderId providerId) : providerId(providerId)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
};

/**
 * @brief Notification to stop offering.
 *
 * This will lead to a ServerMsgs::ProviderOfflineNotification.
 */
struct StopOfferNotification
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    StopOfferNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StopOfferNotification(session::ProviderId providerId) : providerId(providerId)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
};

/**
 * @brief Notification about client shut down.
 */
// HINT:
// Shutdown messages by clients deactivated to have a single source of information
// struct ShutDownNotification
// {
//     /** @brief Default constructor. */
//     ShutDownNotification() = default;
// };

/**
 * @brief Notification to unregister a User.
 *
 * This will lead to a ClientMsgs::UnregisterUserNotification.
 */
struct UnregisterUserNotification
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    UnregisterUserNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr UnregisterUserNotification(session::ProviderId providerId, uint16_t segmentSuffix)
        : providerId(providerId), segmentSuffix(segmentSuffix)
    {
    }

    session::ProviderId providerId; /**< The provider id. */
    uint16_t segmentSuffix;         /**< Suffix that was used to create the sample pool */
};

/**
 * @brief Indication to do a synchronization.
 */
struct SyncIndication
{
};

/**
 * @brief Thread pool size of the process.
 */
struct ThreadPoolSizeNotification
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    ThreadPoolSizeNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr ThreadPoolSizeNotification(uint8_t threadPoolSize) : threadPoolSize(threadPoolSize)
    {
    }

    uint8_t threadPoolSize;
};

/**
 * @brief Notification sent by the process once the SocketOffline notification was completed.
 *
 */
struct SocketOfflineCompleteNotification
{
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    /** @brief Default constructor. */
    SocketOfflineCompleteNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr SocketOfflineCompleteNotification(ProcSocketId socketId) : socketId(socketId)
    {
    }

    ProcSocketId socketId; /**< The socket Id which was disconnected. */
};

// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a locally defined enum class, should be kept here for better readability and maintenance.
enum class Type : uint8_t
// clang-format on
{
    kRegisterProviderRequest,
    kRegisterUserRequest,
    kStopFindProviderNotification,
    kUnregisterProviderNotification,
    kStartOfferNotification,
    kStopOfferNotification,
    /*kShutDownNotification,*/
    kUnregisterUserNotification,
    kSyncIndication,
    kThreadPoolSizeNotification,
    kSocketOfflineCompleteNotification
};

using Container = utils::TrivialVariant<RegisterProviderRequest,
                                        RegisterUserRequest,
                                        StopFindProviderNotification,
                                        UnregisterProviderNotification,
                                        StartOfferNotification,
                                        StopOfferNotification,
                                        /*ShutDownNotification,*/
                                        UnregisterUserNotification,
                                        SyncIndication,
                                        ThreadPoolSizeNotification,
                                        SocketOfflineCompleteNotification>;

/**
 * @brief Create a datagram for a ClientMsg of type T and return it.
 */
// clang-format off
/* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Cannot pass parameter by value with std::forward", true) */
// clang-format on
template<typename T, typename... Args>
transport::Datagram<Container> CreateDatagram(Args&&... args)
{
    transport::Datagram<Container> msg;
    msg.header().dstPort = SdPort;
    static_cast<void>(msg.payload().template emplace<T>(std::forward<Args>(args)...));
    return msg;
}

} // namespace ClientMsgs
using ClientMsg = ClientMsgs::Container;

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_CLIENTMSG_HPP
