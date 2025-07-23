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

#ifndef COM_SD_SERVER_MSG_HPP
#define COM_SD_SERVER_MSG_HPP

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
 * @brief Namespace containing all messages sent by server applications.
 */
namespace ServerMsgs
{
/**
 * @brief Reply to ClientMsgs::RegisterServiceRequest.
 */
struct RegisterServiceReply
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    RegisterServiceReply() = default;

    /** @brief Constructor needed for emplacement semantics. */
    constexpr RegisterServiceReply(ComErrc returnCode) : returnCode(returnCode)
    {
    }

    ComErrc returnCode; /**< The return code. */
};

/**
 * @brief Reply to ClientMsgs::FindServiceRequest.
 */
struct FindServiceReply
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    FindServiceReply() = default;

    /** @brief Constructor needed for emplacement semantics. */
    // RULECHECKER_comment(1, 1, check_max_parameters, "Constructor for struct needed for emplace semantics.", true)
    constexpr FindServiceReply(ServiceId serviceId,
                               ComErrc returnCode,
                               InstanceId instanceId,
                               MinorVersion minorVersion,
                               uint8_t remainingInstanceIds)
        : serviceId(serviceId),
          minorVersion(minorVersion),
          returnCode(returnCode),
          instanceId(instanceId),
          remainingInstanceIds(remainingInstanceIds)
    {
    }

    ServiceId serviceId;          /**< The serviceId. */
    MinorVersion minorVersion;    /**< The minor version. */
    ComErrc returnCode;           /**< The return code. */
    InstanceId instanceId;        /**< The instanceId. */
    uint8_t remainingInstanceIds; /**< No. of remaining instanceIds via followup messages. */
};

/**
 * @brief Reply to ClientMsgs::FindServiceRequest.
 */
struct StartFindServiceReply
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    StartFindServiceReply() = default;

    /** @brief Constructor needed for emplacement semantics. */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    constexpr StartFindServiceReply(ComErrc returnCode, FindServiceId findServiceId)
        : returnCode(returnCode), findServiceId(findServiceId)
    {
    }

    // clang-format off
    /* RULECHECKER_comment(2, 2, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    ComErrc returnCode;          /**< The return code. */
    FindServiceId findServiceId; /**< The findServiceId. */
};

/**
 * @brief Notify about service availability change.
 *
 * @todo
 * It might be better to buffer the list of available instances at the Runtime side.
 * In that case only send "ServiceAvailabilityNotification" msgs with changed availability of single
 * instances instead of complete lists.
 */
struct FindServiceNotification
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    FindServiceNotification() = default;

    /** @brief Constructor needed for emplacement semantics. */
    // clang-format off
    // RULECHECKER_comment(4, 5, check_max_parameters, "Constructor of the FindServiceNotification class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // RULECHECKER_comment(10, 2, check_max_parameters, "Constructor for struct needed for emplace semantics.", true)
    // RULECHECKER_comment(2, 10, check_union_object, "Union is used for achieving desired behavior.", true)
    // clang-format on
    constexpr FindServiceNotification(ServiceId serviceId,
                                      InstanceId instanceId,
                                      MinorVersion minorVersion,
                                      FindServiceId findServiceId,
                                      uint8_t remainingInstanceIds)
        : serviceId(serviceId),
          minorVersion(minorVersion),
          instanceId(instanceId),
          findServiceId(findServiceId),
          remainingInstanceIds(remainingInstanceIds)
    {
    }

    // clang-format off
    /* RULECHECKER_comment(5, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    ServiceId serviceId;          /**< The serviceId. */
    MinorVersion minorVersion;    /**< The minor version. */
    InstanceId instanceId;        /**< The instanceId. */
    FindServiceId findServiceId;  /**< The findServiceId. */
    uint8_t remainingInstanceIds; /**< No. of remaining instanceIds via followup messages. */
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

    MinorVersion minorVersions[3U]; /**< The minor versions. */
    InstanceId instanceIds[3U];     /**< The instanceIds. */
};

/**
 * @brief Acknowledge the synchronization indication of a client.
 */
struct SyncAcknowledge
{
};

/**
 * @brief Reply to IAM check whether creating a proxy is granted.
 */
struct CheckProxyGrantReply
{
    /** @brief Default constructor. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    CheckProxyGrantReply() = default;

    /** @brief Constructor needed for emplacement semantics. */
    // RULECHECKER_comment(1, 1, check_max_parameters, "Constructor for struct needed for emplace semantics.", true)
    constexpr CheckProxyGrantReply(ComErrc returnCode) : returnCode(returnCode)
    {
    }

    ComErrc returnCode; /**< The return code. */
};

enum class Type : uint8_t
{
    kRegisterServiceReply,
    kFindServiceReply,
    kStartFindServiceReply,
    kFindServiceNotification,
    kInstanceIdList,
    kSyncAcknowledge,
    kCheckProxyGrantReply,
    kNone
};

using Container = pipc::utils::TrivialVariant<RegisterServiceReply,
                                              FindServiceReply,
                                              StartFindServiceReply,
                                              FindServiceNotification,
                                              VersionedInstanceIdList,
                                              SyncAcknowledge,
                                              CheckProxyGrantReply>;

/**
 * @brief Create a datagram for a ServerMsg of type T and return it.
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

} // namespace ServerMsgs
using ServerMsg = ServerMsgs::Container;

} // namespace sd
} // namespace com

#endif // COM_SD_SERVER_MSG_HPP
