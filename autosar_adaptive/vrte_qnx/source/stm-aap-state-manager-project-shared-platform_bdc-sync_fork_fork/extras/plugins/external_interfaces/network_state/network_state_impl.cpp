//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/network_state/network_state_impl.cpp
/// @brief     NetworkState interface implementation file
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "network_state_impl.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

NetworkStateProxyImpl::NetworkStateProxyImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : CIExternalInterface()
    , m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_configStorage(m_ecucfg.getNmConfig())
    , m_retryFindNMServiceThread("RetryFindNMServiceThread_Ref", "RetryFindNMServiceThread")
{
    static_cast<void>(LOG_DEBUG());

    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, "PLUGIN_NETWORK_STATE", false))
    {
        LOG_DEBUG() << "NetworkStateProxyImpl registered at EH";
    }
    else
    {
        LOG_ERROR() << "NetworkStateProxyImpl failed to register at EH";
    }
    startServiceDiscovery();
}

NetworkStateProxyImpl::~NetworkStateProxyImpl()
{
    static_cast<void>(LOG_DEBUG());

    ara::nm::proxy::NetworkStateProxy::StopFindService(m_serviceHandle);
    // deregister at EH, since we're already dead, can't do much if deregistration fail
    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, "PLUGIN_NETWORK_STATE", false));

    // join retry find NM service thread
    m_retryFindNMServiceThread.join();

    auto proxies{getProxies()};
    proxies.clear();

    auto eventloops{getEventLoops()};
    for (auto& it : eventloops)
    {
        // to avoid virtual method call exception, stop event processing here rather than in base class
        it.second->stop();
    }
    eventloops.clear();
}

/// accept events from stm context
void NetworkStateProxyImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    if (EV_NM_SET_NMH_STATE == f_event)
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
        if (dataParts.size() != 2U)
        {
            LOG_ERROR() << "Invalid data: " << quote(f_data);
            return;
        }
        String                       instanceId{dataParts[0U]};
        ara::com::InstanceIdentifier pipcInstanceId{instanceId};

        auto event{findEventLoop(pipcInstanceId)};
        if (nullptr == event)
        {
            LOG_WARN() << "Service interface from NM for instance ID: " << instanceId << " is not yet available";
            std::lock_guard<std::mutex> lock{m_retryMutex};
            m_retryEvents[instanceId] = {f_event, f_data, 0U};
            if (!m_retryFindNMServiceThread.isRunning())
            {
                bool ret{false};
                ret = m_retryFindNMServiceThread.start([this]() { handleRetryFindNMService(); });
                if (!ret)
                {
                    LOG_ERROR() << "Retry find NM service thread start error";
                }
            }
        }
        else
        {
            event->push(f_event, f_data);
        }
    }
}

void NetworkStateProxyImpl::handleRetryFindNMService()
{
    bool hasAnyEvent{false};
    {
        std::lock_guard<std::mutex> lock{m_retryMutex};
        hasAnyEvent = !m_retryEvents.empty();
    }
    while (hasAnyEvent)
    {
        std::this_thread::sleep_for(RETRY_TIMEOUT);
        {
            std::lock_guard<std::mutex>         lock{m_retryMutex};
            Map<String, RetryEvent_t>::iterator it{m_retryEvents.begin()};
            Map<String, RetryEvent_t>::iterator it_next{it};
            while (it != m_retryEvents.end())
            {
                it_next++;
                ara::com::InstanceIdentifier pipcInstanceId{it->first};
                auto                         eventLoop{findEventLoop(pipcInstanceId)};
                LOG_WARN() << "Retry finding NM Service for instance ID: " << it->first << " ("
                           << it->second.lifetime + 1U << ")";
                if (nullptr != eventLoop)
                {
                    eventLoop->push(it->second.event, it->second.data);
                    m_retryEvents.erase(it->first);
                }
                else
                {
                    it->second.lifetime++;
                    if (it->second.lifetime == MAX_RETRY)
                    {
                        LOG_WARN() << "NM Service for instance ID: " << it->first << " reached maximum times retry";
                        m_retryEvents.erase(it->first);
                    }
                }
                it = it_next;
            }
            hasAnyEvent = !m_retryEvents.empty();
        }
    }
}

NetworkStateType NetworkStateProxyImpl::extractNetworkStateType(const String& f_networkStatus)
{
    NetworkStateType result{NetworkStateType::kNoCom};
    // extract substring after semicolon
    if (f_networkStatus == ecucfg::KFULLCOM)
    {
        result = NetworkStateType::kFullCom;
    }
    return result;
}

