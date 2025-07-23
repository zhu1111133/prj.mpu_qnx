//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/network_state/network_state_impl.cpp
/// @brief     NetworkState interface implementation file
/// @copyright DENSO Corporation 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "network_state_impl.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

NetworkStateProxyImpl::NetworkStateProxyImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_events(std::bind(&NetworkStateProxyImpl::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_NetworkStateProxyImpl",
               f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
    , m_configStorage(m_ecucfg.getNmConfig())
{
    static_cast<void>(LOG_DEBUG());

    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, std::string("PLUGIN_NETWORK_STATE"), false))
    {
        LOG_DEBUG() << "NetworkStateProxyImpl registered at EH";
    }
    else
    {
        LOG_ERROR() << "NetworkStateProxyImpl failed to register at EH";
    }
    startServiceDiscovery();
    m_events.start();
}

NetworkStateProxyImpl::~NetworkStateProxyImpl()
{
    static_cast<void>(LOG_DEBUG());
    ara::nm::proxy::NetworkStateProxy::StopFindService(m_serviceHandle);
    // deregister at EH, since we're already dead, can't do much if deregistration fail
    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, std::string("PLUGIN_NETWORK_STATE"), false));
    m_proxies.clear();
    // to avoid virtual method call exception, stop event processing here rather than in base class
    m_events.stop();
}

/// accept events from stm context
void NetworkStateProxyImpl::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

ara::nm::NetworkStateType NetworkStateProxyImpl::extractNetworkStateType(const std::string& f_networkStatus)
{
    ara::nm::NetworkStateType result = ara::nm::NetworkStateType::kNoCom;
    // extract substring after semicolon
    if (f_networkStatus == "kFullCom")
    {
        result = ara::nm::NetworkStateType::kFullCom;
    }
    return result;
}

void NetworkStateProxyImpl::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_NM_SET_NMH_STATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        // extract network state from f_data and convert it to NetworkStateType
        // extract instanceID from f_data and search it in m_proxies
        auto dataParts = SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER);
        if (dataParts.size() != 2)
        {
            LOG_ERROR() << "Invalid data: " << quote(f_data);
            break;
        }

        auto                         instanceId    = dataParts[0];
        auto                         networkStatus = dataParts[1];
        std::lock_guard<std::mutex>  lock(m_proxy_mutex);
        ara::com::InstanceIdentifier pipcInstanceId(instanceId);
        for (auto& proxy : m_proxies)
        {
            if (pipcInstanceId != proxy.first)
            {
                continue;
            }
            ara::nm::NetworkStateType networkStateToSet = extractNetworkStateType(networkStatus);
            setNetworkState(networkStateToSet, proxy.second);
            std::chrono::milliseconds timeCounter                   = std::chrono::milliseconds(0);
            bool                      networkStateGetTimeoutReached = false;

            while (networkStateGetTimeoutReached == false)
            {
                if (networkStateToSet == getNetworkState(proxy.second))
                {
                    m_eh.acceptEvent(EV_NM_SET_NMH_STATE_SUCCESS, f_data);
                    // Get returned expected result based on set, exit loop
                    break;
                }

                if (timeCounter >= m_nmGetRequestTimeout)
                {
                    // Timeout reached, exit loop
                    networkStateGetTimeoutReached = true;
                }
                else
                {
                    timeCounter += m_baseTimeout;
                    std::this_thread::sleep_for(m_baseTimeout);
                }
            }

            if (networkStateGetTimeoutReached)
            {
                m_eh.acceptEvent(EV_NM_SET_NMH_STATE_FAILED, f_data);
            }
            // Proxy was found , no need to traverse the other elements
            break;
        }
        break;
    }
    default:
        break;  // no op
    }
}

/// Subscribe continuously at the interface service and set handler for field update
void NetworkStateProxyImpl::startServiceDiscovery()
{
    static_cast<void>(LOG_DEBUG());

    auto serviceHandlesResult = ara::nm::proxy::NetworkStateProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<ara::nm::proxy::NetworkStateProxy::HandleType> handles,
               ara::com::FindServiceHandle                                                     handle) {
            std::ignore = handle;
            NetworkStateProxyImpl::serviceAvailabilityCallback(std::move(handles));
        });

    if (!serviceHandlesResult.HasValue())
    {
        LOG_WARN() << "Find proxy error " << serviceHandlesResult.Error();
    }
    else
    {
        m_serviceHandle = serviceHandlesResult.Value();
    }
}

