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
/// @file      extras/plugins/fgm/fsmplatformfg/fsmplatformfgimpl.cpp
/// @brief     Implementation of machinefg glue class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
/// @image     html  ./plugins/fgm/fsmplatformfg/fsmplatformfg.png "statemachine
/// MachineFunctionGroup"
/// @image     latex ./plugins/fgm/fsmplatformfg/fsmplatformfg.png "statemachine
/// MachineFunctionGroup"
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/ieventnames.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroup.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/sota.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <array>
#include <map>

#include "fsmplatformfgimpl.hpp"
#include "fsmplatformfgplugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

const std::map<std::string, fsmplatformfg::FsmEvent> g_state2requestEvent = {
    {"On", fsmplatformfg::FsmEvent::evSetPlatformFgOn},
    {"Off", fsmplatformfg::FsmEvent::evSetPlatformFgOff},
    {"Verify", fsmplatformfg::FsmEvent::evSetPlatformFgVerify},
    {SPECIAL_FUNCTION_GROUP_STATE_AFTER_UPDATE, fsmplatformfg::FsmEvent::evSetPlatformFgOn}};

const std::map<std::string, std::array<fsmplatformfg::FsmEvent, 2>> g_state2resultEvent = {
    {"Off", {fsmplatformfg::FsmEvent::evSetStateSuccessOff, fsmplatformfg::FsmEvent::evSetStateFailedOff}},
    {"On", {fsmplatformfg::FsmEvent::evSetStateSuccessOn, fsmplatformfg::FsmEvent::evSetStateFailedOn}},
    {"Verify", {fsmplatformfg::FsmEvent::evSetStateSuccessVerify, fsmplatformfg::FsmEvent::evSetStateFailedVerify}},
    {"Invalid", {fsmplatformfg::FsmEvent::evSetStateFailed, fsmplatformfg::FsmEvent::evSetStateFailed}}};

CFsmPlatformFgImpl::CFsmPlatformFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg)
    : fsmplatformfg::FsmBehaviour()
    , m_eh(f_eh)
    , m_fg(f_fg)
{
    fsmplatformfg::Fsm* fsm{nullptr};

    if (fsmplatformfg::Fsm::createFSM(&fsm, this))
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

    m_monitorInstanceIdentifier = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_PlatformFG";

    if (m_registerToMonitorInstance)
    {
        registerToMonitorInstance();
    }
}

CFsmPlatformFgImpl::~CFsmPlatformFgImpl()
{
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstanceIdentifier);
}

void CFsmPlatformFgImpl::registerToMonitorInstance()
{
    /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto eventData = JoinStrings(
        {m_monitorInstanceIdentifier, fgm::FuncGroupPlatformFunctionGroup::STM_PLATFORMFUNCTIONGROUP_FUNCTIONGROUP},
        COMMA_DELIMITER);
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_CREATE_INSTANCE, eventData);

    /* RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto eventIdFailed =
        JoinStrings({m_monitorInstanceIdentifier, "failEvent", std::to_string(EV_FGM_PRECONSTRUCT_FAILED),
                     fgm::FuncGroupPlatformFunctionGroup::STM_PLATFORMFUNCTIONGROUP_FUNCTIONGROUP},
                    COMMA_DELIMITER);
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFailed);
}

const char* CFsmPlatformFgImpl::getCurrentState() const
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

void CFsmPlatformFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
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

void CFsmPlatformFgImpl::entryPlatformFunctionGroupVerify(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmPlatformFgImpl::entryPlatformFunctionGroupOff(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmPlatformFgImpl::entryPlatformFunctionGroupOn(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmPlatformFgImpl::entryErrorState(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmPlatformFgImpl::exitPlatformFunctionGroupVerify(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmPlatformFgImpl::exitPlatformFunctionGroupOff(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmPlatformFgImpl::exitPlatformFunctionGroupOn(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmPlatformFgImpl::exitErrorState(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmPlatformFgImpl::requestSetStateOn(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string(FunctionGroupPlatformState::STM_PLATFORMFUNCTIONGROUP_ON));
}

void CFsmPlatformFgImpl::requestSetStateOff(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string(FunctionGroupPlatformState::STM_PLATFORMFUNCTIONGROUP_OFF));
}

void CFsmPlatformFgImpl::requestSetStateVerify(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string(FunctionGroupPlatformState::STM_PLATFORMFUNCTIONGROUP_VERIFY));
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