void NetworkStateProxyImpl::handleEvent(uint64_t f_event, const String& f_data)
{
    if (EV_NM_SET_NMH_STATE != f_event)
    {
        return;
    }

    LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
    // extract network state from f_data and convert it to NetworkStateType
    // extract instanceID from f_data and search it in m_proxies
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (dataParts.size() != 2U)
    {
        LOG_ERROR() << "Invalid data: " << quote(f_data);
        return;
    }

    String                       instanceId{dataParts[0U]};
    String                       networkStatus{dataParts[1U]};
    ara::com::InstanceIdentifier pipcInstanceId{instanceId};

    auto proxies{getProxies()};
    for (auto& proxy : proxies)
    {
        if (pipcInstanceId != proxy.first)
        {
            continue;
        }
        NetworkStateType networkStateToSet{};
        networkStateToSet = extractNetworkStateType(networkStatus);
        setNetworkState(networkStateToSet, proxy.second); // HEAP_DOCUMENTATION https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/state_machine_network_state.html
        std::chrono::milliseconds timeCounter{0};
        bool                      networkStateGetTimeoutReached{false};

        while (networkStateGetTimeoutReached == false)
        {
            if (networkStateToSet == getNetworkState(proxy.second)) // HEAP_DOCUMENTATION https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/state_machine_network_state.html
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
            LOG_ERROR() << "Failed to get requested network state";
            m_eh.acceptEvent(EV_NM_SET_NMH_STATE_FAILED, f_data);
        }
        // Proxy was found , no need to traverse the other elements
        break;
    }
}

