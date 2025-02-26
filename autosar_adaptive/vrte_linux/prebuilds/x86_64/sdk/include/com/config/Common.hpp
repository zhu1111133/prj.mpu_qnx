/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_CONFIG_COMMON_HPP
#define COM_CONFIG_COMMON_HPP

#include "com/Types.hpp"

#include <cstring>

namespace com
{
namespace config
{
/**
 * @brief Definition of a ServiceId, MajorVersion, MinorVersion & InstanceId used in the deployment.
 *
 * @todo
 * Mixture of IPC and SOME/IP deployment characteristics.
 */
using ServiceId    = uint64_t;
using MajorVersion = uint8_t;
using MinorVersion = uint32_t;
using InstanceId   = uint32_t;

/** @brief Special value for requesting all available Instance Ids. */
static constexpr InstanceId ALL_INSTANCE_IDS = 0xFFFFFFFFU;

/**
 * @brief Special value for requesting all available Instance Ids.
 *
 * @todo
 * Inconsistency, required for instance specifier resolving, clean up.
 */
static constexpr InstanceId ALL_INSTANCE_IDS_SOMEIP = 0xFFFFU;

/** @brief Special value for requesting no available Instance Ids. */
static constexpr InstanceId NO_INSTANCE_IDS = 0xFFFFFFFFU;

/** @brief Special value for requesting no minor version. */
static constexpr MinorVersion NO_MINOR_VERSION = 0xFFFFFFFFU;

/** @brief Special value for requesting any minor version. */
static constexpr MinorVersion ANY_MINOR_VERSION = 0xFFFFFFFFU;

/**
 * @brief service ID and major version.
 */
struct VersionedServiceId
{
    /** @brief Less-than operator. */
    inline bool operator<(const VersionedServiceId& other) const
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
    bool operator==(const VersionedServiceId& versionedServiceId) const
    {
        if (versionedServiceId.serviceId == serviceId && versionedServiceId.majorVer == majorVer)
            return true;
        else
            return false;
    }

    /** @brief The service id. */
    ServiceId serviceId;
    /** @brief The major version. */
    MajorVersion majorVer;
};

/**
 * @brief InstanceId and minor version.
 */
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
    /** @brief Constructor needed for emplacement semantics. */
    RequiredVersionedInstanceId(const InstanceIdentifier& instanceIdentifier,
                                const MinorVersion minorVer,
                                bool minimumMinorVersionFlag)
        : instanceId(instanceIdentifier), minorVersion(minorVer), minimumMinorVersionFlag(minimumMinorVersionFlag)
    {
    }

    /** @brief Constructor needed for emplacement semantics. */
    RequiredVersionedInstanceId(const InstanceId& instanceId, const MinorVersion minorVer, bool minimumMinorVersionFlag)
        : instanceId(instanceId), minorVersion(minorVer), minimumMinorVersionFlag(minimumMinorVersionFlag)
    {
    }

    /** @brief Equality operator. */
    bool operator==(const RequiredVersionedInstanceId& requiredVersionedInstanceId) const
    {
        if (requiredVersionedInstanceId.instanceId == instanceId
            && requiredVersionedInstanceId.minorVersion == minorVersion
            && requiredVersionedInstanceId.minimumMinorVersionFlag == minimumMinorVersionFlag)
            return true;
        else
            return false;
    }

    /** @brief The instance id. */
    InstanceId instanceId;
    /** @brief The minor version. */
    MinorVersion minorVersion;
    /** @brief The minimum minor version flag. */
    bool minimumMinorVersionFlag;
};

} // namespace config
} // namespace com

#endif // COM_CONFIG_COMMON_HPP
