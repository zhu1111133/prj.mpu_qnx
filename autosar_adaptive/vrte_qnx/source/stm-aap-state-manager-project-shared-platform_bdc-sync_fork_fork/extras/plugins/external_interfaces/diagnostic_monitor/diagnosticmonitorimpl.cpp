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
/// @file      extras/plugins/external_interfaces/diagnostic_monitor/diagnosticmonitorimpl.cpp
/// @brief     Diagnostic Monitor skeleton and error reporting implementation
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "ara/core/string_view.h"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "diagnosticmonitorimpl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CDiagnosticMonitorImpl::CDiagnosticMonitorHelper::CDiagnosticMonitorHelper(const String&           f_name,
                                                                           CDiagnosticMonitorImpl& f_diagnosticMonitor)
    : m_name(f_name)
    , m_diagnosticMonitor(f_diagnosticMonitor)
{
    LOG_DEBUG() << f_name;

    m_monitor = stm_make_unique<ara::diag::Monitor>(
        ara::core::InstanceSpecifier(f_name),
        [this](ara::diag::InitMonitorReason f_initReasonType) {
            CDiagnosticMonitorHelper::InitMonitor(f_initReasonType);
        },
        /*dummy implementation for getFaultDetectionCounter to resolve exception*/ []() -> uint8_t { return 0U; });
}

void CDiagnosticMonitorImpl::CDiagnosticMonitorHelper::InitMonitor(ara::diag::InitMonitorReason f_initReasonType)
{
    LOG_DEBUG() << "Init monitor called for Monitor Instance " << quote(m_name);
    if (f_initReasonType == ara::diag::InitMonitorReason::kDisabled)
    {
        LOG_VERBOSE() << "Init monitor called with reason kDisabled";
    }

    m_initializeMonitor = true;
    // report to CDiagnosticMonitorImpl that InitMonitor called by DM
    m_diagnosticMonitor.reportInitMonitor(m_name);
}

void CDiagnosticMonitorImpl::CDiagnosticMonitorHelper::sendErrorEvent(bool f_status)
{
    // Error event is sent only if one of the following condition is met
    // 1. Error event is kFailed (f_status == false)
    // 2. Error event is kPassed (f_status == true) and an error has been reported previously (m_errorReported == true)
    // or InitMonitor was called (m_initializeMonitor == true)
    if ((!f_status) || m_errorReported || m_initializeMonitor)
    {
        if (f_status)
        {
            LOG_DEBUG() << "CDiagnosticMonitorImpl::Sending kPassed for Instance " << quote(m_name);
            m_errorReported     = false;  // reset the error reported flag if it was set to true
            m_initializeMonitor = false;  // set the initialized flag if it was true
            m_monitor->ReportMonitorAction(ara::diag::MonitorAction::kPassed);
        }
        else
        {
            LOG_DEBUG() << "CDiagnosticMonitorImpl::Sending kFailed for Instance " << quote(m_name);
            m_errorReported = true;  // set the error reported flag
            m_monitor->ReportMonitorAction(ara::diag::MonitorAction::kFailed);
        }
    }
}

CDiagnosticMonitorImpl::CDiagnosticMonitorImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : CIExternalInterface()
    , m_eh(f_eh)
    , m_InterfacePluginName("PLUGIN_DIAGNOSTIC_MONITOR")
    , m_ecucfg(f_ecucfg)
    , m_events([this](const uint64_t f_event, const String& f_data) { handleEvent(f_event, f_data); },
               CLogger::Context::EH,
               "IF_DiagnosticMonitor",
               f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
{
    // register at EH in order to get events from it
    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, m_InterfacePluginName, true))
    {
        LOG_DEBUG() << "CDiagnosticMonitorImpl Interface registered at EH";
    }
    else
    {
        LOG_ERROR() << "CDiagnosticMonitorImpl Interface failed to register at EH";
    }
}

CDiagnosticMonitorImpl::~CDiagnosticMonitorImpl()
{
    m_events.stop();

    // deregister at EH
    static_cast<void>(
        m_eh.intRemoveClientAtEventHandler(*this, m_InterfacePluginName,
                                           true));  // since we're already dead, can't do much if deregistration fails
}

