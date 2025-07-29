//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "sd/Runtime.hpp"

#include "ara/com/com_error_domain.h"
#include "ara/com/types.h"
#include "ara/core/variant.h"
#include "ara/runtime.h"
#include "com/Types.hpp"
#include "config/ClientFlatConfig.hpp"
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
    : IRuntime(),
      implicitIpcClient_(findServiceDispatcher_,
                         pipc::sd::Runtime::GetInstance().getSdSocket(),
                         NetworkBindingEnum::IMPLICIT,
                         SdPortImplicitIpc),
      explicitIpcClient_(findServiceDispatcher_,
                         pipc::sd::Runtime::GetInstance().getSdSocket(),
                         NetworkBindingEnum::IPC,
                         SdPortExplicitIpc),
      someIpClient_(findServiceDispatcher_,
                    NetworkBindingEnum::SOME_IP,
                    Config::ProviderIdSomeIp,
                    SdPortSomeIp,
                    pipc::sd::Runtime::GetInstance())
{
    findServiceDispatcher_.start();
    implicitIpcClient_.doRegistration();
    explicitIpcClient_.doRegistration();
    // HINT:
    // Someip client registers itself upon first usage
}

Runtime::~Runtime()
{
    implicitIpcClient_.doUnregistration();
    explicitIpcClient_.doUnregistration();
    someIpClient_.doUnregistration();
    pipc::sd::Runtime::GetInstance().threadSync();
}

Runtime& Runtime::GetInstance()
{
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true) */
    // clang-format on
    static Runtime runtime;
    return runtime;
}

/**
 * @brief Overrides of the ARA SD IRuntime interface.
 */

Result<void> Runtime::registerSkeleton(const com::config::ProvidedInstance& instance)
{
    // it does not make sense to use a switch here.
    // rational: the instance.get method will return nullptr if the provided instance for its typename is wrong
    // e.g. if called with ipc::ProvidedServiceInstance*, the instance.get<const implicit::ProvidedServiceInstance*>
    // will return false, taking the other branch, checking again and so on.
    if (instance.get<const implicit::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const implicit::ProvidedServiceInstance*>())};
        return registerSkeleton(providedInstance, implicitIpcClient_);
    }
    else if (instance.get<const ipc::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const ipc::ProvidedServiceInstance*>())};
        return registerSkeleton(providedInstance, explicitIpcClient_);
    }

    else if (instance.get<const someip::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const someip::ProvidedServiceInstance*>())};
        return registerSkeleton(providedInstance, someIpClient_);
    }

    else
    {
        return Result<void>::FromError(ComErrc::kInvalidInstanceIdentifierString);
    }
}

void Runtime::unregisterSkeleton(const com::config::ProvidedInstance& instance)
{
    // it does not make sense to use a switch here.
    // rational: the instance.get method will return nullptr if the provided instance for its typename is wrong
    // e.g. if called with ipc::ProvidedServiceInstance*, the instance.get<const implicit::ProvidedServiceInstance*>
    // will return false, taking the other branch, checking again and so on.
    if (instance.get<const implicit::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const implicit::ProvidedServiceInstance*>())};
        return unregisterSkeleton(providedInstance, implicitIpcClient_);
    }
    else if (instance.get<const ipc::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const ipc::ProvidedServiceInstance*>())};
        return unregisterSkeleton(providedInstance, explicitIpcClient_);
    }
    else if (instance.get<const someip::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const someip::ProvidedServiceInstance*>())};
        return unregisterSkeleton(providedInstance, someIpClient_);
    }
    else
    {
        return;
    }
}

Result<void> Runtime::registerProxy(const com::config::RequiredInstance&)
{
    return Result<void>::FromValue();
}

