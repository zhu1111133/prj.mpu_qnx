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
/// @file      extras/plugins/fgm/fsmdefaultfg/fsmdefaultfgimpl.cpp
/// @brief     Implementation of defaultfunctiongroup glue class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
/// @image     html  ./plugins/fgm/fsmdefaultfg/fsmdefaultfg.png "statemachine
/// DefaultFunctionGroup"
/// @image     latex ./plugins/fgm/fsmdefaultfg/fsmdefaultfg.png "statemachine
/// DefaultFunctionGroup"
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/ieventnames.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroup.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/sota.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <array>
#include <map>

#include "fsmdefaultfgimpl.hpp"
#include "fsmdefaultfgplugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

const std::map<std::string, fsmdefaultfg::FsmEvent> g_state2requestEvent = {
    {"On", fsmdefaultfg::FsmEvent::evSetDefaultFgOn},
    {"Off", fsmdefaultfg::FsmEvent::evSetDefaultFgOff},
    {"Verify", fsmdefaultfg::FsmEvent::evSetDefaultFgVerify},
    {SPECIAL_FUNCTION_GROUP_STATE_AFTER_UPDATE, fsmdefaultfg::FsmEvent::evSetDefaultFgOn},
    {"Calibrate", fsmdefaultfg::FsmEvent::evSetDefaultFgCalibrate}};

const std::map<std::string, std::array<fsmdefaultfg::FsmEvent, 2>> g_state2resultEvent = {
    {"Off", {fsmdefaultfg::FsmEvent::evSetStateSuccessOff, fsmdefaultfg::FsmEvent::evSetStateFailedOff}},
    {"On", {fsmdefaultfg::FsmEvent::evSetStateSuccessOn, fsmdefaultfg::FsmEvent::evSetStateFailedOn}},
    {"Calibrate",
     {fsmdefaultfg::FsmEvent::evSetStateSuccessCalibrate, fsmdefaultfg::FsmEvent::evSetStateFailedCalibrate}},
    {"Verify", {fsmdefaultfg::FsmEvent::evSetStateSuccessVerify, fsmdefaultfg::FsmEvent::evSetStateFailedVerify}},
    {"Invalid", {fsmdefaultfg::FsmEvent::evSetStateFailed, fsmdefaultfg::FsmEvent::evSetStateFailed}}};

CFsmDefaultFgImpl::CFsmDefaultFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg)
    : fsmdefaultfg::FsmBehaviour()
    , m_eh(f_eh)
    , m_fg(f_fg)
{
    fsmdefaultfg::Fsm* fsm{nullptr};

    if (fsmdefaultfg::Fsm::createFSM(&fsm, this))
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

    m_monitorInstanceIdentifier = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_DefaultFG";

    registerToMonitorInstance();
}

CFsmDefaultFgImpl::~CFsmDefaultFgImpl()
{
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstanceIdentifier);
}

void CFsmDefaultFgImpl::registerToMonitorInstance()
{

    /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto eventData = JoinStrings(
        {m_monitorInstanceIdentifier, fgm::FunctionGroupDefaultFunctionGroup::STM_DEFAULTFUNCTIONGROUP_FUNCTIONGROUP},
        COMMA_DELIMITER);
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_CREATE_INSTANCE, eventData);

    /* RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto eventIdFailed =
        JoinStrings({m_monitorInstanceIdentifier, "failEvent", std::to_string(EV_FGM_PRECONSTRUCT_FAILED),
                     fgm::FunctionGroupDefaultFunctionGroup::STM_DEFAULTFUNCTIONGROUP_FUNCTIONGROUP},
                    COMMA_DELIMITER);
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFailed);
}

const char* CFsmDefaultFgImpl::getCurrentState() const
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

void CFsmDefaultFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_SET_FG_STATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data) +
                           " current state: " + quote(std::string(getCurrentState())); /** \note Log used for QT */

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

void CFsmDefaultFgImpl::entryDefaultFunctionGroupCalibrate(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmDefaultFgImpl::entryDefaultFunctionGroupVerify(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmDefaultFgImpl::entryDefaultFunctionGroupOff(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmDefaultFgImpl::entryDefaultFunctionGroupOn(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmDefaultFgImpl::entryErrorState(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmDefaultFgImpl::exitDefaultFunctionGroupCalibrate(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmDefaultFgImpl::exitDefaultFunctionGroupVerify(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmDefaultFgImpl::exitDefaultFunctionGroupOff(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmDefaultFgImpl::exitDefaultFunctionGroupOn(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmDefaultFgImpl::exitErrorState(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmDefaultFgImpl::requestSetStateOn(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string(FuncGroupDefaultFunctionGroup::STM_DEFAULTFUNCTIONGROUP_ON));
}

void CFsmDefaultFgImpl::requestSetStateOff(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string(FuncGroupDefaultFunctionGroup::STM_DEFAULTFUNCTIONGROUP_OFF));
}

void CFsmDefaultFgImpl::requestSetStateVerify(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string(FuncGroupDefaultFunctionGroup::STM_DEFAULTFUNCTIONGROUP_VERIFY));
}

void CFsmDefaultFgImpl::requestSetStateCalibrate(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string(FuncGroupDefaultFunctionGroup::STM_DEFAULTFUNCTIONGROUP_CALIBRATE));
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
