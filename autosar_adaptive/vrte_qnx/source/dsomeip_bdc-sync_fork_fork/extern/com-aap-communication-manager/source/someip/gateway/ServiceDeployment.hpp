/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_SERVICEDEPLOYMENT_HPP
#define COM_SOMEIP_SERVICEDEPLOYMENT_HPP

#include "Types.hpp"
#include "sd/Service.hpp"

namespace com
{
namespace someip
{
/** @brief Special value for definition no minor version. */
static constexpr MinorVersion NO_MINOR_VERSION{sd::NO_MINOR_VERSION};

/**
 * @brief Definition of a service deployment as combination of service id and instance id.
 */
struct ServiceDeployment
{
    // Make sure the some/ip definitions stay the same, otherwise the operator< method breaks.
    static_assert(sizeof(ServiceId) == 2UL, "ServiceId must be two bytes");
    static_assert(sizeof(InstanceId) == 4UL, "InstanceId must be four bytes"); //56667
    static_assert(sizeof(MajorVersion) == 1UL, "MajorVersion must be one byte");
    static_assert(sizeof(MinorVersion) == 4UL, "MinorVersion must be four bytes");

    /** @brief Less-than operator. */
    inline bool operator<(ServiceDeployment other) const
    {
        return std::tie(serviceId, instanceId, majorVer, minorVer)
               < std::tie(other.serviceId, other.instanceId, other.majorVer, other.minorVer);
    }

    /** @brief The some/ip service id. */
    ServiceId serviceId{};
    /** @brief The some/ip major version. */
    MajorVersion majorVer{};
    /** @brief The some/ip minor version. */
    MinorVersion minorVer{};
    /** @brief The some/ip instance id. */
    InstanceId instanceId{};
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_SERVICEDEPLOYMENT_HPP