void Runtime::offerService(const com::config::ProvidedInstance& instance)
{
    // it does not make sense to use a switch here.
    // rational: the instance.get method will return nullptr if the provided instance for its typename is wrong
    // e.g. if called with ipc::ProvidedServiceInstance*, the instance.get<const implicit::ProvidedServiceInstance*>
    // will return false, taking the other branch, checking again and so on.
    // the coverage is however not affected, because the existing UT checks for all the cases below, based also
    // on the rational above.
    if (instance.get<const implicit::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const implicit::ProvidedServiceInstance*>())};
        offerService(providedInstance, implicitIpcClient_);
        // ARA SD sync to reduce backpressure on the socket to the daemon
        // (implicitly includes PIPC SD sync, as both run on the same socket)
        implicitIpcClient_.sdSync();
    }
    else if (instance.get<const ipc::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const ipc::ProvidedServiceInstance*>())};
        offerService(providedInstance, explicitIpcClient_);
        // ARA SD sync to reduce backpressure on the socket to the daemon
        // (implicitly includes PIPC SD sync, as both run on the same socket)
        explicitIpcClient_.sdSync();
    }
    else if (instance.get<const someip::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const someip::ProvidedServiceInstance*>())};
        offerService(providedInstance, someIpClient_);
        // PIPC SD sync to reduce backpressure on the socket to the daemon
        pipc::sd::Runtime::GetInstance().sdSync(true);
        // ARA SD sync to reduce backpressure on the socket to the gateway
        someIpClient_.sdSync();
    }
    else
    {
        return;
    }
}

void Runtime::stopOfferService(const com::config::ProvidedInstance& instance)
{
    // it does not make sense to use a switch here.
    // rational: the instance.get method will return nullptr if the provided instance for its typename is wrong
    // e.g. if called with ipc::ProvidedServiceInstance*, the instance.get<const implicit::ProvidedServiceInstance*>
    // will return false, taking the other branch, checking again and so on.
    // the coverage is however not affected, because the existing UT checks for all the cases below, based also
    // on the rational above.
    if (instance.get<const implicit::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const implicit::ProvidedServiceInstance*>())};
        stopOfferService(providedInstance, implicitIpcClient_);
        // ARA SD sync to reduce backpressure on the socket to the daemon
        // (implicitly includes PIPC SD sync, as both run on the same socket)
        implicitIpcClient_.sdSync();
    }
    else if (instance.get<const ipc::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const ipc::ProvidedServiceInstance*>())};
        stopOfferService(providedInstance, explicitIpcClient_);
        // ARA SD sync to reduce backpressure on the socket to the daemon
        // (implicitly includes PIPC SD sync, as both run on the same socket)
        explicitIpcClient_.sdSync();
    }
    else if (instance.get<const someip::ProvidedServiceInstance*>() != nullptr)
    {
        auto providedInstance{*(instance.get<const someip::ProvidedServiceInstance*>())};
        stopOfferService(providedInstance, someIpClient_);
        // PIPC SD sync to reduce backpressure on the socket to the daemon
        pipc::sd::Runtime::GetInstance().sdSync(true);
        // ARA SD sync to reduce backpressure on the socket to the gateway
        someIpClient_.sdSync();
    }
    else
    {
        return;
    }
}

Result<void> Runtime::checkProxyGrant(const com::config::RequiredInstance& instance)
{
    // it does not make sense to use a switch here.
    // rational: the instance.get method will return nullptr if the provided instance for its typename is wrong
    // e.g. if called with ipc::ProvidedServiceInstance*, the instance.get<const implicit::ProvidedServiceInstance*>
    // will return false, taking the other branch, checking again and so on.
    // the coverage is however not affected, because the existing UT checks for all the cases below, based also
    // on the rational above.
    if (instance.get<const implicit::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const implicit::RequiredServiceInstance*>())};
        return checkProxyGrant(requiredInstance, implicitIpcClient_);
    }
    else if (instance.get<const ipc::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const ipc::RequiredServiceInstance*>())};
        return checkProxyGrant(requiredInstance, explicitIpcClient_);
    }
    else if (instance.get<const someip::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const someip::RequiredServiceInstance*>())};
        return checkProxyGrant(requiredInstance, someIpClient_);
    }
    else
    {
        return Result<void>::FromError(ComErrc::kNetworkBindingFailure);
    }
}

Result<ServiceHandleContainer> Runtime::findService(const com::config::RequiredInstance& instance)
{
    // it does not make sense to use a switch here.
    // rational: the instance.get method will return nullptr if the provided instance for its typename is wrong
    // e.g. if called with ipc::ProvidedServiceInstance*, the instance.get<const implicit::ProvidedServiceInstance*>
    // will return false, taking the other branch, checking again and so on.
    // the coverage is however not affected, because the existing UT checks for all the cases below, based also
    // on the rational above.
    if (instance.get<const implicit::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const implicit::RequiredServiceInstance*>())};
        return findService(requiredInstance, implicitIpcClient_);
    }
    else if (instance.get<const ipc::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const ipc::RequiredServiceInstance*>())};
        return findService(requiredInstance, explicitIpcClient_);
    }
    else if (instance.get<const someip::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const someip::RequiredServiceInstance*>())};
        auto serviceHandlesResult{findService(requiredInstance, someIpClient_)};
        if (!serviceHandlesResult.HasValue())
        {
            return serviceHandlesResult;
        }

        return ServiceHandleFilter::Apply(serviceHandlesResult.Value(),
                                          {requiredInstance},
                                          requiredInstance->deployment()->serviceInterfaceName()->c_str());
    }
    else
    {
        return Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure);
    }
}

