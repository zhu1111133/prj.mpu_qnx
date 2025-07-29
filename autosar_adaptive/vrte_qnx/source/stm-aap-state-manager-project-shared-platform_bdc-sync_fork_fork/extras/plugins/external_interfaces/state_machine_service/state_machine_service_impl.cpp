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
/// @file      extras/plugins/external_interfaces/state_machine_service/state_machine_service_impl.cpp
/// @brief     StateMachineService interface implementation file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "state_machine_service_impl.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/simple_stringstream.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

StateMachineServiceImpl::StateMachineServiceImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : CIExternalInterface()
    , m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_events(std::bind(&StateMachineServiceImpl::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_StateMachineServiceImpl")
    , m_skeletons{}
{
    static_cast<void>(LOG_DEBUG());

    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, "PLUGIN_STATE_MACHINE_SERVICE", false))
    {
        LOG_DEBUG() << "StateMachineServiceImpl registered at EH";
    }
    else
    {
        LOG_ERROR() << "StateMachineServiceImpl failed to register at EH";
    }

    m_events.start();
}

StateMachineServiceImpl::~StateMachineServiceImpl()
{
    static_cast<void>(LOG_DEBUG());

    // deregister at EH, since we're already dead, can't do much if deregistration fail
    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, "PLUGIN_STATE_MACHINE_SERVICE", false));
    // to avoid virtual method call exception, stop event processing here rather than in base class
    m_events.stop();
    m_skeletons.clear();
    m_responseErrorCodes.clear();
}

/// accept events from stm context
void StateMachineServiceImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

/* RULECHECKER_comment(2, 2, check_max_cyclomatic_complexity,
"case groups (fall-throughs) should be counted as 1, Analysed in PWI #39980", false);*/
void StateMachineServiceImpl::handleEvent(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_SET_SM_STATE_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        handleSetSmStateSuccess(f_data);
        break;
    }
    case EV_EH_SET_SM_STATE_INVALID_VALUE:
    case EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED:
    case EV_EH_SET_SM_STATE_RECOVERY_TRANSITION_ONGOING:
    case EV_EH_SET_SM_STATE_TRANSITION_FAILED:
    case EV_EH_SET_SM_STATE_CANCELED:
    case EV_EH_SET_SM_UPDATE_IN_PROGRESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        handleSetSmStateFailureModes(f_event, f_data);
        break;
    }
    case EV_EH_SET_SM_SERVICE_INSTANCE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        handleSetSmStateInstance(f_data);
        break;
    }

    case EV_SMM_UPDATE_SESSION_ACTIVE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        // Inform given agent or controller interface to ignore requests from now on.
        auto it{m_skeletons.find(f_data)};
        if (it == m_skeletons.end())
        {
            LOG_WARN() << "No skeleton found for " << quote(f_data);
        }
        else
        {
            it->second->blockForSota();
            m_eh.acceptEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, f_data);
        }
    }
    break;

    case EV_SMM_UPDATE_SESSION_INACTIVE:
    case EV_EH_UPDATE_TIMEOUT:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        for (auto& skeleton : m_skeletons)
        {
            skeleton.second->blockForSota(false);
        }
    }
    break;

    default:
        break;  // no op
    }
}

void StateMachineServiceImpl::handleSetSmStateSuccess(const String& f_data)
{

    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (dataParts.size() != 2U)
    {
        LOG_ERROR() << "Invalid data EV_EH_SET_SM_STATE_SUCCESS: " << quote(f_data);
        return;
    }

    auto skeletonIter{m_skeletons.find(dataParts[0U])};
    if (skeletonIter != m_skeletons.end())
    {
        static constexpr uint8_t STATUS_SUCCESS{0u};
        skeletonIter->second->setRequestStateStatus(STATUS_SUCCESS);
    }
    else
    {
        LOG_WARN() << "There is no skeleton mapped for state machine name: " << dataParts[0U];
    }
}