void CDiagnosticMonitorImpl::handleEvent(const uint64_t f_event, const String& f_data)
{
    // Find the received event in the configured list and forward it to the Diagnostic Monitor
    auto errorTableIter{m_failedEventsToMonitorTable.find({f_event, f_data})};
    if (m_failedEventsToMonitorTable.end() != errorTableIter)
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        // Error event is configured. Fetch the monitor instance associated with this event and send
        sendErrorEvent(errorTableIter->second, false);
    }
    else
    {
        switch (f_event)
        {
        case EV_EH_DIAGNOSTIC_MONITOR_INIT:
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            LOG_DEBUG() << "CDiagnosticMonitorImpl initializing status for monitor instance " << f_data;
            sendErrorEvent(f_data, true);  // send kPassed
        }
        break;
        case EV_EH_DIAGMONITOR_CREATE_INSTANCE:
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            createMonitorInstance(f_data);
        }
        break;
        case EV_EH_DIAGMONITOR_REGISTER_EVENT:
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            registerEventsToMonitorInstance(f_data);
        }
        break;
        case EV_EH_DIAGMONITOR_DESTROY_INSTANCE:
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            destroyMonitorInstance(f_data);
        }
        break;
        case EV_EH_DIAGMONITOR_FINISH_INIT:
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            g_diagnostic_startup_sync_semaphore.release();
        }
        break;
        default:
        {
            // Find the received event in passed error event list and forward it to Diagnostic Monitor
            auto passedEventIter{m_passedEventsToMonitorTable.find({f_event, f_data})};
            if (m_passedEventsToMonitorTable.end() != passedEventIter)
            {
                LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
                sendErrorEvent(passedEventIter->second, true);
            }
        }
        break;
        }
    }

    if (EV_SH_ALIVE_TOKEN == f_event)
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_InterfacePluginName);
    }
}

void CDiagnosticMonitorImpl::createMonitorInstance(const String& f_instanceIdentifierData)
{
    auto instanceEventData{SplitString(f_instanceIdentifierData, COMMA_DELIMITER)};
    if (instanceEventData.size() < 2U)
    {
        LOG_ERROR() << "Expected two data parts: 'monitorinstance-id' and 'instance-name'  (received: "
                    << quote(f_instanceIdentifierData) << ")";
    }
    else
    {
        const auto& monitorInstanceId{instanceEventData[0U]};
        const auto& monitorInstanceName{instanceEventData[1U]};

        m_excludeStateList.clear();

        if (instanceEventData.size() == 3U)
        {
            const auto& excludeStateList{instanceEventData[2U]};
            m_excludeStateList = SplitString(excludeStateList, SEMICOLON_DELIMITER);
        }

        LOG_DEBUG() << "Create monitor instance " << quote(monitorInstanceId);
        // Create the Diagnostic Monitor and insert it in m_monitors map
        auto monitor{stm_make_unique<CDiagnosticMonitorHelper>(monitorInstanceId, *this)};

        static_cast<void>(m_monitors.insert({monitorInstanceId, std::move(monitor)}));

        for (auto it : m_ecucfg.getFGDataInfoList())
        {
            if (it.m_fgName == monitorInstanceName)
            {
                registerStateListToMonitorInstance(monitorInstanceName, monitorInstanceId, it.m_fgStateList);
            }
        }
    }
}

void CDiagnosticMonitorImpl::registerStateListToMonitorInstance(const String&  f_monitorInstanceName,
                                                                const String&  f_monitorInstanceId,
                                                                Vector<String> f_monitorInstanceStateList)
{
    Event instanceEvent{};
    for (auto state : f_monitorInstanceStateList)
    {
        if (std::find(m_excludeStateList.begin(), m_excludeStateList.end(), state) != m_excludeStateList.end())
        {
            // Skip exclude states to register in Monitor instance
            continue;
        }
        /* RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion,
        "False positive: vector initialization list, see PWI #39591", false);*/
        instanceEvent.data = JoinStrings({f_monitorInstanceName, state}, FUNCTION_GROUP_STATE_ADD_DELIMITER);
        instanceEvent.id   = EV_FGM_SET_FG_STATE_SUCCESS;

        auto resultPassed{m_passedEventsToMonitorTable.insert({instanceEvent, f_monitorInstanceId})};
        if (!resultPassed.second)
        {
            LOG_WARN() << "Duplicate config found for error Event "
                       << m_eh.getEventInfo(instanceEvent.id, instanceEvent.data);
        }
        for (uint64_t eventInfo : {EV_FGM_SET_FG_STATE_FAIL, EV_FGM_SET_FG_STATE_INVALID})
        {
            instanceEvent.id = eventInfo;
            auto resultFailed{m_failedEventsToMonitorTable.insert({instanceEvent, f_monitorInstanceId})};
            if (!resultFailed.second)
            {
                LOG_WARN() << "Duplicate config found for error Event "
                           << m_eh.getEventInfo(instanceEvent.id, instanceEvent.data);
            }
        }
    }
}

