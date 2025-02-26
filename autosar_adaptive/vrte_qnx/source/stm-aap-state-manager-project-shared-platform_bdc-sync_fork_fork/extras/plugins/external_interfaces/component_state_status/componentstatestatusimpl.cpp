//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/component_state_status/componentstatestatusimpl.cpp
/// @brief     ComponentStateStatus interface implementation file
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "componentstatestatusimpl.hpp"

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <chrono>
#include <cstdlib>
#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

static uint64_t Status2Event(ara::sm::ComponentStateClientReturnType f_status)
{
    uint64_t ret{EV_INVALID};

    switch (f_status)
    {
    case ara::sm::ComponentStateClientReturnType::kSuccess:
        ret = EV_EH_REQUEST_COMPONENT_STATE_SUCCESS;
        break;
    case ara::sm::ComponentStateClientReturnType::kGeneralError:
        ret = EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR;
        break;
    case ara::sm::ComponentStateClientReturnType::kPending:
        ret = EV_EH_REQUEST_COMPONENT_STATE_PENDING;
        break;
    case ara::sm::ComponentStateClientReturnType::kInvalid:
        ret = EV_EH_REQUEST_COMPONENT_STATE_INVALID;
        break;
    case ara::sm::ComponentStateClientReturnType::kAborted:
        ret = EV_EH_REQUEST_COMPONENT_STATE_ABORTED;
        break;
    case ara::sm::ComponentStateClientReturnType::kRejected:
        ret = EV_EH_REQUEST_COMPONENT_STATE_REJECTED;
        break;
    case ara::sm::ComponentStateClientReturnType::kUnchanged:
        ret = EV_EH_REQUEST_COMPONENT_STATE_UNCHANGED;
        break;
    default:
        LOG_ERROR() << "Unknown return type: " << static_cast<int>(f_status);
        break;
    }

    return ret;
}

/// Constructor of CComponentStatusProxyImpl object
CComponentStatusProxyImpl::CComponentStatusProxyImpl(CIEventHandler& f_eh)
    : m_eh(f_eh)
    , m_maxConnectionId(0)
    , m_killswitch(false)
{
    static_cast<void>(LOG_DEBUG());
    startServiceDiscovery();
}

/// Destroy the CComponentStatusProxyImpl object
CComponentStatusProxyImpl::~CComponentStatusProxyImpl()
{
    static_cast<void>(LOG_DEBUG());
    m_mapConnections.clear();
    m_killswitch = true;  // abort any pending subscription
    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::StopFindService(m_serviceHandle);
}

