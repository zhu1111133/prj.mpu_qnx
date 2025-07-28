//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_CONFIG_COMMON_HPP
#define COM_CONFIG_COMMON_HPP

#include "com/Types.hpp"

#include <cstring>

namespace com
{
namespace config
{
/** @brief Special value for requesting no available Instance Ids. */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a config variable, should be kept here for better readability and maintenance.
static constexpr InstanceId NO_INSTANCE_IDS{0xFFFFFFFFU};
// clang-format on

/** @brief Special value for requesting no minor version. */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a config variable, should be kept here for better readability and maintenance.
static constexpr MinorVersion NO_MINOR_VERSION{0xFFFFFFFFU};
// clang-format on

/** @brief Special value for requesting any minor version. */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a config variable, should be kept here for better readability and maintenance.
static constexpr MinorVersion ANY_MINOR_VERSION{0xFFFFFFFFU};
// clang-format on

/**
 * @brief service ID and major version.
 */
struct VersionedServiceId
{
    /** @brief Less-than operator. */
    inline bool operator<(VersionedServiceId other) const
    {
        if (serviceId == other.serviceId)
        {
            return majorVer < other.majorVer;
        }
        else
        {
            return serviceId < other.serviceId;
        }
    }

    /** @brief Equality operator. */
    bool operator==(VersionedServiceId versionedServiceId) const
    {
        if ((versionedServiceId.serviceId == serviceId) && (versionedServiceId.majorVer == majorVer))
            return true;
        else
            return false;
    }

    /** @brief The service id. */
    ServiceId serviceId{};
    /** @brief The major version. */
    MajorVersion majorVer{};
};

/**
 * @brief InstanceId and minor version.
 */
// clang-format off
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "After discussions, It was decided that a rule checker is sufficient for this rule when it applies to structs/unions.", true); */
// clang-format on
struct VersionedInstanceId
{
    /** @brief The instance id. */
    InstanceId instanceId;
    /** @brief The minor version. */
    MinorVersion minorVersion;
};

/**
 * @brief Instance id with required minor version info.
 */
struct RequiredVersionedInstanceId
{
    /** @brief Default constructor needed for std::array. */
    RequiredVersionedInstanceId() = default;

    /** @brief Constructor needed for emplacement semantics. */
    RequiredVersionedInstanceId(const InstanceIdentifier& instanceIdentifier,
                                const MinorVersion minorVer,
                                bool minimumMinorVersionFlag)
        : instanceId(instanceIdentifier.getInstanceId()),
          minorVersion(minorVer),
          minimumMinorVersionFlag(minimumMinorVersionFlag)
    {
    }

    /** @brief Constructor needed for emplacement semantics. */
    RequiredVersionedInstanceId(InstanceId instanceId, const MinorVersion minorVer, bool minimumMinorVersionFlag)
        : instanceId(instanceId), minorVersion(minorVer), minimumMinorVersionFlag(minimumMinorVersionFlag)
    {
    }

    /** @brief Equality operator. */
    bool operator==(RequiredVersionedInstanceId requiredVersionedInstanceId) const
    {
        if ((requiredVersionedInstanceId.instanceId == instanceId)
            && (requiredVersionedInstanceId.minorVersion == minorVersion)
            && (requiredVersionedInstanceId.minimumMinorVersionFlag == minimumMinorVersionFlag))
            return true;
        else
            return false;
    }

    /** @brief The instance id. */
    InstanceId instanceId{};
    /** @brief The minor version. */
    MinorVersion minorVersion{};
    /** @brief The minimum minor version flag. */
    bool minimumMinorVersionFlag{};
};

/**
 * @brief Context of any deployment config.
 *
 * The context is a container, which consists of all information relevant
 * to the deployment, but not specific to Events, Fields or Methods.
 */
// clang-format off
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "After discussions, It was decided that a rule checker is sufficient for this rule when it applies to structs/unions.", true); */
// clang-format on
struct DeploymentContext
{
    const char* serviceName;      ///< The name of the deployed service.
    InstanceId instanceId;        ///< The Instance ID.
    ServiceId serviceInterfaceId; ///< The Service Interface ID.
    MajorVersion majorVer;        ///< The SOME/IP or IPC Service Interface Major Version.
};

} // namespace config
} // namespace com

#endif // COM_CONFIG_COMMON_HPP
