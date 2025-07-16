/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "sd/Runtime.hpp"

#include "ara/core/variant.h"
#include "ara/runtime.h"
#include "pipc/sd/Runtime.hpp"
#include "sd/Config.hpp"
#include "sd/ServiceHandleFilter.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

Runtime::Runtime()
    : findServiceDispatcher_(),
      ipcClient_(findServiceDispatcher_, pipc::sd::Runtime::GetInstance().getSdSocket(), SdPortIpc),
      someIpClient_(findServiceDispatcher_,
                    NetworkBindingEnum::SOME_IP,
                    ProviderIdSomeIp,
                    SdPortSomeIp,
                    pipc::sd::Runtime::GetInstance())
{
    findServiceDispatcher_.start();
    ipcClient_.doRegistration();
    // HINT:
    // Someip client registers itself upon first usage
}

Runtime::~Runtime()
{
    ipcClient_.doUnregistration();
    someIpClient_.doUnregistration();
    pipc::sd::Runtime::GetInstance().threadSync();
}

Runtime& Runtime::GetInstance()
{
    static Runtime runtime{};
    return runtime;
}

/**
 * @brief Overrides of the ARA SD IRuntime interface.
 */

Result<void> Runtime::registerSkeleton(const InstanceIdentifier& instance, const config::Service& serviceCfg)
{
    switch (instance.getDeploymentType())
    {
    case NetworkBindingEnum::IPC:
    {
        auto providedInstance    = serviceCfg.getIpcProvidedServiceInstance();
        auto versionedInstanceId = providedInstance->getVersionedInstanceId(instance);
        auto versionedServiceId  = providedInstance->serviceInterface->getVersionedServiceId();
        return ipcClient_.registerSkeleton(versionedServiceId, versionedInstanceId);
    }
    case NetworkBindingEnum::SOME_IP:
    {
        auto providedInstance = serviceCfg.getSomeIpProvidedServiceInstance(instance);
        // HINT:
        // Can only happen due to an internal error, a Skeleton's createSkeleton method should have already
        // checked for an existing configuration
        if (!providedInstance)
        {
            Logger::GetInstance().LogError() << "No valid configuration found for SOME/IP provided instance id"
                                             << static_cast<config::InstanceId>(instance);
            return Result<void>::FromError(ComErrc::kNetworkBindingFailure);
        }

        auto versionedInstanceId = providedInstance->getVersionedInstanceId();
        auto versionedServiceId  = providedInstance->serviceInterface->getVersionedServiceId();
        return someIpClient_.registerSkeleton(versionedServiceId, versionedInstanceId);
    }
    case NetworkBindingEnum::UNKNOWN:
    default:
    {
        return Result<void>::FromError(ComErrc::kInvalidInstanceIdentifierString);
    }
    }
}

void Runtime::unregisterSkeleton(const InstanceIdentifier& instance, const config::Service& serviceCfg)
{
    switch (instance.getDeploymentType())
    {
    case NetworkBindingEnum::IPC:
    {
        auto providedInstance    = serviceCfg.getIpcProvidedServiceInstance();
        auto versionedInstanceId = providedInstance->getVersionedInstanceId(instance);
        auto versionedServiceId  = providedInstance->serviceInterface->getVersionedServiceId();
        ipcClient_.unregisterSkeleton(versionedServiceId, versionedInstanceId);
        break;
    }
    case NetworkBindingEnum::SOME_IP:
    {
        auto providedInstance = serviceCfg.getSomeIpProvidedServiceInstance(instance);
        // HINT:
        // No need to check for nullptr, as registerSkeleton was already successful
        auto versionedInstanceId = providedInstance->getVersionedInstanceId();
        auto versionedServiceId  = providedInstance->serviceInterface->getVersionedServiceId();
        someIpClient_.unregisterSkeleton(versionedServiceId, versionedInstanceId);
        break;
    }
    // HINT:
    // Unreachable code, as registerSkeleton was already succesful
    case NetworkBindingEnum::UNKNOWN:
    default:
    {
        return;
    }
    }
}

Result<void> Runtime::registerProxy(const InstanceIdentifier&, const config::Service&)
{
    return Result<void>::FromValue();
}

