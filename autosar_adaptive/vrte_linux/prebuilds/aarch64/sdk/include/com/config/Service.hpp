#ifndef COM_CONFIG_SERVICE_HPP
#define COM_CONFIG_SERVICE_HPP

#include "ipc/Service.hpp"
#include "someip/Service.hpp"

namespace com
{
namespace config
{
/**
 * @brief Top-level element for a service deployment configuration.
 */
struct Service
{
    /**
     * @brief Get a provided service instance of a IPC deployment.
     */
    const ipc::ProvidedServiceInstance* getIpcProvidedServiceInstance() const
    {
        return &providedIpcServiceInstances[0];
    }

    /**
     * @brief Get a required service instance of a IPC deployment.
     */
    const ipc::RequiredServiceInstance* getIpcRequiredServiceInstance() const
    {
        return &requiredIpcServiceInstances[0];
    }

    /**
     * @brief Get the deployment context of a IPC deployment.
     */
    ipc::DeploymentContext getIpcDeploymentContext(const ara::com::InstanceIdentifier& instanceIdentifier) const
    {
        return ipc::DeploymentContext{serviceName,
                                      instanceIdentifier,
                                      providedIpcServiceInstances[0].serviceInterface->serviceInterfaceId};
    }

    /**
     * @brief Get a provided service instance of a SOME/IP deployment.
     */
    const someip::ProvidedServiceInstance* getSomeIpProvidedServiceInstance(
        const ara::com::InstanceIdentifier& instanceIdentifier) const
    {
        for (auto& providedInstance : providedSomeIpServiceInstances)
        {
            if (providedInstance.instanceId == static_cast<uint16_t>(instanceIdentifier))
            {
                return &providedInstance;
            }
        }
        return nullptr;
    }

    /**
     * @brief Get a required service instance of a SOME/IP deployment.
     */
    const someip::RequiredServiceInstance* getSomeIpRequiredServiceInstance(
        const ara::com::InstanceIdentifier& instanceIdentifier) const
    {
        for (auto& requiredInstance : requiredSomeIpServiceInstances)
        {
            if (requiredInstance.instanceId == static_cast<uint16_t>(instanceIdentifier))
            {
                return &requiredInstance;
            }
        }
        return nullptr;
    }

    /**
     * @brief Get a required service instance of a SOME/IP deployment.
     */
    const someip::RequiredServiceInstance* getSomeIpRequiredServiceInstance(
        uint16_t instanceId) const
    {
        for (auto& requiredInstance : requiredSomeIpServiceInstances)
        {
            if (requiredInstance.instanceId == instanceId)
            {
                return &requiredInstance;
            }
        }
        return nullptr;
    }

    /**
     * @brief Get the deployment context of a SOME/IP deployment.
     */
    someip::DeploymentContext getSomeIpDeploymentContext(const someip::ProvidedServiceInstance& providedInstance) const
    {
        return someip::DeploymentContext{serviceName,
                                         providedInstance.instanceId,
                                         providedInstance.serviceInterface->serviceInterfaceId,
                                         providedInstance.serviceInterface->majorVer};
    }

    /**
     * @brief Get the deployment context of a SOME/IP deployment.
     */
    someip::DeploymentContext getSomeIpDeploymentContext(const someip::RequiredServiceInstance& requiredInstance) const
    {
        return someip::DeploymentContext{serviceName,
                                         requiredInstance.instanceId,
                                         requiredInstance.serviceInterface->serviceInterfaceId,
                                         requiredInstance.serviceInterface->majorVer};
    }

    /** @brief Name of the service interface. */
    const char* serviceName;
    /** @brief List of provided IPC service instances. */
    utils::const_array_ref<ipc::ProvidedServiceInstance> providedIpcServiceInstances;
    /** @brief List of required IPC service instances. */
    utils::const_array_ref<ipc::RequiredServiceInstance> requiredIpcServiceInstances;
    /** @brief List of provided SOME/IP service instances. */
    utils::const_array_ref<someip::ProvidedServiceInstance> providedSomeIpServiceInstances;
    /** @brief List of required SOME/IP service instances. */
    utils::const_array_ref<someip::RequiredServiceInstance> requiredSomeIpServiceInstances;
};

} // namespace config
} // namespace com

#endif // COM_CONFIG_SERVICE_HPP