Result<ServiceHandleContainer> Runtime::findService(const InstanceSpecifier& specifier, const char* interfaceName)
{
    auto allInstanceIdentifiersResult{GetAllInstanceIdentifiers(specifier)};
    if (!allInstanceIdentifiersResult.HasValue())
    {
        return Result<ServiceHandleContainer>::FromError(ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }

    auto someipRequiredServiceInstancesResult = GetSomeIpRequiredServiceInstances(allInstanceIdentifiersResult.Value(),
                                                                                  interfaceName);
    auto ipcRequiredServiceInstancesResult    = GetIpcRequiredServiceInstances(allInstanceIdentifiersResult.Value(),
                                                                            interfaceName);

    if (!someipRequiredServiceInstancesResult.HasValue() || !ipcRequiredServiceInstancesResult.HasValue())
    {
        return Result<ServiceHandleContainer>::FromError(ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }

    ServiceHandleContainer serviceHandleContainer;
    if (someipRequiredServiceInstancesResult.HasValue() && !someipRequiredServiceInstancesResult.Value().empty())
    {
        auto serviceHandlesResult{findService(someipRequiredServiceInstancesResult.Value(), someIpClient_)};
        if (!serviceHandlesResult.HasValue())
        {
            return Result<ServiceHandleContainer>::FromError(serviceHandlesResult.Error());
        }

        auto result = ServiceHandleFilter::Apply(serviceHandlesResult.Value(),
                                                 someipRequiredServiceInstancesResult.Value(),
                                                 interfaceName);
        if (!result.empty())
        {
            for (const auto& serviceHandle : result)
            {
                serviceHandleContainer.push_back(serviceHandle);
            }
        }
    }
    if (ipcRequiredServiceInstancesResult.HasValue() && !ipcRequiredServiceInstancesResult.Value().empty())
    {
        auto result{findService(ipcRequiredServiceInstancesResult.Value(), explicitIpcClient_)};
        if (result.HasValue())
        {
            for (const auto& serviceHandle : result.Value())
            {
                serviceHandleContainer.push_back(serviceHandle);
            }
        }
        else
        {
            return Result<ServiceHandleContainer>::FromError(result.Error());
        }
    }

    return Result<ServiceHandleContainer>::FromValue(serviceHandleContainer);
}

Result<FindServiceHandle> Runtime::startFindService(const FindServiceHandler& findServiceHandler,
                                                    const com::config::RequiredInstance& instance)
{
    // it does not make sense to use a switch here.
    // rational: the instance.get method will return nullptr if the provided instance for its typename is wrong
    // e.g. if called with ipc::ProvidedServiceInstance*, the instance.get<const implicit::ProvidedServiceInstance*>
    // will return false, taking the other branch, checking again and so on.
    if (instance.get<const implicit::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const implicit::RequiredServiceInstance*>())};
        if (requiredInstance == nullptr)
        {
            return Result<FindServiceHandle>::FromError(ComErrc::kNetworkBindingFailure);
        }
        auto requiredVersionedInstanceId{com::config::Service::GetRequiredVersionedInstanceId(*requiredInstance)};
        auto versionedServiceId{com::config::Service::GetVersionedServiceId(*requiredInstance)};

        auto res = implicitIpcClient_.startFindService(findServiceHandler,
                                                       versionedServiceId,
                                                       {requiredVersionedInstanceId});
        if (!res.HasValue())
        {
            return Result<FindServiceHandle>::FromError(res.Error());
        }
        return Result<FindServiceHandle>::FromValue({NetworkBindingEnum::IMPLICIT, static_cast<uint16_t>(res.Value())});
    }
    else if (instance.get<const ipc::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const ipc::RequiredServiceInstance*>())};
        if (requiredInstance == nullptr)
        {
            return Result<FindServiceHandle>::FromError(ComErrc::kNetworkBindingFailure);
        }
        auto requiredVersionedInstanceId{com::config::Service::GetRequiredVersionedInstanceId(*requiredInstance)};
        auto versionedServiceId{com::config::Service::GetVersionedServiceId(*requiredInstance)};

        auto res = explicitIpcClient_.startFindService(findServiceHandler,
                                                       versionedServiceId,
                                                       {requiredVersionedInstanceId});
        if (!res.HasValue())
        {
            return Result<FindServiceHandle>::FromError(res.Error());
        }
        return Result<FindServiceHandle>::FromValue({NetworkBindingEnum::IPC, static_cast<uint16_t>(res.Value())});
    }
    else if (instance.get<const someip::RequiredServiceInstance*>() != nullptr)
    {
        auto requiredInstance{*(instance.get<const someip::RequiredServiceInstance*>())};
        if (requiredInstance == nullptr)
        {
            return Result<FindServiceHandle>::FromError(ComErrc::kNetworkBindingFailure);
        }
        auto requiredVersionedInstanceId{com::config::Service::GetRequiredVersionedInstanceId(*requiredInstance)};
        auto versionedServiceId{com::config::Service::GetVersionedServiceId(*requiredInstance)};

        auto res = someIpClient_.startFindService(ServiceHandleFilter{std::move(findServiceHandler),
                                                                      {requiredInstance},
                                                                      requiredInstance->deployment()
                                                                          ->serviceInterfaceName()
                                                                          ->c_str()},
                                                  versionedServiceId,
                                                  {requiredVersionedInstanceId});
        if (!res.HasValue())
        {
            return Result<FindServiceHandle>::FromError(res.Error());
        }
        return Result<FindServiceHandle>::FromValue({NetworkBindingEnum::SOME_IP, static_cast<uint16_t>(res.Value())});
    }
    else
    {
        return Result<FindServiceHandle>::FromError(ComErrc::kNetworkBindingFailure);
    }
}

