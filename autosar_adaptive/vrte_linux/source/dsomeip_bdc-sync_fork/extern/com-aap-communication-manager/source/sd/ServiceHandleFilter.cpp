/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "sd/ServiceHandleFilter.hpp"

#include "utils/Logger.hpp"

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

ServiceHandleContainer ServiceHandleFilter::Apply(
    const ServiceHandleContainer& serviceHandles,
    const SomeIpRequiredServiceInstanceContainer& someIpRequiredServiceInstances,
    const config::Service& serviceCfg)
{
    static_cast<void>(serviceCfg);
    ServiceHandleContainer filteredServiceHandles;
    for (auto& serviceHandle : serviceHandles)
    {
        auto foundInstanceId = static_cast<config::InstanceId>(serviceHandle.GetInstanceId());

        for (auto& someIpRequiredServiceInstance : someIpRequiredServiceInstances)
        {
            if (someIpRequiredServiceInstance.instanceId == config::ALL_INSTANCE_IDS_SOMEIP)
            {
                if (serviceCfg.getSomeIpRequiredServiceInstance(static_cast<uint16_t>(foundInstanceId)) == nullptr)
                {
                    Logger::GetInstance().LogVerbose()
                        << "Filtered out service handle (instanceId" << foundInstanceId << ", minorVersion"
                        << GetMinorVersion(serviceHandle) << "), the found service instance is not configured!";
                    continue;
                }
            }
            else if (someIpRequiredServiceInstance.instanceId != foundInstanceId)
            {
                continue;
            }
            if (someIpRequiredServiceInstance.minimumMinorVersionFlag)
            {
                if (GetMinorVersion(serviceHandle) < someIpRequiredServiceInstance.minorVersion)
                {
                    Logger::GetInstance().LogVerbose()
                        << "Filtered out service handle (instanceId" << foundInstanceId << ", minorVersion"
                        << GetMinorVersion(serviceHandle)
                        << "), the minor version is smaller than the required minor version.";
                    continue;
                }
            }
            else
            {
                if (someIpRequiredServiceInstance.minorVersion != config::ANY_MINOR_VERSION
                    && someIpRequiredServiceInstance.minorVersion != GetMinorVersion(serviceHandle))
                {
                    Logger::GetInstance().LogVerbose()
                        << "Filtered out service handle (instanceId" << foundInstanceId << ", minorVersion"
                        << GetMinorVersion(serviceHandle)
                        << "), the minor version is not equal to the required minor version.";
                    continue;
                }
            }

            bool blacklisted          = false;
            auto& blacklistedVersions = someIpRequiredServiceInstance.blacklistedVersions;
            for (auto& blacklistedVersion : blacklistedVersions)
            {
                if (blacklistedVersion == GetMinorVersion(serviceHandle))
                {
                    Logger::GetInstance().LogVerbose()
                        << "Filtered out service handle (instanceId" << foundInstanceId << ", minorVersion"
                        << GetMinorVersion(serviceHandle) << "), the minor version is blacklisted.";
                    blacklisted = true;
                    break;
                }
            }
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
