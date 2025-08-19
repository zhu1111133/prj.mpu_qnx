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
/// @file      extras/plugins/fgm/fsmmachinefg/fsmmachinefgimpl.cpp
/// @brief     Implementation of machinefg glue class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
/// @image     html  ./plugins/fgm/fsmmachinefg/fsmmachinefg.png "statemachine
/// MachineFunctionGroup"
/// @image     latex ./plugins/fgm/fsmmachinefg/fsmmachinefg.png "statemachine
/// MachineFunctionGroup"
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/ieventnames.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroup.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <array>
#include <map>

#include "fsmmachinefgimpl.hpp"
#include "fsmmachinefgplugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

const std::map<std::string, fsmmachinefg::FsmEvent> g_state2requestEvent = {
    {"Restart", fsmmachinefg::FsmEvent::evRequestRestart},
    {"Shutdown", fsmmachinefg::FsmEvent::evRequestShutdown},
    {"Shutdown_Entered", fsmmachinefg::FsmEvent::evOsmShutdownEntered},
    {"Shutdown_Reached", fsmmachinefg::FsmEvent::evRequestShutdownOS}};

const std::map<std::string, std::array<fsmmachinefg::FsmEvent, 2>> g_state2resultEvent = {
    {"Restart", {fsmmachinefg::FsmEvent::evSetStateSuccessRestart, fsmmachinefg::FsmEvent::evSetStateFailedRestart}},
    {"RestartOS",
     {fsmmachinefg::FsmEvent::evSetStateSuccessRestartOS, fsmmachinefg::FsmEvent::evSetStateFailedRestartOS}},
    {"Shutdown", {fsmmachinefg::FsmEvent::evSetStateSuccessShutdown, fsmmachinefg::FsmEvent::evSetStateFailedShutdown}},
    {"ShutdownOS",
     {fsmmachinefg::FsmEvent::evSetStateSuccessShutdownOS, fsmmachinefg::FsmEvent::evSetStateFailedShutdownOS}},
    {"Invalid", {fsmmachinefg::FsmEvent::evSetStateFailed, fsmmachinefg::FsmEvent::evSetStateFailed}}};

CFsmMachineFgImpl::CFsmMachineFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg)
    : fsmmachinefg::FsmBehaviour()
    , m_eh(f_eh)
    , m_fg(f_fg)
{
    fsmmachinefg::Fsm* fsm{nullptr};

    if (fsmmachinefg::Fsm::createFSM(&fsm, this))
    {
        m_fsm.reset(fsm);
    }
    else
    {
        LOG_WARN() << "Failed to initialize FSM";
    }

    /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto instanceSpecifierPreamble = JoinStrings(
        {STM_EXECUTABLE_SHORT_NAME, ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME, SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME},
        '/');

    m_monitorInstanceIdentifier = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_MachineStateFG";

    registerToMonitorInstance();
}

CFsmMachineFgImpl::~CFsmMachineFgImpl()
{
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstanceIdentifier);
}

void CFsmMachineFgImpl::registerToMonitorInstance()
{
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto excludeStateList = JoinStrings({"Off", "Startup", "ShutdownOS", "RestartOS"}, SEMICOLON_DELIMITER);

    /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto eventData = JoinStrings(
        {m_monitorInstanceIdentifier, fgm::FunctionGroupMachineFG::STM_MACHINEFG_FUNCTIONGROUP, excludeStateList},
        COMMA_DELIMITER);
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_CREATE_INSTANCE, eventData);

    /*RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto eventIdTransitionFail =
        JoinStrings({m_monitorInstanceIdentifier, "failEvent",
                     std::to_string(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_FAIL), std::string()},
                    COMMA_DELIMITER);
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdTransitionFail);

    /*RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto eventIdFailed =
        JoinStrings({m_monitorInstanceIdentifier, "failEvent", std::to_string(EV_FGM_PRECONSTRUCT_FAILED),
                     fgm::FunctionGroupMachineFG::STM_MACHINEFG_FUNCTIONGROUP},
                    COMMA_DELIMITER);
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFailed);
}

const char* CFsmMachineFgImpl::getCurrentState() const
{
    if (m_fsm)
    {
        return m_fsm->getStateName();
    }
    else
    {
        return "";
    }
}

void CFsmMachineFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_SET_FG_STATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data) + " current state: " + quote(std::string(getCurrentState()));

        if (!f_data.empty())
        {
            auto it = g_state2requestEvent.find(f_data);
            if (it != g_state2requestEvent.end())
            {
                if (m_fsm)
                {
                    m_fsm->acceptEvent(it->second, nullptr);
                }
            }
            else
            {
                m_eh.acceptEvent(EV_FGM_SET_FG_STATE_INVALID,
                                 m_fg.getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER + f_data);
            }
        }
        else
        {
            LOG_DEBUG() << "Event " << m_eh.getEventInfo(f_event, f_data) << " is skipped";
        }
    }
    break;

    case EV_FGM_SET_FG_STATE_SUCCESS:
    case EV_FGM_SET_FG_STATE_FAIL:
    case EV_FGM_SET_FG_STATE_INVALID:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        auto it = g_state2resultEvent.find(f_data);
        if (it != g_state2resultEvent.end())
        {
            // Depending on whether the event is success or not, we take the first event or the second.
            bool success = (EV_FGM_SET_FG_STATE_SUCCESS == f_event);
            if (m_fsm)
            {
                m_fsm->acceptEvent(it->second[success ? 0UL : 1UL], nullptr);
            }
        }
        else
        {
            LOG_WARN() << "Unknown state: " << quote(f_data);
        }
    }
    break;

    default:
        break;
    }
}

void CFsmMachineFgImpl::entryErrorState(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmMachineFgImpl::entryRestart(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmMachineFgImpl::entryRestartOS(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmMachineFgImpl::entryShutdown(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmMachineFgImpl::entryShutdownOS(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmMachineFgImpl::entryStartup(void* pArg)
{
    (void)pArg;
    LOG_INFO() << "MachineFG now in startup state";
}

void CFsmMachineFgImpl::exitErrorState(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmMachineFgImpl::exitRestart(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmMachineFgImpl::exitRestartOS(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmMachineFgImpl::exitShutdown(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmMachineFgImpl::exitShutdownOS(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmMachineFgImpl::exitStartup(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmMachineFgImpl::requestShutdown(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());

    std::string state;
    auto        knownRequest{true};
    switch (m_shutdownType)
    {
    case EShutdownTriggerType::kShutdown:
    {
        state          = FunctionGroupMachineFGState::SHUTDOWN;
        m_shutdownType = EShutdownTriggerType::kShutdownOS;
        break;
    }

    case EShutdownTriggerType::kRestart:
    {
        state          = FunctionGroupMachineFGState::RESTART;
        m_shutdownType = EShutdownTriggerType::kRestartOS;
        break;
    }

    case EShutdownTriggerType::kShutdownOS:
    {
        state = FunctionGroupMachineFGState::SHUTDOWNOS;
        break;
    }

    case EShutdownTriggerType::kRestartOS:
    {
        state = FunctionGroupMachineFGState::RESTARTOS;
        break;
    }

    default:
    {
        LOG_WARN() << "unknown request shutdown type";
        knownRequest = false;
        break;
    }
    }

    if (knownRequest)
    {
        m_fg.setState(state);
    }
}

void CFsmMachineFgImpl::setTriggerRestart(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_shutdownType = EShutdownTriggerType::kRestart;
}

void CFsmMachineFgImpl::setTriggerShutdown(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_shutdownType = EShutdownTriggerType::kShutdown;
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
