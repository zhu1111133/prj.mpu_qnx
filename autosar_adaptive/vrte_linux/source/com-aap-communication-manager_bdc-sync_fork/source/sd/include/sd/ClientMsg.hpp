/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_CLIENT_MSG_HPP
#define COM_SD_CLIENT_MSG_HPP

#include "Service.hpp"
#include "com/Types.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/utils/TrivialVariant.hpp"

#include <cstdint>

namespace com
{
namespace sd
{
/**
 * @brief Namespace containing all messages sent by client applications.
 */
namespace ClientMsgs
{
/**
 * @brief Request to register a service instance.
 */
struct RegisterServiceRequest
{
    /** @brief Default constructor. */
    RegisterServiceRequest() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr RegisterServiceRequest(const VersionedServiceId& versionedServiceId,
                                     const VersionedInstanceId& versionedInstanceId)
        : serviceId(versionedServiceId.serviceId),
          instanceId(versionedInstanceId.instanceId),
          minorVer(versionedInstanceId.minorVersion),
          majorVer(versionedServiceId.majorVer)
    {
    }

    ServiceId serviceId;   /**< The serviceId. */
    InstanceId instanceId; /**< The instanceId. */
    MinorVersion minorVer; /**< The minorVer. */
    MajorVersion majorVer; /**< The majorVer. */
};

/**
 * @brief Notification to unregister a service instance.
 */
struct UnregisterServiceNotification
{
    /** @brief Default constructor. */
    UnregisterServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr UnregisterServiceNotification(const VersionedServiceId& versionedServiceId,
                                            const VersionedInstanceId& versionedInstanceId)
        : serviceId(versionedServiceId.serviceId),
          instanceId(versionedInstanceId.instanceId),
          minorVer(versionedInstanceId.minorVersion),
          majorVer(versionedServiceId.majorVer)
    {
    }

    ServiceId serviceId;   /**< The serviceId. */
    InstanceId instanceId; /**< The instanceId. */
    MinorVersion minorVer; /**< The minorVer. */
    MajorVersion majorVer; /**< The majorVer. */
};

/**
 * @brief Notification to start offering a service instance.
 */
struct StartOfferServiceNotification
{
    /** @brief Default constructor. */
    StartOfferServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StartOfferServiceNotification(const VersionedServiceId& versionedServiceId,
                                            const VersionedInstanceId& versionedInstanceId)
        : serviceId(versionedServiceId.serviceId),
          instanceId(versionedInstanceId.instanceId),
          minorVer(versionedInstanceId.minorVersion),
          majorVer(versionedServiceId.majorVer)

    {
    }

    ServiceId serviceId;   /**< The serviceId. */
    InstanceId instanceId; /**< The instanceId. */
    MinorVersion minorVer; /**< The minorVer. */
    MajorVersion majorVer; /**< The majorVer. */
};

/**
 * @brief Notification to stop offering a service instance.
 */
struct StopOfferServiceNotification
{
    /** @brief Default constructor. */
    StopOfferServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StopOfferServiceNotification(const VersionedServiceId& versionedServiceId,
                                           const VersionedInstanceId& versionedInstanceId)
        : serviceId(versionedServiceId.serviceId),
          instanceId(versionedInstanceId.instanceId),
          minorVer(versionedInstanceId.minorVersion),
          majorVer(versionedServiceId.majorVer)

    {
    }

    ServiceId serviceId;   /**< The serviceId. */
    InstanceId instanceId; /**< The instanceId. */
    MinorVersion minorVer; /**< The minorVer. */
    MajorVersion majorVer; /**< The majorVer. */
};

/**
 * @brief Request to get available service instances.
 */
struct FindServiceRequest
{
    /** @brief Default constructor. */
    FindServiceRequest() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr FindServiceRequest(const VersionedServiceId& versionedServiceId,
                                 const RequiredVersionedInstanceId& versionedInstanceId,
                                 uint8_t remainingInstanceIds = 0U)
        : serviceId(versionedServiceId.serviceId),
          instanceId(versionedInstanceId.instanceId),
          minorVer(versionedInstanceId.minorVersion),
          majorVer(versionedServiceId.majorVer),
          minimumMinorVersionFlag(versionedInstanceId.minimumMinorVersionFlag),
          remainingInstanceIds(remainingInstanceIds)
    {
    }

