//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/trigger_internal_states/triggerinternalstatesimpl.cpp
/// @brief     Implementation of TriggerInOut_Generic Service interface
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "triggerinternalstatesimpl.hpp"

#include "bosch/vrte/stm/eh/aracominstanceidentifier.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CTriggerInternalStates::CTriggerInternalStates(CIEventHandler& f_eh)
    : m_triggerInGenericSkeleton(ara::com::InstanceIdentifier(ARACOM_INSTANCEID_TRIGGERIN_GENERIC), ara::com::MethodCallProcessingMode::kEventSingleThread)
    , m_eh(f_eh)
    , m_osmEventMap{}
    , m_cmEventMap{}
{
    // Update Field
    auto res = m_triggerInGenericSkeleton.Trigger.Update(bosch::vrte::sm::GenericStateRequestType{{}, {"", ""}, {}});
    if (!res)
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
    // Register set handler
    res = m_triggerInGenericSkeleton.Trigger.RegisterSetHandler(
        [this](bosch::vrte::sm::GenericStateRequestType f_stateRequest)
            -> ara::core::Future<bosch::vrte::sm::GenericStateRequestType> { return this->handleSet(f_stateRequest); });
    if (!res)
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "RegisterSetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
    res = m_triggerInGenericSkeleton.OfferService();
    if (res)
    {
        LOG_DEBUG() << "OfferService successful";
    }
    else
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    initConfiguration();  // initialize config maps
}

ara::core::Future<bosch::vrte::sm::GenericStateRequestType>
CTriggerInternalStates::handleSet(bosch::vrte::sm::GenericStateRequestType const f_stateRequest)
{
    static_cast<void>(LOG_DEBUG());

    auto requestedSubComponent = f_stateRequest.requestType;

    switch (requestedSubComponent)
    {
    case bosch::vrte::sm::RequestedSubComponentType::kOsm:
    {
        const auto iter = m_osmEventMap.find(f_stateRequest.osmState);
        if (m_osmEventMap.end() != iter)
        {
            LOG_DEBUG() << "Received OSM state request and created event : " << m_eh.getEventInfo(iter->second);

            m_eh.acceptEvent(iter->second);
        }
    }
    break;
    case bosch::vrte::sm::RequestedSubComponentType::kCm:
    {
        // Find if component name is configured
        const auto compName = m_cmEventMap.find(f_stateRequest.cmState.componentName);
        if (m_cmEventMap.end() != compName)
        {
            // Component is configutred. Now find the event associated with  the requested component state
            const auto cmEvent = compName->second.find(f_stateRequest.cmState.requestedState);
            if (compName->second.end() != cmEvent)
            {
                LOG_DEBUG() << "Received CM state request and created event : " << m_eh.getEventInfo(cmEvent->second);

                m_eh.acceptEvent(cmEvent->second);
            }
        }
    }
    break;
    default:
    {
        LOG_ERROR() << "Invalid request received";
    }
    break;
    }

    ara::core::Promise<bosch::vrte::sm::GenericStateRequestType> requestPromise;
    requestPromise.set_value(f_stateRequest);
    return requestPromise.get_future();
}

void CTriggerInternalStates::initConfiguration()
{
    // Initialize the OSM config.
    static_cast<void>(m_osmEventMap.insert(
        {bosch::vrte::sm::RequestedOsmStateType::kRun, bosch::vrte::stm::EV_EH_OSM_REQUEST_STATE_RUN}));
    static_cast<void>(m_osmEventMap.insert(
        {bosch::vrte::sm::RequestedOsmStateType::kDiagnostic, bosch::vrte::stm::EV_EH_OSM_REQUEST_STATE_DIAGNOSTIC}));
    static_cast<void>(m_osmEventMap.insert(
        {bosch::vrte::sm::RequestedOsmStateType::kCalibrate, bosch::vrte::stm::EV_EH_OSM_REQUEST_STATE_CALIBRATE}));

    // Initialize the CM config
    static_cast<void>(m_cmEventMap.insert(
        {"ExampleComponent", std::map<ara::core::String, uint64_t>{
                                 {"Off", bosch::vrte::stm::EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF},
                                 {"On", bosch::vrte::stm::EV_EH_EXAMPLE_COMPONENT_REQUEST_ON},
                                 {"Update", bosch::vrte::stm::EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE},
                                 {"MemoryTest", bosch::vrte::stm::EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST}}}));
}
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
