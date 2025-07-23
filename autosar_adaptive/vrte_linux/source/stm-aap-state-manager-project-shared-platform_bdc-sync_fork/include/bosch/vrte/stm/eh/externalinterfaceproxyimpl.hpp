//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/eh/externalinterfaceproxyimpl.hpp
/// @brief     Implementation of common functionalties of ara::com interface
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================
//
// Provides implementation to subscribe the ara::com service interface and
// instantiate the proxy pointer
// Defines functions to be implemented by the derived classes for subscribing
// events/fields and registering callback handlers

#ifndef BOSCH_VRTE_STM_EH_EXTERNALINTERFACEPROXYIMPL_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_EXTERNALINTERFACEPROXYIMPL_HPP_INCLUDED

#include "ara/com/types.h"
#include "ara/core/string_view.h"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/logging.hpp"

#include <atomic>
#include <chrono>
#include <memory>
#include <string>

// Forward declaration of ara::com::InstanceIdentifier
namespace ara
{
namespace com
{
class InstanceIdentifier;
}  // namespace com
}  // namespace ara

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// Sleep interval before attempting to retry Field/Event subscription
constexpr std::chrono::milliseconds EXTERNALINTERFACE_SUBSCRIPTION_RETRY_INTERVAL{1000U};

/// @brief : This class implements functionality common to ara::com abstraction classes which implement the Proxy side
///          of the ara::com communication interface. This implements the Service Discovery (SD) mechanism. Service
///          Discovery is done asynchronously. After a successful SD, ara::com proxy object is initialized and the
///          clients can proceed to subscribe for events/fields.
template <typename _TProxy> class CIExternalInterfaceProxy : public CIExternalInterface
{
public:
    /// @brief    Default destructor
    ~CIExternalInterfaceProxy() override
    {
        static_cast<void>(LOG_DEBUG());
        m_proxy      = nullptr;
        m_killswitch = true;
        _TProxy::StopFindService(m_findServiceHandle);
    }
    /// @brief    Constructor
    explicit CIExternalInterfaceProxy(const ara::core::StringView& f_InstanceId,
                                      const std::string&           f_ServiceInterfaceName)
        : m_killswitch{false}
        , m_subscriptionStatus{false}
        , m_instanceId(f_InstanceId)
        , m_serviceInterfaceName(f_ServiceInterfaceName)
    {
    }

    /// @brief   Function to subscribe for event/field update and register callbacks
    /// @details The derived classes are supposed to register callbacks for concrete fields/events
    ///          in this function. Client can attempt indefinitely to subscribe to an event/field.
    ///          The return value determines if the subscription will be attempted again in next
    ///          round of SD or not.
    /// @return  subscripton status. false--> Subscription not successful. Subscription will be
    ///          reattempted in next round of SD. true--> subscription successful. No re-attempt
    ///          until the found service is restarted.
    virtual bool registerCallbacks() = 0;

    /// @brief   Function to unsubscribe for event/field update and register callbacks
    virtual void deregisterCallbacks() = 0;

    /// @brief   Function to start the service discovery and subscription process
    void startSubscriptionAndRegisterCallbacks()
    {
        LOG_DEBUG() << " Starting Service Discovery for " << m_serviceInterfaceName;
        auto startFindServiceResult = _TProxy::StartFindService(
            [&](ara::com::ServiceHandleContainer<typename _TProxy::HandleType> handles,
                ara::com::FindServiceHandle                                    handler) {
                bool serviceFound{
                    false};  // flag to indicate if the required instance is found in current round of service discovery
                if (!handles.empty())
                {
                    for (auto handle : handles)
                    {
                        // Since it is not possible to find 'only' the required instance, we check
                        // the received instance id against the required one. Instance is subscribed only
                        // if the required id is available.
                        if (static_cast<std::string>(handle.GetInstanceId()) == m_instanceId)
                        {
                            // Required instance found.
                            serviceFound = true;

                            // Register the handlers if the instance is not already registered
                            if (!m_subscriptionStatus)
                            {
                                LOG_INFO() << "Service Discovery successful for " << m_serviceInterfaceName;
                                m_proxy = std::unique_ptr<_TProxy>{new _TProxy(handles.front())};

                                m_subscriptionStatus = registerCallbacks();
                            }
                            else
                            {
                                LOG_DEBUG()
                                    << "Service instance found again in current round of SD. Do not resubscribe. "
                                    << m_serviceInterfaceName;
                            }
                        }
                        else
                        {
                            LOG_DEBUG() << "Unconfigured Instance found for interface " << m_serviceInterfaceName;
                        }
                    }
                }
                else
                {
                    LOG_DEBUG() << "StartFindService yielded empty list for " << m_serviceInterfaceName;
                }
                if (!serviceFound && m_subscriptionStatus)
                {
                    LOG_DEBUG() << "Service was not found and it was already subscribed. De-register the callbacks for "
                                << m_serviceInterfaceName;
                    m_subscriptionStatus = false;
                    deregisterCallbacks();
                }
                // StopFindService is never called. So this handle is not used
                static_cast<void>(handler);
            },
            ara::com::InstanceIdentifier(m_instanceId));

        if (startFindServiceResult.HasValue())
        {
            m_findServiceHandle = startFindServiceResult.Value();
        }
        else
        {
            LOG_ERROR() << " Service Discovery for " << m_serviceInterfaceName << " failed to start";
        }
    }

protected:
    // Unique pointer to hold the proxy object
    std::unique_ptr<_TProxy> m_proxy;
    // Thread kill variable
    std::atomic<bool> m_killswitch;

private:
    // Event/Field subscription status
    bool m_subscriptionStatus;
    // Service Instance id
    ara::core::StringView m_instanceId;
    // Service Interface name
    std::string m_serviceInterfaceName;

    // Handle returned by StartFindService
    ara::com::FindServiceHandle m_findServiceHandle;
};
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_EXTERNALINTERFACEPROXYIMPL_HPP_INCLUDED