void Runtime::offerService(const InstanceIdentifier& instance, const config::Service& serviceCfg)
{
    switch (instance.getDeploymentType())
    {
    case NetworkBindingEnum::IPC:
    {
        auto providedInstance    = serviceCfg.getIpcProvidedServiceInstance();
        auto versionedInstanceId = providedInstance->getVersionedInstanceId(instance);
        auto versionedServiceId  = providedInstance->serviceInterface->getVersionedServiceId();
        ipcClient_.offerService(versionedServiceId, versionedInstanceId);
        // ARA SD sync to reduce backpressure on the socket to the daemon
        // (implicitly includes PIPC SD sync, as both run on the same socket)
        ipcClient_.sdSync();
        return;
    }
    case NetworkBindingEnum::SOME_IP:
    {
        auto providedInstance = serviceCfg.getSomeIpProvidedServiceInstance(instance);
        // HINT:
        // No need to check for nullptr, as registerSkeleton was already successful
        auto versionedInstanceId = providedInstance->getVersionedInstanceId();
        auto versionedServiceId  = providedInstance->serviceInterface->getVersionedServiceId();
        someIpClient_.offerService(versionedServiceId, versionedInstanceId);
        // PIPC SD sync to reduce backpressure on the socket to the daemon
        pipc::sd::Runtime::GetInstance().sdSync();
        // ARA SD sync to reduce backpressure on the socket to the gateway
        someIpClient_.sdSync();
        return;
    }
    // HINT:
    // Unreachable code, as registerSkeleton was already succesful
    case NetworkBindingEnum::UNKNOWN:
    default:
    {
        return;
    }
    }
}

void Runtime::stopOfferService(const InstanceIdentifier& instance, const config::Service& serviceCfg)
{
    switch (instance.getDeploymentType())
    {
    case NetworkBindingEnum::IPC:
    {
        auto providedInstance    = serviceCfg.getIpcProvidedServiceInstance();
        auto versionedInstanceId = providedInstance->getVersionedInstanceId(instance);
        auto versionedServiceId  = providedInstance->serviceInterface->getVersionedServiceId();
        ipcClient_.stopOfferService(versionedServiceId, versionedInstanceId);
        // ARA SD sync to reduce backpressure on the socket to the daemon
        // (implicitly includes PIPC SD sync, as both run on the same socket)
        ipcClient_.sdSync();
        return;
    }
    case NetworkBindingEnum::SOME_IP:
    {
        auto providedInstance = serviceCfg.getSomeIpProvidedServiceInstance(instance);
        // HINT:
        // No need to check for nullptr, as registerSkeleton was already successful
        auto versionedInstanceId = providedInstance->getVersionedInstanceId();
        auto versionedServiceId  = providedInstance->serviceInterface->getVersionedServiceId();
        someIpClient_.stopOfferService(versionedServiceId, versionedInstanceId);
        // PIPC SD sync to reduce backpressure on the socket to the daemon
        pipc::sd::Runtime::GetInstance().sdSync();
        // ARA SD sync to reduce backpressure on the socket to the gateway
        someIpClient_.sdSync();
        return;
    }
    // HINT:
    // Unreachable code, as registerSkeleton was already succesful
    case NetworkBindingEnum::UNKNOWN:
    default:
    {
        return;
    }
    }
}

Result<ServiceHandleContainer> Runtime::findService(const InstanceIdentifier& instance,
                                                    const config::Service& serviceCfg)
{
    switch (instance.getDeploymentType())
    {
    case NetworkBindingEnum::IPC:
    {
        auto requiredInstance            = serviceCfg.getIpcRequiredServiceInstance();
        auto requiredVersionedInstanceId = requiredInstance->getRequiredVersionedInstanceId(instance);
        auto versionedServiceId          = requiredInstance->serviceInterface->getVersionedServiceId();
        return ipcClient_.findService(versionedServiceId, {requiredVersionedInstanceId});
    }
    case NetworkBindingEnum::SOME_IP:
    {
        auto requiredInstance = serviceCfg.getSomeIpRequiredServiceInstance(instance);
        if (!requiredInstance)
        {
            return Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure);
        }
        auto requiredVersionedInstanceId = requiredInstance->getRequiredVersionedInstanceId();
        auto versionedServiceId          = requiredInstance->serviceInterface->getVersionedServiceId();

        auto serviceHandlesResult = someIpClient_.findService(versionedServiceId, {requiredVersionedInstanceId});
        if (!serviceHandlesResult.HasValue())
        {
            return serviceHandlesResult;
        }

        return ServiceHandleFilter::Apply(serviceHandlesResult.Value(), {*requiredInstance}, serviceCfg);
    }
    case NetworkBindingEnum::UNKNOWN:
    default:
    {
        return Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure);
    }
    }
}

