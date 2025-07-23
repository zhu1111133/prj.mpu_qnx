/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_SD_CLIENTMSG_HPP
#define PIPC_SD_CLIENTMSG_HPP

#include "SdPort.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/utils/TrivialVariant.hpp"

#include <cstdint>
#include <cstddef>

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

enum Type
{
    kRegisterProviderRequest,
    kRegisterUserRequest,
    kStopFindProviderNotification,
    kUnregisterProviderNotification,
    kStartOfferNotification,
    kStopOfferNotification,
    /*kShutDownNotification,*/
    kUnregisterUserNotification,
    kSyncIndication
};

using Container = utils::TrivialVariant<RegisterProviderRequest,
                                        RegisterUserRequest,
                                        StopFindProviderNotification,
                                        UnregisterProviderNotification,
                                        StartOfferNotification,
                                        StopOfferNotification,
                                        /*ShutDownNotification,*/
                                        UnregisterUserNotification,
                                        SyncIndication>;

/**
 * @brief Create a datagram for a ClientMsg of type T and return it.
 */
template<typename T, typename... Args>
static constexpr transport::Datagram<Container> CreateDatagram(Args&&... args)
{
    transport::Datagram<Container> msg;
    msg.header().dstPort = SdPort;
    msg.payload().template emplace<T>(std::forward<Args>(args)...);
    return msg;
}

} // namespace ClientMsgs
using ClientMsg = ClientMsgs::Container;

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_CLIENTMSG_HPP
