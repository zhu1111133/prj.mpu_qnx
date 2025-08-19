//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
//==================================================================================================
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

    /** @brief Copy constructor not allowed. */
    Proxy(const Proxy&) = delete;

    /** @brief Move constructor not allowed. */
    Proxy(Proxy&&) = delete;

    /** @brief Virtual Destructor. */
    virtual ~Proxy() = default;

    /** @brief Copy assignment operator not allowed. */
    Proxy& operator=(const Proxy&) = delete;

    /** @brief Move assignment operator not allowed. */
    Proxy& operator=(Proxy&&) = delete;

    /**
     * @brief Call StopFindService.
     *
     * @param handle The FindServiceHandle retrieved via StartFindService.
     */
    static void StopFindService(FindServiceHandle handle)
    {
        sd::Runtime::GetInstance().stopFindService(handle);
    }

    /**
     * @brief Initialize a component.
     */
    template<typename TComponent>
    static void initComponent(TComponent& component)
    {
        component.pImpl->init();
    }

    /**
     * @brief Deinitialize a component.
     */
    template<typename TComponent>
    static void deinitComponent(TComponent& component)
    {
        component.pImpl->deinit();
    }
};

} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_PROXY_HPP
