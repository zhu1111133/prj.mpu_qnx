//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "sd/ServiceHandleFilter.hpp"

#include "config/ClientFlatConfig.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

/**
 * @brief Check whether there is a matching minor version on the blacklist.
 * @param someIpRequiredServiceInstance  Someip instance to get the blacklist version.
 * @param serviceHandle                  Service instance to get the minor version.
 * @return result
 *   - true if matching.
 *   - false if Not matching.
 */
static inline bool CheckBlacklistedVersion(
    const COMCLIENTFlatBuffer::RequiredSomeipInstance& someIpRequiredServiceInstance,
    const com::ServiceHandle& serviceHandle)
{
    bool blacklisted{false};

    if (someIpRequiredServiceInstance.blacklistVersions())
    {
        uint32_t currentMinorVersion{serviceHandle.GetMinorVersion()};

        for (const auto& blacklistedVersion : *someIpRequiredServiceInstance.blacklistVersions())
        {
            if (blacklistedVersion->minorVersion() == currentMinorVersion)
            {
                InstanceId foundInstanceId = static_cast<::com::InstanceId>(
                    serviceHandle.GetInstanceId().getInstanceId());

                Logger::GetInstance().LogVerbose()
                    << "Filtered out service handle (instanceId" << foundInstanceId << ", minorVersion"
                    << currentMinorVersion << "), the minor version is blacklisted.";
                blacklisted = true;
                break;
            }
        }
    }
    return blacklisted;
}

ServiceHandleContainer ServiceHandleFilter::Apply(
    const ServiceHandleContainer& serviceHandles,
    const SomeIpRequiredServiceInstanceContainer& someIpRequiredServiceInstances,
    const char* interfaceName)
{
    ServiceHandleContainer filteredServiceHandles;
    for (auto& serviceHandle : serviceHandles)
    {
        ::com::InstanceId foundInstanceId = static_cast<::com::InstanceId>(
            serviceHandle.GetInstanceId().getInstanceId());

        for (const auto& someIpRequiredServiceInstance : someIpRequiredServiceInstances)
        {
            if (someIpRequiredServiceInstance->instanceId() == ALL_INSTANCE_IDS)
            {
                if (com::config::ClientFlatConfig::GetInstance().getSomeipRequiredInstance(serviceHandle.GetInstanceId(),
                                                                                           interfaceName)
                    == nullptr)
                {
                    Logger::GetInstance().LogVerbose()
                        << "Filtered out service handle (instanceId" << foundInstanceId << ", minorVersion"
                        << serviceHandle.GetMinorVersion() << "), the found service instance is not configured!";
                    continue;
                }
            }
            else if (someIpRequiredServiceInstance->instanceId() != foundInstanceId)
            {
                continue;
            }
            if (someIpRequiredServiceInstance->minimumMinorVersionFlag())
            {
                if (serviceHandle.GetMinorVersion() < someIpRequiredServiceInstance->requiredMinVersion())
                {
                    Logger::GetInstance().LogVerbose()
                        << "Filtered out service handle (instanceId" << foundInstanceId << ", minorVersion"
                        << serviceHandle.GetMinorVersion()
                        << "), the minor version is smaller than the required minor version.";
                    continue;
                }
            }
            else
            {
                if (someIpRequiredServiceInstance->requiredMinVersion() != config::ANY_MINOR_VERSION
                    && someIpRequiredServiceInstance->requiredMinVersion() != serviceHandle.GetMinorVersion())
                {
                    Logger::GetInstance().LogVerbose()
                        << "Filtered out service handle (instanceId" << foundInstanceId << ", minorVersion"
                        << serviceHandle.GetMinorVersion()
                        << "), the minor version is not equal to the required minor version.";
                    continue;
                }
            }

            bool blacklisted{CheckBlacklistedVersion(*someIpRequiredServiceInstance, serviceHandle)};
            if (!blacklisted)
            {
                filteredServiceHandles.push_back(serviceHandle);
                break;
            }
        }
    }
    return filteredServiceHandles;
}

} // namespace sd
} // namespace com
