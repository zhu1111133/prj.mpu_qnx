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
/// @file      extras/plugins/external_interfaces/osm_state_notifier/triggeroutosmstateskeletonimpl.cpp
/// @brief     Implementation of TriggerOut_OsmState interface
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/aracominstanceidentifier.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "triggeroutosmstateskeletonimpl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// Unique name of the interface plugin
static constexpr const char* g_InterfacePluginName = "PLUGIN_TRIGGER_OUT_OSM_STATE";

CTriggerOutOsmStateImpl::CTriggerOutOsmStateImpl(CIEventHandler& f_eh)
    : m_skelTriggerOutOsmState(ara::com::InstanceIdentifier(ARACOM_INSTANCEID_TRIGGEROUT_OSMSTATE),
                               ara::com::MethodCallProcessingMode::kEventSingleThread)
    , m_currOsmState(ara::sm::OsmStateType::kOsmInit)
    , m_eh(f_eh)
    , m_events(std::bind(&CTriggerOutOsmStateImpl::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_TriggerOut_OsmState")
{
    // Initialize the mapping of osm internal events to ara::sm::OsmStateType
    initOsmStateMap();

    // Offer the interface
    auto res = m_skelTriggerOutOsmState.Notifier.Update({});
    if (!res)
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    res = m_skelTriggerOutOsmState.Notifier.RegisterGetHandler([this]() { return this->handleGet(); });
    if (!res)
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "RegisterGetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    res = m_skelTriggerOutOsmState.OfferService();
    if (res)
    {
        LOG_DEBUG() << "OfferService successful";
    }
    else
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    // Start event processing thread
    m_events.start();

    // Register with Event Handler Interface
    auto retCode = m_eh.intRegisterAtEventHandler(*this, std::string(g_InterfacePluginName), true);
    if (EStdReturnType::OK == retCode)
    {
        LOG_DEBUG() << " CTriggerOutOsmStateImpl registered at EH";
    }
    else
    {
        LOG_WARN() << " CTriggerOutOsmStateImpl failed to register interface at EH";
    }
}
CTriggerOutOsmStateImpl::~CTriggerOutOsmStateImpl()
{
    m_events.stop();
    // deregister at EH
    static_cast<void>(
        m_eh.intRemoveClientAtEventHandler(*this, std::string(g_InterfacePluginName),
                                           true));  // since we're already dead, can't do much if deregistration fails
}
void CTriggerOutOsmStateImpl::handleEvent(const uint64_t f_event, const std::string& f_data)
{
    static_cast<void>(f_data);
    // Search the received event in m_mapOsmEventsToState map
    auto iter = m_mapOsmEventsToState.find(f_event);

    if (m_mapOsmEventsToState.end() != iter)
    {
        LOG_INFO() << "Notifying clients on OSM state change : " << m_eh.getEventInfo(f_event);

        m_currOsmState = iter->second;                                            // Update the current state
        auto res       = m_skelTriggerOutOsmState.Notifier.Update(iter->second);  // Send the notification
        if (!res)
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }

    if (EV_SH_ALIVE_TOKEN == f_event)
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, std::string(g_InterfacePluginName));
    }
}

void CTriggerOutOsmStateImpl::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void CTriggerOutOsmStateImpl::initOsmStateMap()
{
    static_cast<void>(m_mapOsmEventsToState.insert({EV_OSM_INIT, ara::sm::OsmStateType::kOsmInit}));
    static_cast<void>(m_mapOsmEventsToState.insert({EV_OSM_RUN_ENTERED, ara::sm::OsmStateType::kOsmRunEntered}));
    static_cast<void>(m_mapOsmEventsToState.insert({EV_OSM_RUN_REACHED, ara::sm::OsmStateType::kOsmRunReached}));
    static_cast<void>(m_mapOsmEventsToState.insert(
        {EV_OSM_PREPARE_SHUTDOWN_ENTERED, ara::sm::OsmStateType::kOsmPrepareShutdownEntered}));
    static_cast<void>(m_mapOsmEventsToState.insert(
        {EV_OSM_PREPARE_SHUTDOWN_REACHED, ara::sm::OsmStateType::kOsmPrepareShutdownReached}));
    static_cast<void>(m_mapOsmEventsToState.insert({EV_OSM_UPDATE_ENTERED, ara::sm::OsmStateType::kOsmUpdateEntered}));
    static_cast<void>(m_mapOsmEventsToState.insert({EV_OSM_UPDATE_REACHED, ara::sm::OsmStateType::kOsmUpdateReached}));
    static_cast<void>(
        m_mapOsmEventsToState.insert({EV_OSM_SHUTDOWN_ENTERED, ara::sm::OsmStateType::kOsmShutdownEntered}));
    static_cast<void>(
        m_mapOsmEventsToState.insert({EV_OSM_SHUTDOWN_REACHED, ara::sm::OsmStateType::kOsmShutdownReached}));
    static_cast<void>(m_mapOsmEventsToState.insert(
        {EV_OSM_POINT_OF_NO_RETURN_REACHED, ara::sm::OsmStateType::kOsmPointOfNoReturnReached}));
    static_cast<void>(
        m_mapOsmEventsToState.insert({EV_OSM_SHUTDOWN_REACHED_TRUE, ara::sm::OsmStateType::kOsmShutdownReachedTrue}));
    static_cast<void>(
        m_mapOsmEventsToState.insert({EV_OSM_STATE_DIAGNOSTIC_ENTERED, ara::sm::OsmStateType::kOsmDiagnosticEntered}));
    static_cast<void>(
        m_mapOsmEventsToState.insert({EV_OSM_STATE_DIAGNOSTIC_REACHED, ara::sm::OsmStateType::kOsmDiagnosticReached}));
    static_cast<void>(
        m_mapOsmEventsToState.insert({EV_OSM_STATE_CALIBRATE_ENTERED, ara::sm::OsmStateType::kOsmCalibrateEntered}));
    static_cast<void>(
        m_mapOsmEventsToState.insert({EV_OSM_STATE_CALIBRATE_REACHED, ara::sm::OsmStateType::kOsmCalibrateReached}));
}

ara::core::Future<ara::sm::OsmStateType> CTriggerOutOsmStateImpl::handleGet()
{
    ara::core::Promise<ara::sm::OsmStateType> currOsmState;
    currOsmState.set_value(m_currOsmState);  // lock not needed. Read access only
    return currOsmState.get_future();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