    ServiceId serviceId;          /**< The serviceId. */
    InstanceId instanceId;        /**< The instanceId. */
    MinorVersion minorVer;        /**< The minorVer. */
    MajorVersion majorVer;        /**< The majorVer. */
    bool minimumMinorVersionFlag; /**< The minimum minor version flag. */
    uint8_t remainingInstanceIds; /**< No. of remaining instanceIds via followup messages. */
};

/**
 * @brief Request to get available service instances and availability updates.
 */
struct StartFindServiceRequest
{
    /** @brief Default constructor. */
    StartFindServiceRequest() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StartFindServiceRequest(const VersionedServiceId& versionedServiceId,
                                      const RequiredVersionedInstanceId& versionedInstanceId,
                                      uint8_t remainingInstanceIds = 0U)
        : serviceId(versionedServiceId.serviceId),
          instanceId(versionedInstanceId.instanceId),
          minorVer(versionedInstanceId.minorVersion),
          majorVer(versionedServiceId.majorVer),
          minimumMinorVersionFlag(versionedInstanceId.minimumMinorVersionFlag),
          remainingInstanceIds(remainingInstanceIds)
    {
    }

    ServiceId serviceId;          /**< The serviceId. */
    InstanceId instanceId;        /**< The instanceId. */
    MinorVersion minorVer;        /**< The minorVer. */
    MajorVersion majorVer;        /**< The majorVer. */
    bool minimumMinorVersionFlag; /**< The minimum minor version flag. */
    uint8_t remainingInstanceIds; /**< No. of remaining instanceIds via followup messages. */
};

/**
 * @brief Notification to not send further availability updates.
 */
struct StopFindServiceNotification
{
    /** @brief Default constructor. */
    StopFindServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StopFindServiceNotification(FindServiceId findServiceId) : findServiceId(findServiceId)
    {
    }

    FindServiceId findServiceId; /**< The findServiceId. */
};

/**
 * @brief Followup message with up to 3 InstanceIds.
 */
struct VersionedInstanceIdList
{
    /** @brief Default constructor. */
    VersionedInstanceIdList() = default;

    InstanceId instanceIds[3];        /**< The instance Ids. */
    MinorVersion minorVersions[3];    /**< The minor versions. */
    bool minimumMinorVersionFlags[3]; /**< The minimum minor version flags. */
};

/**
 * @brief Indication to do a synchronization with the server.
 */
struct SyncIndication
{
};

enum Type
{
    kRegisterServiceRequest,
    kUnregisterServiceNotification,
    kStartOfferServiceNotification,
    kStopOfferServiceNotification,
    kFindServiceRequest,
    kStartFindServiceRequest,
    kStopFindServiceNotification,
    kVersionedInstanceIdList,
    kSyncIndication
};

using Container = pipc::utils::TrivialVariant<RegisterServiceRequest,
                                              UnregisterServiceNotification,
                                              StartOfferServiceNotification,
                                              StopOfferServiceNotification,
                                              FindServiceRequest,
                                              StartFindServiceRequest,
                                              StopFindServiceNotification,
                                              VersionedInstanceIdList,
                                              SyncIndication>;

/**
 * @brief Create a datagram for a ClientMsg of type T and return it.
 */
template<typename T, typename... Args>
static constexpr pipc::transport::Datagram<Container> CreateDatagram(pipc::transport::Port port, Args&&... args)
{
    pipc::transport::Datagram<Container> msg;
    msg.header().dstPort = port;
    msg.payload().template emplace<T>(std::forward<Args>(args)...);
    return msg;
}

} // namespace ClientMsgs
using ClientMsg = ClientMsgs::Container;

} // namespace sd
} // namespace com

#endif // COM_SD_CLIENT_MSG_HPP