Result<FindServiceHandle> Runtime::startFindService(const FindServiceHandler& findServiceHandler,
                                                    const InstanceSpecifier& specifier,
                                                    const char* interfaceName)
{
    auto allInstanceIdentifiers{GetAllInstanceIdentifiers(specifier)};
    if (!allInstanceIdentifiers.HasValue())
    {
        return Result<FindServiceHandle>::FromError(ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }
    auto someIpRequiredServiceInstancesResult = GetSomeIpRequiredServiceInstances(allInstanceIdentifiers.Value(),
                                                                                  interfaceName);
    auto ipcRequiredServiceInstancesResult    = GetIpcRequiredServiceInstances(allInstanceIdentifiers.Value(),
                                                                            interfaceName);

    if (!someIpRequiredServiceInstancesResult.HasValue() || !ipcRequiredServiceInstancesResult.HasValue())
    {
        return Result<FindServiceHandle>::FromError(ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }

    FindServiceHandle findServiceHandle;

    if (someIpRequiredServiceInstancesResult.HasValue() && !someIpRequiredServiceInstancesResult.Value().empty())
    {
        auto versionedServiceId = com::config::Service::GetVersionedServiceId(
            *(someIpRequiredServiceInstancesResult.Value()[0U]));

        auto someIpRequiredServiceInstances{std::move(someIpRequiredServiceInstancesResult.Value())};
        auto requiredVersionedInstanceIds{GetRequiredVersionedInstanceIds(someIpRequiredServiceInstances)};

        auto res = someIpClient_.startFindService(ServiceHandleFilter{findServiceHandler,
                                                                      std::move(someIpRequiredServiceInstances),
                                                                      interfaceName},
                                                  versionedServiceId,
                                                  std::move(requiredVersionedInstanceIds));
        if (!res.HasValue())
        {
            return Result<FindServiceHandle>::FromError(res.Error());
        }
        findServiceHandle.setSomeIpBinding(static_cast<uint16_t>(res.Value()));
    }

    if (ipcRequiredServiceInstancesResult.HasValue() && !ipcRequiredServiceInstancesResult.Value().empty())
    {
        auto versionedServiceId = com::config::Service::GetVersionedServiceId(
            *(ipcRequiredServiceInstancesResult.Value()[0U]));

        auto ipcRequiredServiceInstances{std::move(ipcRequiredServiceInstancesResult.Value())};
        auto requiredVersionedInstanceIds{GetRequiredVersionedInstanceIds(ipcRequiredServiceInstances)};

        // TODO: Apply filter also for all ipc (Start-)FindService.
        auto res = explicitIpcClient_.startFindService(findServiceHandler,
                                                       versionedServiceId,
                                                       std::move(requiredVersionedInstanceIds));
        if (!res.HasValue())
        {
            return Result<FindServiceHandle>::FromError(res.Error());
        }
        findServiceHandle.setIpcBinding(static_cast<uint16_t>(res.Value()));
    }

    return Result<FindServiceHandle>::FromValue(findServiceHandle);
}

void Runtime::stopFindService(FindServiceHandle findServiceHandle)
{
    if (findServiceHandle.hasImplicitBinding())
    {
        implicitIpcClient_.stopFindService(findServiceHandle);
    }
    if (findServiceHandle.hasIpcBinding())
    {
        explicitIpcClient_.stopFindService(findServiceHandle);
    }
    if (findServiceHandle.hasSomeipBinding())
    {
        someIpClient_.stopFindService(findServiceHandle);
    }
}

/**
 * @brief Private (member) functions.
 */

Result<ara::com::InstanceIdentifierContainer> Runtime::GetAllInstanceIdentifiers(const InstanceSpecifier& specifier)
{
    auto resolveResult{ara::com::runtime::ResolveInstanceIDs(specifier)};
    if (!resolveResult.HasValue())
    {
        return ara::core::Result<ara::com::InstanceIdentifierContainer>::FromError(resolveResult.Error());
    }

    auto instanceIdentifiers{std::move(resolveResult.Value())};
    if (instanceIdentifiers.empty())
    {
        Logger::GetInstance().LogError() << "The result is empty when calling ResolveInstanceIDs with specifier "
                                         << specifier.ToString() << ".";
        return ara::core::Result<ara::com::InstanceIdentifierContainer>::FromError(
            ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }
    return instanceIdentifiers;
}

Result<SomeIpRequiredServiceInstanceContainer> Runtime::GetSomeIpRequiredServiceInstances(
    const ara::com::InstanceIdentifierContainer& instanceIdentifiers,
    const char* interfaceName)
{
    SomeIpRequiredServiceInstanceContainer someIpRequiredServiceInstances;
    for (auto& instanceIdentifier : instanceIdentifiers)
    {
        if (instanceIdentifier.getDeploymentType() == ara::com::NetworkBindingEnum::SOME_IP)
        {
            auto requiredInstance = com::config::ClientFlatConfig::GetInstance()
                                        .getSomeipRequiredInstance(instanceIdentifier, interfaceName);
            if (!requiredInstance)
            {
                return ara::core::Result<SomeIpRequiredServiceInstanceContainer>::FromError(
                    ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
            }
            // TODO:
            // The case of specific instanceId and ANY instanceId is not supported yet, use only ANY in that case.
            if (requiredInstance->instanceId() == ALL_INSTANCE_IDS)
            {
                someIpRequiredServiceInstances.clear();
                someIpRequiredServiceInstances.push_back(requiredInstance);
                break;
            }
            someIpRequiredServiceInstances.push_back(requiredInstance);
        }
    }
    return someIpRequiredServiceInstances;
}

Result<IpcRequiredServiceInstanceContainer> Runtime::GetIpcRequiredServiceInstances(
    const ara::com::InstanceIdentifierContainer& instanceIdentifiers,
    const char* interfaceName)
{
    IpcRequiredServiceInstanceContainer ipcRequiredServiceInstanceContainer;
    for (auto& instanceIdentifier : instanceIdentifiers)
    {
        if (instanceIdentifier.getDeploymentType() == ara::com::NetworkBindingEnum::IPC)
        {
            auto requiredInstance = com::config::ClientFlatConfig::GetInstance()
                                        .getIpcRequiredInstance(instanceIdentifier, interfaceName);
            if (!requiredInstance)
            {
                return ara::core::Result<IpcRequiredServiceInstanceContainer>::FromError(
                    ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
            }

            // TODO:
            // The case of specific instanceId and ANY instanceId is not supported yet, use only ANY in that case.
            // This is not supported for IPC. This should be already prohibited by vrte_fs generator and not come to us
            // here at this point.
            ipcRequiredServiceInstanceContainer.push_back(requiredInstance);
        }
    }
    return ipcRequiredServiceInstanceContainer;
}

} // namespace sd
} // namespace com
