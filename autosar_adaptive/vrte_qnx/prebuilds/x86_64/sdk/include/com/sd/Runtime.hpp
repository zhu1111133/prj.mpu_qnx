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

#ifndef COM_SD_RUNTIME_HPP
#define COM_SD_RUNTIME_HPP

#include "Client.hpp"
#include "GatewayClient.hpp"
#include "IRuntime.hpp"
#include "pipc/utils/Optional.hpp"
#include "sd/FindServiceDispatcher.hpp"
#include "sd/Service.hpp"

namespace com
{
namespace sd
{
/**
 * @brief Runtime class for ARA SD.
 *
 * This implementation is most commonly used in all ara::com User Apps.
 * It realizes the Client side of the ARA SD protocol via PIPC & PIMP Sockets.
 */
class Runtime : public IRuntime
{
protected:
    /** @brief Constructor with setup of the SD Clients. */
    Runtime();

public:
    /** @brief Copy constructor not allowed. */
    Runtime(const Runtime&) = delete;

    /** @brief Move constructor not allowed. */
    Runtime(Runtime&&) = delete;

    /** @brief Destructor. */
    ~Runtime() override;

    /** @brief Copy assignment operator not allowed. */
    Runtime& operator=(const Runtime&) = delete;

    /** @brief Move assignment operator not allowed. */
    Runtime& operator=(Runtime&&) = delete;

    /**
     * @brief Returns the runtime instance.
     */
    static Runtime& GetInstance();

    /** @brief Overrides of the ARA SD IRuntime interface. */
    Result<void> registerSkeleton(const com::config::ProvidedInstance& instance) override;
    void unregisterSkeleton(const com::config::ProvidedInstance& instance) override;
    /** @brief Stub for future implementations. */
    Result<void> registerProxy(const com::config::RequiredInstance& instance) override;
    void offerService(const com::config::ProvidedInstance& instance) override;
    void stopOfferService(const com::config::ProvidedInstance& instance) override;
    Result<void> checkProxyGrant(const com::config::RequiredInstance& instance) override;
    Result<ServiceHandleContainer> findService(const com::config::RequiredInstance& instance) override;
    Result<ServiceHandleContainer> findService(const InstanceSpecifier& specifier, const char* interfaceName) override;
    Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                               const com::config::RequiredInstance& instance) override;
    Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                               const InstanceSpecifier& specifier,
                                               const char* interfaceName) override;
    void stopFindService(FindServiceHandle findServiceHandle) override;

private:
    /**
     * @brief Templated function to perform registerSkeleton.
     */
    template<typename ServiceInstanceT, typename ClientT>
    Result<void> registerSkeleton(const ServiceInstanceT* instance, ClientT& client)
    {
        if (EXPECT_UNLIKELY(!instance))
        {
            return Result<void>::FromError(ComErrc::kNetworkBindingFailure);
        }
        auto versionedInstanceId{com::config::Service::GetVersionedInstanceId(*instance)};
        auto versionedServiceId{com::config::Service::GetVersionedServiceId(*instance)};
        return client.registerSkeleton(versionedServiceId, versionedInstanceId);
    }

    /**
     * @brief Templated function to perform unregisteredSkeleton.
     */
    template<typename ServiceInstanceT, typename ClientT>
    void unregisterSkeleton(const ServiceInstanceT* instance, ClientT& client)
    {
        auto versionedInstanceId{com::config::Service::GetVersionedInstanceId(*instance)};
        auto versionedServiceId{com::config::Service::GetVersionedServiceId(*instance)};
        client.unregisterSkeleton(versionedServiceId, versionedInstanceId);
    }

    /**
     * @brief Templated function to perform offerService.
     */
    template<typename ServiceInstanceT, typename ClientT>
    void offerService(const ServiceInstanceT* instance, ClientT& client)
    {
        auto versionedInstanceId{com::config::Service::GetVersionedInstanceId(*instance)};
        auto versionedServiceId{com::config::Service::GetVersionedServiceId(*instance)};
        client.offerService(versionedServiceId, versionedInstanceId);
    }

    /**
     * @brief Templated function to perform stopOfferService.
     */
    template<typename ServiceInstanceT, typename ClientT>
    void stopOfferService(const ServiceInstanceT* instance, ClientT& client)
    {
        auto versionedInstanceId{com::config::Service::GetVersionedInstanceId(*instance)};
        auto versionedServiceId{com::config::Service::GetVersionedServiceId(*instance)};
        client.stopOfferService(versionedServiceId, versionedInstanceId);
    }

    /**
     * @brief Templated function to perfom checkProxyGrant.
     */
    template<typename ServiceInstanceT, typename ClientT>
    Result<void> checkProxyGrant(const ServiceInstanceT* instance, ClientT& client)
    {
        if (EXPECT_UNLIKELY(!instance))
        {
            return Result<void>::FromError(ComErrc::kNetworkBindingFailure);
        }
        ServiceId serviceId{com::config::Service::GetVersionedServiceId(*instance).serviceId};
        InstanceId instanceId{com::config::Service::GetRequiredVersionedInstanceId(*instance).instanceId};
        return client.checkProxyGrant(serviceId, instanceId);
    }

