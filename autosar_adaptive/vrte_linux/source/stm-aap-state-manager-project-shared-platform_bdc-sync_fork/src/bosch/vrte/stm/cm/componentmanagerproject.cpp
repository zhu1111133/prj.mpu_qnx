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
/// @file      src/bosch/vrte/stm/cm/componentmanagerproject.cpp
/// @brief     State Management subcomponent ComponentManager implementation.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

CComponentManagerProject::CComponentManagerProject(eh::CIEventHandler&             f_eh,
                                                   pluginmanager::CIPluginManager& f_plugins,
                                                   const ecucfg::CIConfigManager&  f_ecucfg,
                                                   const std::string&              f_subsystemName)
    : CComponentManager(
          f_eh,
          f_plugins,
          f_subsystemName,
          f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
{
    std::lock_guard<std::mutex> guard(m_groupMutex);
    m_groups.push_back({"ara-exampleapp",
                        {"ara-exampleapp"},
                        EV_CM_ALL_COMP_OF_EXEC_REGISTERED_EXAMPLEAPP,
                        EV_CM_ALL_COMP_OF_EXEC_REACHED_1ST_STATE_EXAMPLEAPP});
    m_groups.push_back({"ara-diagapp",
                        {"ara-diagapp"},
                        EV_CM_ALL_COMP_OF_EXEC_REGISTERED_UCM_DIAG_MOCKAPP,
                        EV_CM_ALL_COMP_OF_EXEC_REACHED_1ST_STATE_UCM_DIAG_MOCKAPP});

    static_cast<void>(m_operationalState.reachedEvents.insert({EV_OSM_RUN_ENTERED, EV_CM_ALL_COMP_OSM_RUN}));
    static_cast<void>(m_operationalState.reachedEvents.insert(
        {EV_OSM_PREPARE_SHUTDOWN_ENTERED, EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN}));
    std::string cmResponseTimeoutDuration = "";
    if (f_ecucfg.getStmConfigParameter(cmResponseTimeoutDuration, ecucfg::CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                                       ecucfg::SHORTNAME_MACHINE, ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION))
    {
        CComponentManager::forwardToPlugins(EV_CM_SET_COMPONENT_RESPONSE_TIMEOUT, cmResponseTimeoutDuration);
    }
    else
    {
        LOG_DEBUG() << "Loading cmResponseTimeoutDuration value from the default value";
    }
}

CComponentManagerProject::~CComponentManagerProject()
{
    m_events.ignoreEvents();
    m_events.stop();
}

void CComponentManagerProject::onComponentRegistered(std::shared_ptr<CIComponent> f_component)
{
    if (f_component)
    {
        // Check if all components of this group have been registered.
        for (auto& group : m_groups)
        {
            if (group.onComponentRegistered(f_component->getName()))
            {
                m_eh.acceptEvent(group.getAllComponentsRegisteredEvent());
                break;
            }
        }
    }
}

void CComponentManagerProject::onComponentChangedState(std::shared_ptr<CIComponent> f_component)
{
    if (f_component)
    {
        // Check if all components of this group have been registered.
        for (auto& group : m_groups)
        {
            if (group.onComponentChangedState(f_component->getName()))
            {
                m_eh.acceptEvent(group.getAllComponentsReachedFirstStateEvent());
                break;
            }
        }
    }
}

void CComponentManagerProject::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_PDMCC_DOMAIN_ON_REASON_SW_UPDATE:
    {
        LOG_INFO() << "Ignoring subsequent component shutdown requests.";
        m_ignoreShutdownRequests = true;
        m_eh.acceptEvent(EV_CM_KEEP_SYSTEM_UP_REQUEST_SW_UPDATE);
        CComponentManager::handleEvent(f_event, f_data);
    }
    break;
    case EV_EH_PDMCC_DOMAIN_ON_REASON_GENERIC:
    {
        if (m_ignoreShutdownRequests)
        {
            LOG_INFO() << "Accepting subsequent component shutdown requests.";
            m_ignoreShutdownRequests = false;
        }
        m_eh.acceptEvent(EV_CM_KEEP_SYSTEM_UP_REQUEST_GENERIC);
        CComponentManager::handleEvent(f_event, f_data);
    }
    break;
    case EV_EH_PDMCC_DOMAIN_ON_REASON_NONE:
    {
        if (m_ignoreShutdownRequests)
        {
            LOG_INFO() << "Accepting subsequent component shutdown requests.";
            m_ignoreShutdownRequests = false;
        }
        m_eh.acceptEvent(EV_CM_KEEP_SYSTEM_UP_REQUEST_NONE);
        CComponentManager::handleEvent(f_event, f_data);
    }
    break;
    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_subsystemName);
    }
    break;
    case EV_OSM_PREPARE_SHUTDOWN_ENTERED:
    {
        if (m_ignoreShutdownRequests)
        {
            LOG_INFO() << "Keep up reason was requested, do not shutdown the FS domain";
            break;
        }
#ifndef __CTC__  // CTC build gives warning if an attribute is used
        // Falling through to default:
        [[fallthrough]];  // Added attribute to suppress -Wimplicit-fallthrough compiler warning
#endif
    }
    default:
    {
        CComponentManager::handleEvent(f_event, f_data);

        uint8_t  sender       = GetEventSender(f_event);
        uint16_t stateMachine = GetEventStateMachine(f_event);

        // Handle events from OSM state machine.
        if ((EV_ID_OSM == sender) && (EV_ID_OSM_STATEMACHINE_1 == stateMachine))
        {
            LOG_INFO() << "Trigger state change";
            m_operationalState.current = f_event;
        }

        // If we finished an operational state transition, we respond by sending
        // the mapped event back.
        if ((EV_INVALID != m_operationalState.current) && (m_operationalState.current != m_operationalState.reached) &&
            haveAllComponentsReachedNewState())
        {
            m_operationalState.reached = m_operationalState.current;

            auto it = m_operationalState.reachedEvents.find(m_operationalState.current);
            if (it != m_operationalState.reachedEvents.end())
            {
                uint64_t reachedEvent = it->second;
                LOG_INFO() << "Send reached event: " << m_eh.getEventInfo(reachedEvent);
                m_eh.acceptEvent(reachedEvent);
            }
        }
    }
    break;
    }
}

bool CComponentManagerProject::haveAllComponentsReachedNewState() const
{
    auto status(true);

    // Have we yet received an operational state?
    if (EV_INVALID == m_operationalState.current)
    {
        status = false;
    }
    else
    {
        for (const auto& component : m_components)
        {
            if (component.second && !component.second->isStateTransitionFinished())
            {
                status = false;
                break;
            }
        }
    }

    return status;
}

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