Result<ServiceHandleContainer> Runtime::findService(const InstanceSpecifier& specifier,
                                                    const config::Service& serviceCfg)
{
    // TODO:
    // Consider possibility of a container with different bindings. Currently only SOME/IP supported for instance specifiers.
    auto someIpRequiredServiceInstancesResult = GetSomeIpRequiredServiceInstances(specifier, serviceCfg);
    if (!someIpRequiredServiceInstancesResult.HasValue())
    {
        return Result<ServiceHandleContainer>::FromError(someIpRequiredServiceInstancesResult.Error());
    }

    // TODO:
    // Consider possibility of a container with different service interfaces.
    // Currently we only support one service interface at a time in the ftl generator.
    auto versionedServiceId = serviceCfg.requiredSomeIpServiceInstances[0].serviceInterface->getVersionedServiceId();

    auto serviceHandlesResult = someIpClient_.findService(versionedServiceId,
                                                          GetRequiredVersionedInstanceIds(
                                                              someIpRequiredServiceInstancesResult.Value()));
    if (!serviceHandlesResult.HasValue())
    {
        return serviceHandlesResult;
    }

    return ServiceHandleFilter::Apply(serviceHandlesResult.Value(), someIpRequiredServiceInstancesResult.Value(), serviceCfg);
}

Result<FindServiceHandle> Runtime::startFindService(const FindServiceHandler& findServiceHandler,
                                                    const InstanceIdentifier& instance,
                                                    const config::Service& serviceCfg)
{
    switch (instance.getDeploymentType())
    {
    case NetworkBindingEnum::IPC:
    {
        auto requiredInstance            = serviceCfg.getIpcRequiredServiceInstance();
        auto requiredVersionedInstanceId = requiredInstance->getRequiredVersionedInstanceId(instance);
        auto versionedServiceId          = requiredInstance->serviceInterface->getVersionedServiceId();
        return ipcClient_.startFindService(findServiceHandler, versionedServiceId, {requiredVersionedInstanceId});
    }
    case NetworkBindingEnum::SOME_IP:
    {
        auto requiredInstance = serviceCfg.getSomeIpRequiredServiceInstance(instance);
        if (!requiredInstance)
        {
            return Result<FindServiceHandle>::FromError(ComErrc::kNetworkBindingFailure);
        }
        auto requiredVersionedInstanceId = requiredInstance->getRequiredVersionedInstanceId();
        auto versionedServiceId          = requiredInstance->serviceInterface->getVersionedServiceId();
        return someIpClient_.startFindService(ServiceHandleFilter{std::move(findServiceHandler), {*requiredInstance}, serviceCfg},
                                              versionedServiceId,
                                              {requiredVersionedInstanceId});
    }
    case NetworkBindingEnum::UNKNOWN:
    default:
    {
        return Result<FindServiceHandle>::FromError(ComErrc::kNetworkBindingFailure);
    }
    }
}

Result<FindServiceHandle> Runtime::startFindService(const FindServiceHandler& findServiceHandler,
                                                    const InstanceSpecifier& specifier,
                                                    const config::Service& serviceCfg)
{
    // TODO:
    // Consider possibility of a container with different bindings. Currently only SOME/IP supported for instance specifiers.
    auto someIpRequiredServiceInstancesResult = GetSomeIpRequiredServiceInstances(specifier, serviceCfg);
    if (!someIpRequiredServiceInstancesResult.HasValue())
    {
        return Result<FindServiceHandle>::FromError(someIpRequiredServiceInstancesResult.Error());
    }
    // TODO:
    // Consider possibility of a container with different service interfaces.
    // Currently we only support one service interface at a time in the ftl generator.
    auto versionedServiceId = serviceCfg.requiredSomeIpServiceInstances[0].serviceInterface->getVersionedServiceId();
    auto someIpRequiredServiceInstances = std::move(someIpRequiredServiceInstancesResult.Value());
    auto requiredVersionedInstanceIds   = GetRequiredVersionedInstanceIds(someIpRequiredServiceInstances);
    return someIpClient_.startFindService(ServiceHandleFilter{findServiceHandler,
                                                              std::move(someIpRequiredServiceInstances), serviceCfg},
                                          versionedServiceId,
                                          std::move(requiredVersionedInstanceIds));
}