    /**
     * @brief Templated function to perfom findService.
     */
    template<typename ServiceInstanceT, typename ClientT>
    Result<ServiceHandleContainer> findService(const ServiceInstanceT* instance, ClientT& client)
    {
        if (EXPECT_UNLIKELY(!instance))
        {
            return Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure);
        }
        auto requiredVersionedInstanceId{com::config::Service::GetRequiredVersionedInstanceId(*instance)};
        auto versionedServiceId{com::config::Service::GetVersionedServiceId(*instance)};
        return client.findService(versionedServiceId, {requiredVersionedInstanceId});
    }

    /**
     * @brief Templated function to perfom findService.
     *
     * @param instances The function does not check that the vector being empty or not. Ensure that the vector of
     * instances is valid before the invocation of this function.
     * @param client The client on which findService shall be called.
     * @return Result<ServiceHandleContainer> List of Service Handles or the error.
     */
    template<typename ServiceInstanceT, typename ClientT>
    Result<ServiceHandleContainer> findService(const std::vector<ServiceInstanceT*>& instances, ClientT& client)
    {
        // TODO: Check whether we want to check that the ServiceID is equal for each instance.
        ServiceHandleContainer serviceHandles;
        for (auto& instance : instances)
        {
            auto ServiceHandlesResult{findService(instance, client)};
            if (ServiceHandlesResult.HasValue())
            {
                for (const auto& serviceHandle : ServiceHandlesResult.Value())
                {
                    serviceHandles.push_back(serviceHandle);
                }
            }
            else
            {
                // In case the Result contains an Error, return it
                return ServiceHandlesResult;
            }
        }
        return Result<ServiceHandleContainer>::FromValue(serviceHandles);
    }

    /**
     * @brief Resolve the instance specifier to a list instance identifiers.
     *
     * Translates the instance specifier to a list of Instance identifiers.
     *
     * Returns an error if no instances were found.
     *
     * @param specifier The instance specifier.
     * @return Result<InstanceIdentifierContainer> List of Instance Identifiers or the error.
     */
    static Result<InstanceIdentifierContainer> GetAllInstanceIdentifiers(const InstanceSpecifier& specifier);

    /**
     * @brief Resolve a list of instance identifiers to a list of required SOME/IP service instances.
     *
     * Translates a list of instance identifiers to a list of required SOME/IP service instances.
     *
     * Returns an error if no instances were found or if any of the instance identifiers cannot be
     * resolved to a valid required instance.
     *
     * @param instanceIdentifiers The list of instance identifiers.
     * @param interfaceName The name of the interface.
     * @return Result<SomeIpRequiredServiceInstanceContainer> List of required service instances or the error.
     */
    static Result<SomeIpRequiredServiceInstanceContainer> GetSomeIpRequiredServiceInstances(
        const ara::com::InstanceIdentifierContainer& instanceIdentifiers,
        const char* interfaceName);

    /**
     * @brief Resolve a list of instance identifiers to a list of required IPC service instances.
     *
     * Translates a list of instance identifiers to a list of required IPC service instances.
     *
     * Returns an error if no instances were found or if any of the instance identifiers cannot be
     * resolved to a valid required instance.
     *
     * @param instanceIdentifiers The list of instance identifiers.
     * @param interfaceName The name of the interface.
     * @return Result<IpcRequiredServiceInstanceContainer> List of required service instances or the error.
     */
    static Result<IpcRequiredServiceInstanceContainer> GetIpcRequiredServiceInstances(
        const ara::com::InstanceIdentifierContainer& instanceIdentifiers,
        const char* interfaceName);

    /**
     * @brief Translate a list of RequiredServiceInstances to a list of RequiredVersionedInstanceIds.
     *
     * This helper function is required to make a find service request generic
     * (as there is no clean separation between requesting IPC and SOME/IP instances).
     *
     * @param requiredServiceInstances The required service instances.
     * @return RequiredVersionedInstanceIdContainer The generic required service instance ids.
     */
    template<typename ServiceInstanceContainerT>
    static RequiredVersionedInstanceIdContainer GetRequiredVersionedInstanceIds(
        const ServiceInstanceContainerT& requiredServiceInstances)
    {
        RequiredVersionedInstanceIdContainer requiredVersionedInstanceIds;
        for (const auto& requiredInstance : requiredServiceInstances)
        {
            requiredVersionedInstanceIds.emplace_back(
                com::config::Service::GetRequiredVersionedInstanceId(*requiredInstance));
        }
        return requiredVersionedInstanceIds;
    }

    /** @brief Dispatcher to handle calling of FindServiceHandlers. */
    FindServiceDispatcher findServiceDispatcher_{};
    /** @brief The SD Client for Implicit Ipc deployments. */
    Client implicitIpcClient_;
    /** @brief The SD Client for Explicit Ipc deployments. */
    Client explicitIpcClient_;
    /** @brief The SD Client for Some/Ip deployments. */
    GatewayClient someIpClient_;
};

} // namespace sd
} // namespace com

#endif // COM_SD_RUNTIME_HPP
