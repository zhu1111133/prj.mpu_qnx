//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Proxy.hpp
/// @brief     Library part of the proxy class
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#ifndef COM_SERVICE_DEPLOYMENT_PROXY_HPP
#define COM_SERVICE_DEPLOYMENT_PROXY_HPP

#include "ProxyFactory.hpp"
#include "ara/com/types.h"
#include "config/Service.hpp"
#include "sd/Service.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace service_deployment
{
using Logger = utils::Logger;
/**
 * @brief Base class for a Proxy.
 *
 * This class is the entry point for all generated proxy classes, which shall inherit from it.
 * It offers an API for proxy creation and can be extended later to provide other common
 * functions, which AUTOSAR demands (e.g. move semantics).
 */
class Proxy
{
protected:
    /** \brief This class is not constructible on its own */
    Proxy() = default;

    /** @brief Virtual Destructor. */
    virtual ~Proxy()
    {
    }

    /** @brief Callback for initializing the Proxy's components. */
    template<typename... TComponents>
    void init(TComponents&... components)
    {
        initComponents(components...);
    }

    /** @brief Callback for deinitializing the Proxy's components. */
    template<typename TComponent, typename... TComponents>
    void deinit(TComponent& component, TComponents&... components)
    {
        deinitComponents(component, components...);
        // Thread sync to ensure the components are no longer accessed in other threads
        pipc::sd::Runtime::GetInstance().threadSync();
    }

    /** @brief Callback for deinitializing a Proxy without components. */
    void deinit()
    {
    }

    /**
     * \brief Function for instantiating a static config-based Proxy
     *
     * This function gets the instanceId, ConfigContainer and the actual events, field and methods
     * from the generated Proxy and creates the required impl objects.
     *
     * \remark We need to implement this as a function, it cannot be a constructor!
     * This function modifies objects of the base class, they have to be initialized first.
     */
    template<typename... TArgs>
    void createProxy(const ServiceHandle& handle, const config::Service& serviceCfg, TArgs&&... args)
    {
        auto& instanceIdentifier = handle.GetInstanceId();
        switch (instanceIdentifier.getDeploymentType())
        {
        case NetworkBindingEnum::IPC:
        {
            auto requiredInstance = serviceCfg.getIpcRequiredServiceInstance();
            ProxyFactory<NetworkBindingEnum::IPC> factory{*requiredInstance,
                                                          serviceCfg.getIpcDeploymentContext(instanceIdentifier)};
            factory.createObjects(std::forward<TArgs>(args)...);
            break;
        }
        case NetworkBindingEnum::SOME_IP:
        {
            auto requiredInstance = serviceCfg.getSomeIpRequiredServiceInstance(instanceIdentifier);
            if (!requiredInstance)
            {
                Logger::GetInstance().LogError() << "No valid configuration found for SOME/IP required instance id"
                                                 << static_cast<config::InstanceId>(instanceIdentifier);
                ara::com::ComErrorDomain{}.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
            }
            ProxyFactory<NetworkBindingEnum::SOME_IP> factory{*requiredInstance,
                                                              serviceCfg.getSomeIpDeploymentContext(*requiredInstance)};
            factory.createObjects(std::forward<TArgs>(args)...);
            break;
        }
        case NetworkBindingEnum::UNKNOWN:
        default:
        {
            Logger::GetInstance().LogError()
                << "No deployment type given for instance id" << static_cast<config::InstanceId>(instanceIdentifier);
            ara::com::ComErrorDomain{}.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
        }
        }
    }

    /**
     * @brief Call StopFindService.
     *
     * @param handle The FindServiceHandle retrieved via StartFindService.
     */
    static void StopFindService(FindServiceHandle handle)
    {
        sd::Runtime::GetInstance().stopFindService(handle);
    }

private:
    /** @brief Template unrolling for component initialization. */
    template<typename TComponent, typename... TComponents>
    void initComponents(TComponent& component, TComponents&... components)
    {
        component.pImpl->init();
        initComponents(components...);
    }

    /** @brief End of template unrolling for component initialization. */
    void initComponents()
    {
    }

    /** @brief Template unrolling for component deinitialization. */
    template<typename TComponent, typename... TComponents>
    void deinitComponents(TComponent& component, TComponents&... components)
    {
        component.pImpl->deinit();
        deinitComponents(components...);
    }

    /** @brief End of template unrolling for component deinitialization. */
    void deinitComponents()
    {
    }
};

} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_PROXY_HPP
