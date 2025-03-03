//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    RegisterServiceRequest() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr RegisterServiceRequest(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId)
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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    UnregisterServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr UnregisterServiceNotification(VersionedServiceId versionedServiceId,
                                            VersionedInstanceId versionedInstanceId)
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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    StartOfferServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StartOfferServiceNotification(VersionedServiceId versionedServiceId,
                                            VersionedInstanceId versionedInstanceId)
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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    StopOfferServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr StopOfferServiceNotification(VersionedServiceId versionedServiceId,
                                           VersionedInstanceId versionedInstanceId)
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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    FindServiceRequest() = default;

    /** @brief Constructor needed for emplacement semantics. */
    FindServiceRequest(VersionedServiceId versionedServiceId,
                       RequiredVersionedInstanceId versionedInstanceId,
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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    StartFindServiceRequest() = default;

    /** @brief Constructor needed for emplacement semantics. */
    StartFindServiceRequest(VersionedServiceId versionedServiceId,
                            RequiredVersionedInstanceId versionedInstanceId,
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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    StopFindServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    // clang-format off
    /* RULECHECKER_comment(2, 3, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    constexpr StopFindServiceNotification(FindServiceId findServiceId) : findServiceId(findServiceId)
    {
    }
    
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    FindServiceId findServiceId; /**< The findServiceId. */
};

/**
 * @brief Followup message with up to 3 InstanceIds.
 */
struct VersionedInstanceIdList
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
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

/**
 * @brief Request to IAM check whether creating a proxy is granted.
 */
struct CheckProxyGrant
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    CheckProxyGrant() = default;

    /** @brief Constructor needed for emplacement semantics. */
    CheckProxyGrant(ServiceId serviceId, InstanceId instanceId) : serviceId(serviceId), instanceId(instanceId)
    {
    }

    ServiceId serviceId;   /**< The serviceId. */
    InstanceId instanceId; /**< The instanceId. */
};

enum class Type : uint8_t
{
    kRegisterServiceRequest,
    kUnregisterServiceNotification,
    kStartOfferServiceNotification,
    kStopOfferServiceNotification,
    kFindServiceRequest,
    kStartFindServiceRequest,
    kStopFindServiceNotification,
    kVersionedInstanceIdList,
    kSyncIndication,
    kCheckProxyGrant
};

using Container = pipc::utils::TrivialVariant<RegisterServiceRequest,
                                              UnregisterServiceNotification,
                                              StartOfferServiceNotification,
                                              StopOfferServiceNotification,
                                              FindServiceRequest,
                                              StartFindServiceRequest,
                                              StopFindServiceNotification,
                                              VersionedInstanceIdList,
                                              SyncIndication,
                                              CheckProxyGrant>;

/**
 * @brief Create a datagram for a ClientMsg of type T and return it.
 */
// clang-format off
/* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Cannot pass parameter by value with std::forward", true) */
// clang-format on
template<typename T, typename... Args>
inline pipc::transport::Datagram<Container> CreateDatagram(pipc::transport::Port port, Args&&... args)
{
    pipc::transport::Datagram<Container> msg;
    msg.header().dstPort = port;
    static_cast<void>(msg.payload().template emplace<T>(std::forward<Args>(args)...));
    return msg;
}

} // namespace ClientMsgs
using ClientMsg = ClientMsgs::Container;

} // namespace sd
} // namespace com

#endif // COM_SD_CLIENT_MSG_HPP