void NetworkStateProxyImpl::serviceAvailabilityCallback(
    ara::com::ServiceHandleContainer<ara::nm::proxy::NetworkStateProxy::HandleType> f_handles)
{
    static_cast<void>(LOG_DEBUG());
    std::lock_guard<std::mutex> lock(m_proxy_mutex);

    for (auto& handle : f_handles)
    {
        /// Check if proxy is already present in vector
        auto                         proxy      = std::make_shared<ara::nm::proxy::NetworkStateProxy>(handle);
        ara::com::InstanceIdentifier instanceID = handle.GetInstanceId();
        auto                         it         = m_proxies.find(instanceID);
        if (it == m_proxies.end())
        {
            LOG_DEBUG() << "serviceAvailabilityCallback found new instance id: " << instanceID.ToString();
            static_cast<void>(m_proxies.insert({instanceID, proxy}));
            LOG_DEBUG() << "Created and saved proxy from handle with instance: " << instanceID.ToString();
            subscribeNetworkStateFields(proxy, instanceID);
            /// Save a local map with pipc hashed instance IDs alongside their plainText value
            /// At the moment there is no possibility to obtain the plainText ID from the pipc hashed ID
            if (!m_configStorage)
            {
                continue;
            }

            auto nmHandlesToInstanceIds = m_configStorage->getNetworkHandleToInstanceIdMappings();
            for (auto& item : nmHandlesToInstanceIds)
            {
                ara::com::InstanceIdentifier pipcInstanceId(std::to_string(item.second));
                if (pipcInstanceId == instanceID)
                {
                    static_cast<void>(m_pipcMappings.insert({instanceID, std::to_string(item.second)}));
                    break;
                }
            }
        }
    }

    LOG_DEBUG() << "Created and saved " << m_proxies.size() << " proxy instances!";
    LOG_DEBUG() << "Found and saved " << m_pipcMappings.size() << " mappings!";

    if (f_handles.empty())
    {
        LOG_WARN() << "No instances of NetworkStateProxy found, m_proxies vector is empthy!";
    }
}

void NetworkStateProxyImpl::subscribeNetworkStateFields(std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy,
                                                        ara::com::InstanceIdentifier& f_instanceId)
{
    static_cast<void>(LOG_DEBUG());

    if (f_proxy)
    {
        auto res = f_proxy->NetworkCurrentState.SetReceiveHandler(std::function<void()>(
            std::bind(&NetworkStateProxyImpl::NetworkCurrentStateNotifierHandler, this, f_proxy, f_instanceId)));
        if (!res)
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "RegisterGetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        if (ara::com::SubscriptionState::kNotSubscribed == f_proxy->NetworkRequestedState.GetSubscriptionState())
        {
            auto res = f_proxy->NetworkRequestedState.Subscribe(1);
            if (!res)
            {
                LOG_ERROR() << "NetworkRequestedState.Subscribe(1) failed: " << res.Error();
            }
        }

        if (ara::com::SubscriptionState::kNotSubscribed == f_proxy->NetworkCurrentState.GetSubscriptionState())
        {
            auto res = f_proxy->NetworkCurrentState.Subscribe(1);
            if (!res)
            {
                LOG_ERROR() << "NetworkCurrentState.Subscribe(1) failed: " << res.Error();
            }
        }

        // wait for subscriptions to happen or fail.
        while (ara::com::SubscriptionState::kSubscriptionPending ==
                   f_proxy->NetworkRequestedState.GetSubscriptionState() ||
               ara::com::SubscriptionState::kSubscriptionPending == f_proxy->NetworkCurrentState.GetSubscriptionState())
        {
            std::this_thread::sleep_for(m_baseTimeout);
        }

        if (ara::com::SubscriptionState::kSubscribed == f_proxy->NetworkRequestedState.GetSubscriptionState())
        {
            LOG_DEBUG() << "Subscribed to NetworkRequestedState field for instance id: " << f_instanceId.ToString();
        }
        else
        {
            LOG_ERROR() << "Subscribing to NetworkRequestedState field for instance id: " << f_instanceId.ToString()
                        << " failed.";
        }

        if (ara::com::SubscriptionState::kSubscribed == f_proxy->NetworkCurrentState.GetSubscriptionState())
        {
            LOG_DEBUG() << "Subscribed to NetworkCurrentState field for instance id: " << f_instanceId.ToString();
        }
        else
        {
            LOG_ERROR() << "Subscribing to NetworkCurrentState field for instance id: " << f_instanceId.ToString()
                        << " failed.";
        }
    }
    else
    {
        LOG_WARN() << "f_proxy is null. No subscription is possible.";
    }
}