/// Subscribe continuously at the interface service and set handler for field update
void NetworkStateProxyImpl::startServiceDiscovery()
{
    static_cast<void>(LOG_DEBUG());

    auto serviceHandlesResult{ara::nm::proxy::NetworkStateProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<ara::nm::proxy::NetworkStateProxy::HandleType> handles,
               ara::com::FindServiceHandle                                                     handle) {
            std::ignore = handle;
            NetworkStateProxyImpl::serviceAvailabilityCallback(std::move(handles)); // HEAP_DOCUMENTATION https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/state_machine_network_state.html
        },
        ara::com::InstanceIdentifier("any"))};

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
    for (auto& handle : f_handles)
    {
        /// Check if proxy is already present in vector
        auto                         proxy{std::make_shared<ara::nm::proxy::NetworkStateProxy>(handle)};
        ara::com::InstanceIdentifier instanceID{handle.GetInstanceId()};

        auto it{findProxy(instanceID)};
        if (nullptr == it)
        {
            addProxy(instanceID, proxy);
            addEventLoop(instanceID);

            LOG_DEBUG() << "Created and saved proxy from handle with instance: " << instanceID.ToString();
            subscribeNetworkStateFields(proxy, instanceID);
            /// Save a local map with pipc hashed instance IDs alongside their plainText value
            /// At the moment there is no possibility to obtain the plainText ID from the pipc hashed ID
            if (!m_configStorage)
            {
                continue;
            }

            auto nmHandlesToInstanceIds{m_configStorage->getNetworkHandleToInstanceIdMappings()};
            for (auto& item : nmHandlesToInstanceIds)
            {
                ara::com::InstanceIdentifier pipcInstanceId{std::to_string(item.second)};
                if (pipcInstanceId == instanceID)
                {
                    static_cast<void>(m_pipcMappings.insert({instanceID, String(std::to_string(item.second))}));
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

// A8-4-11 : A smart pointer shall only be used as a parameter type if
//           it expresses lifetime semantics.
// Note: When an object whose lifetime is managed by a non-local smart pointer is
// passed by reference or raw pointer, care needs to be taken that the lifetime of the
// object doesn’t end during the duration of the called function.
//
// Intentional : f_proxy is managed by a non-local smart pointer
//               m_proxies and passed into this function by referrence
//               and the lifetime of f_proxy isn't end during the
//               duration of this function. So we rate this finding
//               as "Intentional".
//
// coverity[autosar_cpp14_a8_4_11_violation]
void NetworkStateProxyImpl::subscribeNetworkStateFields(std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy,
                                                        ara::com::InstanceIdentifier& f_instanceId)
{
    static_cast<void>(LOG_DEBUG());

    if (f_proxy)
    {
        auto result{f_proxy->NetworkCurrentState.SetReceiveHandler([f_proxy, f_instanceId, this]() mutable {
            this->NetworkCurrentStateNotifierHandler(f_proxy, f_instanceId);
        })};
        if (!result)
        {
            ara::core::ErrorCode error{result.Error()};
            LOG_ERROR() << "RegisterGetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        if (ara::com::SubscriptionState::kNotSubscribed == f_proxy->NetworkRequestedState.GetSubscriptionState())
        {
            auto res{f_proxy->NetworkRequestedState.Subscribe(1U)};
            if (!res)
            {
                LOG_ERROR() << "NetworkRequestedState.Subscribe(1) failed: " << res.Error();
            }
        }

        if (ara::com::SubscriptionState::kNotSubscribed == f_proxy->NetworkCurrentState.GetSubscriptionState())
        {
            auto res{f_proxy->NetworkCurrentState.Subscribe(1U)};
            if (!res)
            {
                LOG_ERROR() << "NetworkCurrentState.Subscribe(1) failed: " << res.Error();
            }
        }

        // wait for subscriptions to happen or fail.
        while (
            (ara::com::SubscriptionState::kSubscriptionPending ==
             f_proxy->NetworkRequestedState.GetSubscriptionState()) ||
            (ara::com::SubscriptionState::kSubscriptionPending == f_proxy->NetworkCurrentState.GetSubscriptionState()))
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

// A8-4-11 : A smart pointer shall only be used as a parameter type if
//           it expresses lifetime semantics.
// Note: When an object whose lifetime is managed by a non-local smart pointer is
// passed by reference or raw pointer, care needs to be taken that the lifetime of the
// object doesn’t end during the duration of the called function.
//
// Intentional : f_proxy is managed by a non-local smart pointer
//               m_proxies and passed into this function by referrence
//               and the lifetime of f_proxy isn't end during the
//               duration of this function. So we rate this finding
//               as "Intentional".
//
// coverity[autosar_cpp14_a8_4_11_violation]
void NetworkStateProxyImpl::NetworkCurrentStateNotifierHandler(
    std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy, ara::com::InstanceIdentifier& f_instanceId)
{
    LOG_DEBUG() << "NetworkCurrentState notification for instanceID: " << f_instanceId.ToString() << " arrived...";

    // Initialize before reading new sample.
    m_statusFieldData_struct = NetworkStateType::kNoCom;

    auto samples{f_proxy->NetworkCurrentState.GetNewSamples(
        [this](ara::com::SamplePtr<NetworkStateType const> sample) { m_statusFieldData_struct = *sample; })};

    if (!samples.HasValue())
    {
        LOG_WARN() << "No value could be retrieved from NetworkCurrentState notification.";
        return;
    }

    auto it{m_pipcMappings.find(f_instanceId)};
    if (it != m_pipcMappings.end())
    {
        if (m_statusFieldData_struct == NetworkStateType::kFullCom)
        {
            LOG_DEBUG() << "NetworkCurrentState notification is kFullCom";
            m_eh.acceptEvent(EV_NM_NOTIFY_NMH_STATE,
                             JoinStrings({it->second, ecucfg::KFULLCOM}, FUNCTION_GROUP_STATE_ADD_DELIMITER));
        }
        else
        {
            LOG_DEBUG() << "NetworkCurrentState notification is kNoCom";
            m_eh.acceptEvent(EV_NM_NOTIFY_NMH_STATE,
                             JoinStrings({it->second, ecucfg::KNOCOM}, FUNCTION_GROUP_STATE_ADD_DELIMITER));
        }
    }
}

// A8-4-11 : A smart pointer shall only be used as a parameter type if
//           it expresses lifetime semantics.
// Note: When an object whose lifetime is managed by a non-local smart pointer is
// passed by reference or raw pointer, care needs to be taken that the lifetime of the
// object doesn’t end during the duration of the called function.
//
// Intentional : f_proxy is managed by a non-local smart pointer
//               m_proxies and passed into this function by referrence
//               and the lifetime of f_proxy isn't end during the
//               duration of this function. So we rate this finding
//               as "Intentional".
//
// coverity[autosar_cpp14_a8_4_11_violation]
void NetworkStateProxyImpl::setNetworkState(NetworkStateType                                    f_state,
                                            std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy) const
{
    static_cast<void>(LOG_DEBUG());
    if (f_proxy)
    {
        auto future{f_proxy->NetworkRequestedState.Set(f_state)};
        if (!future.valid())
        {
            LOG_ERROR() << "Invalid future response";
            return;
        }

        LOG_DEBUG() << "Waiting for setter future result...";
        auto futureStatus{future.wait_for(m_baseTimeout)};
        if (futureStatus == ara::core::future_status::kReady)
        {
            auto futureResult{future.GetResult()};
            if (futureResult.HasValue())
            {
                if (futureResult.Value() == NetworkStateType::kFullCom)
                {
                    LOG_DEBUG() << "Response from future setter is kFullCom";
                }
                else
                {
                    LOG_DEBUG() << "Response from future setter is kNoCom";
                }
            }
            else
            {
                auto error{futureResult.Error()};
                LOG_WARN() << "Getting network state failed: " << error.Message() << " [" << error.SupportData() << "]";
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

// A8-4-11 : A smart pointer shall only be used as a parameter type if
//           it expresses lifetime semantics.
// Note: When an object whose lifetime is managed by a non-local smart pointer is
// passed by reference or raw pointer, care needs to be taken that the lifetime of the
// object doesn’t end during the duration of the called function.
//
// Intentional : f_proxy is managed by a non-local smart pointer
//               m_proxies and passed into this function by referrence
//               and the lifetime of f_proxy isn't end during the
//               duration of this function. So we rate this finding
//               as "Intentional".
//
NetworkStateType  // coverity[autosar_cpp14_a8_4_11_violation]
NetworkStateProxyImpl::getNetworkState(std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy) const
{
    NetworkStateType result{NetworkStateType::kNoCom};
    static_cast<void>(LOG_DEBUG());
    if (nullptr != f_proxy)
    {
        auto future{f_proxy->NetworkCurrentState.Get()};
        if (!future.valid())
        {
            LOG_ERROR() << "Invalid future response";
            return result;
        }

        LOG_DEBUG() << "Waiting for getter future result...";
        auto futureStatus{future.wait_for(m_baseTimeout)};
        if (futureStatus == ara::core::future_status::kReady)
        {
            auto futureResult{future.GetResult()};
            if (futureResult.HasValue())
            {
                result = futureResult.Value();
                if (result == NetworkStateType::kFullCom)
                {
                    LOG_DEBUG() << "Response from future getter is kFullCom";
                }
                else
                {
                    LOG_DEBUG() << "Response from future getter is kNoCom";
                }
            }
            else
            {
                auto error{futureResult.Error()};
                LOG_WARN() << "Getting network state failed: " << error.Message() << " [" << error.SupportData() << "]";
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

void NetworkStateProxyImpl::addProxy(ara::com::InstanceIdentifier&                       f_instanceId,
                                     std::shared_ptr<ara::nm::proxy::NetworkStateProxy>& f_proxy)
{
    std::lock_guard<std::mutex> lock{m_proxy_mutex};
    static_cast<void>(m_proxies.insert({f_instanceId, f_proxy}));
}

Map<ara::com::InstanceIdentifier, std::shared_ptr<ara::nm::proxy::NetworkStateProxy>>
NetworkStateProxyImpl::getProxies()
{
    std::lock_guard<std::mutex> lock{m_proxy_mutex};
    return m_proxies;
}

std::shared_ptr<ara::nm::proxy::NetworkStateProxy>
NetworkStateProxyImpl::findProxy(ara::com::InstanceIdentifier& f_instanceId)
{
    std::lock_guard<std::mutex> lock{m_proxy_mutex};
    for (auto& it : m_proxies)
    {
        if (it.first != f_instanceId)
        {
            continue;
        }

        return it.second;
    }

    return nullptr;
}

void NetworkStateProxyImpl::addEventLoop(ara::com::InstanceIdentifier& f_instanceId)
{
    std::lock_guard<std::mutex> lock{m_event_mutex};

    String threadName{"IF_NetworkStateProxyImpl_" + String(f_instanceId.ToString().data())};
    auto   eventLoop{std::make_shared<CEventLoop>(
        [this, &threadName](uint64_t f_event, const String& f_data) { handleEvent(f_event, f_data); }, // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/state_machine_network_state.html
        CLogger::Context::EH, threadName,
        m_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))};
    eventLoop->start();

    static_cast<void>(m_events.insert({f_instanceId, eventLoop}));
}

Map<ara::com::InstanceIdentifier, std::shared_ptr<CEventLoop>> NetworkStateProxyImpl::getEventLoops()
{
    std::lock_guard<std::mutex> lock{m_event_mutex};
    return m_events;
}

std::shared_ptr<CEventLoop> NetworkStateProxyImpl::findEventLoop(ara::com::InstanceIdentifier& f_instanceId)
{
    std::lock_guard<std::mutex> lock{m_event_mutex};
    for (auto& it : m_events)
    {
        if (it.first != f_instanceId)
        {
            continue;
        }
        return it.second;
    }

    return nullptr;
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