void Runtime::stopFindService(FindServiceHandle findServiceHandle)
{
    switch (findServiceHandle.binding())
    {
    case NetworkBindingEnum::IPC:
        return ipcClient_.stopFindService(findServiceHandle);
    case NetworkBindingEnum::SOME_IP:
        return someIpClient_.stopFindService(findServiceHandle);
    case NetworkBindingEnum::UNKNOWN:
    default:
        return;
    }
}

/**
 * @brief Private (member) functions.
 */

Result<SomeIpRequiredServiceInstanceContainer> Runtime::GetSomeIpRequiredServiceInstances(
    const InstanceSpecifier& specifier,
    const config::Service& serviceCfg)
{
    auto resolveResult = ara::com::runtime::ResolveInstanceIDs(specifier);
    if (!resolveResult.HasValue())
    {
        return ara::core::Result<SomeIpRequiredServiceInstanceContainer>::FromError(resolveResult.Error());
    }

    auto instanceIdentifiers = std::move(resolveResult.Value());
    if (instanceIdentifiers.empty())
    {
        Logger::GetInstance().LogError() << "The result is empty when calling ResolveInstanceIDs with specifier "
                                         << specifier.ToString() << ".";
        return ara::core::Result<SomeIpRequiredServiceInstanceContainer>::FromError(
            ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }

    SomeIpRequiredServiceInstanceContainer someIpRequiredServiceInstances;
    for (auto& instanceIdentifier : instanceIdentifiers)
    {
        ::com::SetDeploymentType(instanceIdentifier, ::ara::com::DeploymentType::SOME_IP);
        auto someIpRequiredServiceInstance = serviceCfg.getSomeIpRequiredServiceInstance(instanceIdentifier);
        // HINT:
        // Could happen if there is a provided instance returned by ResolveInstanceIDs
        if (!someIpRequiredServiceInstance)
        {
            Logger::GetInstance().LogError()
                << "Failed to get configuration of instance identifier "
                << static_cast<config::InstanceId>(instanceIdentifier)
                << " when calling ResolveInstanceIDs with specifier " << specifier.ToString() << ".";
            return ara::core::Result<SomeIpRequiredServiceInstanceContainer>::FromError(
                ara::com::ComErrc::kNetworkBindingFailure);
        }

        // TODO:
        // The case of specific instanceId and ANY instanceId is not supported yet, use only ANY in that case.
        if (someIpRequiredServiceInstance->instanceId == config::ALL_INSTANCE_IDS_SOMEIP)
        {
            someIpRequiredServiceInstances.clear();
            someIpRequiredServiceInstances.push_back(*someIpRequiredServiceInstance);
            break;
        }
        someIpRequiredServiceInstances.push_back(*someIpRequiredServiceInstance);
    }
    return someIpRequiredServiceInstances;
}

RequiredVersionedInstanceIdContainer Runtime::GetRequiredVersionedInstanceIds(
    const SomeIpRequiredServiceInstanceContainer& someIpRequiredServiceInstances)
{
    RequiredVersionedInstanceIdContainer requiredVersionedInstanceIds;
    for (auto& someIpRequiredServiceInstance : someIpRequiredServiceInstances)
    {
        requiredVersionedInstanceIds.emplace_back(someIpRequiredServiceInstance.instanceId,
                                                  someIpRequiredServiceInstance.minorVersion,
                                                  someIpRequiredServiceInstance.minimumMinorVersionFlag);
    }
    return requiredVersionedInstanceIds;
}

} // namespace sd
} // namespace com