void CDiagnosticMonitorImpl::registerEventsToMonitorInstance(const String& f_instanceEventData)
{
    auto instanceEventData{SplitString(f_instanceEventData, COMMA_DELIMITER)};
    if (instanceEventData.size() != 4U)
    {
        LOG_ERROR()
            << "Expected four data parts: 'monitorinstance-name', 'eventStatus'; 'eventId' and 'eventData' (received: "
            << quote(f_instanceEventData) << ")";
    }
    else
    {
        const auto& monitorInstance{instanceEventData[0U]};
        const auto& eventStatus{instanceEventData[1U]};
        const auto& eventData{instanceEventData[3U]};

        Event instanceEvent{};
        instanceEvent.data = eventData;

        uint64_t eventId;
        if (!ToUint64(instanceEventData[2U], eventId))
        {
            LOG_ERROR() << "Could not convert " << quote(instanceEventData[2U]) << " to uint64_t";
        }
        else
        {
            instanceEvent.id = eventId;

            if (eventStatus == "passedEvent")
            {
                auto result{m_passedEventsToMonitorTable.insert({instanceEvent, monitorInstance})};
                if (!result.second)
                {
                    LOG_WARN() << "Duplicate config found for error Event "
                               << m_eh.getEventInfo(instanceEvent.id, instanceEvent.data);
                }
            }
            else
            {
                auto result{m_failedEventsToMonitorTable.insert({instanceEvent, monitorInstance})};
                if (!result.second)
                {
                    LOG_WARN() << "Duplicate config found for error Event "
                               << m_eh.getEventInfo(instanceEvent.id, instanceEvent.data);
                }
            }
        }
    }
}

void CDiagnosticMonitorImpl::destroyMonitorInstance(const String& f_instanceIdentifier)
{
    LOG_DEBUG() << "Destroy Instance Monitor " << quote(f_instanceIdentifier);

    // Destroy the registered Monitor instances from Diag Monitor list
    auto it{m_monitors.find(f_instanceIdentifier)};
    if (it != m_monitors.end())
    {
        static_cast<void>(m_monitors.erase(f_instanceIdentifier));
    }
    else
    {
        LOG_WARN() << "No Instance Monitor named " << quote(f_instanceIdentifier);
    }

    // Destroy the instance monitor event data from Diag Monitor list
    auto passedEventDataItr{m_passedEventsToMonitorTable.begin()};
    while (passedEventDataItr != m_passedEventsToMonitorTable.end())
    {
        if (f_instanceIdentifier == passedEventDataItr->second)
        {
            passedEventDataItr = m_passedEventsToMonitorTable.erase(passedEventDataItr);
        }
        else
        {
            passedEventDataItr++;
        }
    }

    auto failEventDataItr{m_failedEventsToMonitorTable.begin()};
    while (failEventDataItr != m_failedEventsToMonitorTable.end())
    {
        if (f_instanceIdentifier == failEventDataItr->second)
        {
            failEventDataItr = m_failedEventsToMonitorTable.erase(failEventDataItr);
        }
        else
        {
            failEventDataItr++;
        }
    }
}

void CDiagnosticMonitorImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CDiagnosticMonitorImpl::reportInitMonitor(const String& f_monitorName)
{
    // We do not send the event ara::com here. This function is called in ara::com context and we don't want
    // to create a recursive call to ara::com. Instead, we post an event in the queue and return
    m_events.push(EV_EH_DIAGNOSTIC_MONITOR_INIT, f_monitorName);
}

void CDiagnosticMonitorImpl::init(const Vector<MonitorConfig>& f_monitorConfig)
{
    for (const auto& config : f_monitorConfig)
    {
        LOG_DEBUG() << "Create monitor instance " << quote(config.name);

        // Create the Diagnostic Monitor and insert it in m_monitors map
        auto monitor{stm_make_unique<CDiagnosticMonitorHelper>(config.name, *this)};

        static_cast<void>(m_monitors.insert({config.name, std::move(monitor)}));

        // Add all the failed events configured for this monitor to m_failedEventsToMonitorTable
        for (const auto& event : config.failed)
        {
            auto result{m_failedEventsToMonitorTable.insert({event, config.name})};
            if (!result.second)
            {
                LOG_WARN() << "Duplicate config found for error event " << m_eh.getEventInfo(event.id, event.data);
            }
        }

        // Add all the passed events configured for this monitor to m_passedEventsToMonitorTable
        for (const auto& event : config.passed)
        {
            auto result{m_passedEventsToMonitorTable.insert({event, config.name})};
            if (!result.second)
            {
                LOG_WARN() << "Duplicate config found for error event " << m_eh.getEventInfo(event.id, event.data);
            }
        }
    }

    // All the events are now configured. Activate event loop
    m_events.start();
}

void CDiagnosticMonitorImpl::sendErrorEvent(const String& f_monitorName, bool f_status)
{
    auto it{m_monitors.find(f_monitorName)};
    if (it != m_monitors.end())
    {
        if (it->second)
        {
            it->second->sendErrorEvent(f_status);
        }
        else
        {
            LOG_ERROR() << "Invalid nullptr diag monitor pointer";
        }
    }
    else
    {
        LOG_ERROR() << "No diag monitor named " << quote(f_monitorName);
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