/// Handler to manage the field updates
void CComponentStatusProxyImpl::statusUpdateNotifier(uint32_t f_connectionId)
{
    String                                  newState, componentName;
    ara::sm::ComponentStateClientReturnType newStatus;

    m_mapConnectionsMutex.lock();

    for (auto& it : m_mapConnections)
    {
        if (it.second.connectionId == f_connectionId)
        {
            // check if this proxy has an update

            auto result = it.second.proxy->ComponentStateStatus.GetNewSamples(
                [this, &newState, &componentName,
                 &newStatus](ara::com::SamplePtr<ara::sm::ComponentStateStatusType const> samplePtr) {
                    // The first time, get only the last value in the buffer, it contains the defaul value defined by
                    // the business logic at skeleton side. This follows the principle "last one wins" in case of
                    // multiple data contained in the update list. This can be reworked by definying a buffer size of 0
                    // when subscribing at the service
                    m_statusFieldData_struct = *samplePtr;
                    newState                 = m_statusFieldData_struct.State.c_str();
                    componentName            = m_statusFieldData_struct.Component.c_str();

                    // get the status
                    newStatus = m_statusFieldData_struct.Status;
                    LOG_DEBUG() << "Got ComponentStateStatus update of component " << quote(componentName)
                                << " with state " << quote(newState) << " with status "
                                << static_cast<uint8_t>(newStatus) << " sending information to component manager";
                });
            if (result.HasValue() && result.Value() != 0)
            {
                /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
                "False positive: vector initialization list, see PWI #39591", false);*/
                m_eh.acceptEvent(Status2Event(m_statusFieldData_struct.Status),
                                 JoinStrings({componentName, newState, String(std::to_string(f_connectionId))},
                                             cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
            }
            break;
        }
    }
    m_mapConnectionsMutex.unlock();
}

/// Subscribe continuously at the interface service and set handler for field update
void CComponentStatusProxyImpl::startServiceDiscovery()
{
    static_cast<void>(LOG_DEBUG());

    constexpr std::size_t maxSampleCount{5U};

    auto startFindServiceResult = ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType> handles,
            ara::com::FindServiceHandle handler) {
            m_mapConnectionsMutex.lock();

            for (auto& handle : handles)
            {
                auto instanceId = handle.GetInstanceId();

                auto it = m_mapConnections.find(instanceId);
                if (m_mapConnections.end() == it)
                {
                    // new instance id found
                    LOG_DEBUG() << "Found new instance id: " << quote(instanceId.ToString().data());

                    // create a new proxy and subscribe at the field
                    auto newcomponent = std::make_shared<ara::sm::proxy::TriggerOut_ComponentStateStatusProxy>(handle);

                    // Add instance to the connection map
                    if (newcomponent)
                    {
                        // Insert new connection in map. subscribed = false, discovered = true, connection id = 0
                        auto res = newcomponent->ComponentStateStatus.Subscribe(maxSampleCount);
                        if (!res)
                        {
                            ara::core::ErrorCode error = res.Error();
                            LOG_ERROR() << "Subscribe failed: " << error.Message() << " [" << error.SupportData()
                                        << "]";
                        }
                        static_cast<void>(m_mapConnections.insert(
                            {instanceId, CConnection{std::move(newcomponent), false, true, 0}}));
                    }
                    else
                    {
                        LOG_FATAL() << "Out of memory!";
                        std::exit(EXIT_FAILURE);
                    }
                }
                else
                {
                    // remember each discovered instance ID
                    it->second.discovered = true;
                }
            }

            // find the ones which are not discovered anymore
            for (auto it = m_mapConnections.begin(); it != m_mapConnections.end();)
            {
                if (!(it->second.discovered))
                {
                    // tell the component manager, that component is disconnected
                    if (it->second.subscribed)
                    {
                        it->second.proxy->ComponentStateStatus
                            .UnsetSubscriptionStateChangeHandler();  // Remove the Receive handler
                        it->second.proxy = nullptr;                  // delete the proxy
                        LOG_DEBUG() << "Disconnect component with connection id: " << it->second.connectionId;
                        m_eh.acceptEvent(EV_EH_COMPONENT_DISCONNECTED, String(std::to_string(it->second.connectionId)));
                    }

                    // was discovered before, but not anymore, remove from map
                    it = m_mapConnections.erase(it);
                }
                else
                {
                    // move on to the next element, already set discovered=false for next discovery round
                    it->second.discovered = false;
                    it++;
                }
            }

            for (auto& it : m_mapConnections)
            {
                // find newly subscribed connections
                if (!(it.second.subscribed))
                {
                    bool subscriptionStatus{false};

                    while (!(subscriptionStatus || m_killswitch))
                    {
                        auto subscriptionState = it.second.proxy->ComponentStateStatus.GetSubscriptionState();
                        if (ara::com::SubscriptionState::kSubscribed == subscriptionState)
                        {
                            LOG_DEBUG() << "Subscribed at ComponentStatus service instance: "
                                        << quote(it.first.ToString().data());
                            subscriptionStatus = true;

                            if (UINT32_MAX == m_maxConnectionId)
                            {
                                LOG_ERROR() << "Too many connections!";
                            }
                            else
                            {
                                it.second.connectionId = ++m_maxConnectionId;
                                it.second.subscribed   = true;

                                // Before registering the update handler, get the current state and status of the
                                // component
                                auto cmpDummyFuture = it.second.proxy->ComponentStateStatus.Get();
                                ara::sm::ComponentStateStatusType currentStatusValue = cmpDummyFuture.get();
                                String                            currentState       = currentStatusValue.State.c_str();
                                String                            currentCmpName = currentStatusValue.Component.c_str();

                                // get the status
                                ara::sm::ComponentStateClientReturnType newStatus = currentStatusValue.Status;
                                LOG_DEBUG()
                                    << "Got ComponentStateStatus of component " << quote(currentCmpName)
                                    << " with state " << quote(currentState) << " with status "
                                    << static_cast<uint8_t>(newStatus) << " sending information to component manager";
                                // Register Rx Handler only if the subscription was successful and after the current
                                // state/status was obtained
                                auto ret =
                                    it.second.proxy->ComponentStateStatus.SetReceiveHandler(std::function<void(void)>(
                                        std::bind(&CComponentStatusProxyImpl::statusUpdateNotifier, this,
                                                  it.second.connectionId)));
                                if (!ret)
                                {
                                    LOG_ERROR() << "Register Rx Handler is failed";
                                }
                                //*********************************************************************************************
                                // Send Component manager the information about the new component and its state
                                //************************************l*********************************************************
                                /* RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion,
                                "False positive: vector initialization list, see PWI #39591", false);*/
                                m_eh.acceptEvent(Status2Event(newStatus),
                                                 JoinStrings({currentCmpName, currentState,
                                                              String(std::to_string(it.second.connectionId))},
                                                             cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
                            }
                        }
                        else if (ara::com::SubscriptionState::kSubscriptionPending == subscriptionState)
                        {
                            LOG_DEBUG() << "ComponentStateStatus subscription pending";
                            std::this_thread::sleep_for(std::chrono::seconds(1));
                        }
                    }
                }
            }

            m_mapConnectionsMutex.unlock();
            static_cast<void>(handler);
        });
    if (startFindServiceResult.HasValue())
    {
        m_serviceHandle = startFindServiceResult.Value();
    }
    else
    {
        LOG_ERROR() << "ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::StartFindService failed";
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