void NetworkStateProxyImpl::NetworkCurrentStateNotifierHandler(
    std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy, ara::com::InstanceIdentifier& f_instanceId)
{
    LOG_DEBUG() << "NetworkCurrentState notification for instanceID: " << f_instanceId.ToString() << " arrived...";

    auto samples = f_proxy->NetworkCurrentState.GetNewSamples(
        [this](ara::com::SamplePtr<ara::nm::NetworkStateType const> sample) { m_statusFieldData_struct = *sample; });

    if (samples.HasValue())
    {
        if (m_statusFieldData_struct == ara::nm::NetworkStateType::kFullCom)
        {
            LOG_DEBUG() << "NetworkCurrentState notification is kFullCom";
            /// Send an event only if the notification received is kFullCom

            auto it = m_pipcMappings.find(f_instanceId);
            if (it != m_pipcMappings.end())
            {
                if (m_configStorage)
                {
                    std::string networkHandle = m_configStorage->getNetworkHandleByInstanceId(it->second);
                    std::string functionGroup = m_configStorage->getFunctionGroupByNetworkHandle(networkHandle);
                    m_eh.acceptEvent(EV_NM_NOTIFY_NMH_STATE, functionGroup);
                }
            }
        }
        else if (m_statusFieldData_struct == ara::nm::NetworkStateType::kNoCom)
        {
            LOG_DEBUG() << "NetworkCurrentState notification is kNoCom";
        }
    }
    else
    {
        LOG_WARN() << "No value could be retrieved from NetworkCurrentState notification.";
    }
}

void NetworkStateProxyImpl::setNetworkState(ara::nm::NetworkStateType                           f_state,
                                            std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy)
{
    static_cast<void>(LOG_DEBUG());
    if (f_proxy)
    {
        auto future = f_proxy->NetworkRequestedState.Set(f_state);
        LOG_DEBUG() << "Waiting for setter future result...";
        auto futureStatus = future.wait_for(m_baseTimeout);

        if (futureStatus == ara::core::future_status::kReady)
        {
            auto response = future.get();
            if (response == ara::nm::NetworkStateType::kFullCom)
            {
                LOG_DEBUG() << "Response from future setter is kFullCom";
            }
            else if (response == ara::nm::NetworkStateType::kNoCom)
            {
                LOG_DEBUG() << "Response from future setter is kNoCom";
            }
        }
        else
        {
            LOG_WARN() << "Setter future is not ready";
        }
    }
    else
    {
        LOG_WARN() << "f_proxy is null. Set is not possible.";
    }
}

ara::nm::NetworkStateType
NetworkStateProxyImpl::getNetworkState(std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy)
{
    ara::nm::NetworkStateType result = ara::nm::NetworkStateType::kNoCom;
    static_cast<void>(LOG_DEBUG());
    if (nullptr != f_proxy)
    {
        auto future = f_proxy->NetworkCurrentState.Get();
        LOG_DEBUG() << "Waiting for getter future result...";
        auto futureStatus = future.wait_for(m_baseTimeout);

        if (futureStatus == ara::core::future_status::kReady)
        {
            result = future.get();
            if (result == ara::nm::NetworkStateType::kFullCom)
            {
                LOG_DEBUG() << "Response from future getter is kFullCom";
            }
            else if (result == ara::nm::NetworkStateType::kNoCom)
            {
                LOG_DEBUG() << "Response from future getter is kNoCom";
            }
        }
        else
        {
            LOG_WARN() << "Getter future is not ready";
        }
    }
    else
    {
        LOG_WARN() << "f_proxy is null. Get is not possible.";
    }

    return result;
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