void StateMachineServiceImpl::handleSetSmStateFailureModes(uint64_t f_event, const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (dataParts.size() != 2U)
    {
        LOG_ERROR() << "Invalid data: " << quote(f_data);
        return;
    }

    auto skeletonIter{m_skeletons.find(dataParts[0U])};
    if (skeletonIter != m_skeletons.end())
    {
        auto errorCodeIter{m_responseErrorCodes.find(f_event)};
        if (errorCodeIter != m_responseErrorCodes.end())
        {
            skeletonIter->second->setRequestStateStatus(errorCodeIter->second);
        }
        else
        {
            LOG_WARN() << "There is no error code mapped for: " << m_eh.getEventInfo(f_event, f_data);
        }
    }
    else
    {
        LOG_WARN() << "There is no skeleton mapped for state machine name: " << dataParts[0U];
    }
}


void StateMachineServiceImpl::handleSetSmStateInstance(const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (dataParts.size() != 2U)
    {
        LOG_ERROR() << "Invalid data EV_EH_SET_SM_SERVICE_INSTANCE: " << quote(f_data);
        return;
    }
    if (dataParts[1U] == ecucfg::START)
    {
        LOG_INFO() << "Starting SMS interface for " << dataParts[0U];
        if (offerStateMachineService(dataParts[0U]))
        {
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, f_data);
        }
        else
        {
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, f_data);
        }
    }
    else if (dataParts[1U] == ecucfg::STOP)
    {
        auto skeletonIter{m_skeletons.find(dataParts[0U])};
        if (skeletonIter != m_skeletons.end())
        {
            LOG_INFO() << "Stopping SMS interface for " << dataParts[0U];
            m_skeletons.erase(skeletonIter);
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, f_data);
        }
        else
        {
            LOG_WARN() << "There is no skeleton mapped for state machine name: " << dataParts[0U];
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, f_data);
        }
    }
    else if (dataParts[1U] == ecucfg::START_AND_BLOCK)
    {
        LOG_INFO() << "Starting SMS interface for " << dataParts[0U] << " (blocked)";
        if (offerStateMachineService(dataParts[0U], true))
        {
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, f_data);
        }
        else
        {
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, f_data);
        }
    }
}

void StateMachineServiceImpl::skelRequestState(const String& f_stateMachineName, const uint32_t f_trigger)
{
    SimpleStringStream<SimpleStringStream<>::MaxLogNumSizeAsChar> sstream{};
    sstream << f_trigger;

    String event_data{f_stateMachineName + FUNCTION_GROUP_STATE_ADD_DELIMITER + sstream.c_str()};
    LOG_INFO() << "Requesting state transition EV_EH_SET_SM_STATE " << event_data;
    m_eh.acceptEvent(EV_EH_SET_SM_STATE, event_data);
}

bool StateMachineServiceImpl::offerStateMachineService(const String& f_stateMachine, bool f_blockedForSota)
{
    bool ret{false};

    // Offer skeleton only if it is not already offered.
    if (m_skeletons.find(f_stateMachine) != m_skeletons.end())
    {
        // already offered
        return true;
    }

    // Check that the state machines was part of the configuration.
    bool found{false};

    for (auto& instanceSpecifier : m_ecucfg.getStateMachineServiceInstanceSpecifiers())
    {
        if (instanceSpecifier.m_mappedStateMachine == f_stateMachine)
        {
            StateMachineMap sms_map{instanceSpecifier.m_mappedStateMachine, instanceSpecifier.m_serviceId};
            auto skeleton{stm_make_unique<StateMachineServiceSkelImpl>( // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/sms_concept.html#handling-of-statemachineservice-instances-lifecycle
                instanceSpecifier.m_specifier_path, sms_map,
                [this](const String& f_stateMachineName, const uint32_t f_trigger) {
                    skelRequestState(f_stateMachineName, f_trigger);
                })};
            skeleton->blockForSota(f_blockedForSota);
            ret   = skeleton->start();
            found = true;

            m_skeletons.emplace(instanceSpecifier.m_mappedStateMachine, std::move(skeleton));
            LOG_DEBUG() << "Offer Service for " << instanceSpecifier.m_mappedStateMachine
                        << " with instance ID: " << static_cast<unsigned>(instanceSpecifier.m_serviceId);
            break;
        }
    }

    if (!found)
    {
        LOG_ERROR() << "Could not offer state machine service for " << quote(f_stateMachine)
                    << ": state machine not in configuration.";
    }

    return ret;
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
