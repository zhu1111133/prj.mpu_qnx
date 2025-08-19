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
/// @file      extras/plugins/fgm/fsmupdatefg/fsmupdatefgimpl.cpp
/// @brief     Implementation of fsmupdatefg glue class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
/// @image     html  ./plugins/fgm/fsmupdatefg/fsmupdatefg.png "statemachine
/// UpdateFunctionGroup"
/// @image     latex ./plugins/fgm/fsmupdatefg/fsmupdatefg.png "statemachine
/// UpdateFunctionGroup"
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

#include "fsmupdatefgimpl.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/ieventnames.hpp"
#include "bosch/vrte/stm/fgm/functiongroupconfigureproject.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroup.hpp"
#include "bosch/vrte/stm/sota.hpp"

#include <array>
#include <map>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

const std::map<std::string, fsmupdatefg::FsmEvent> g_state2requestEvent = {
    {"On", fsmupdatefg::FsmEvent::evRequestOn},
    {"Off", fsmupdatefg::FsmEvent::evRequestOff},
    {SPECIAL_FUNCTION_GROUP_STATE_AFTER_UPDATE, fsmupdatefg::FsmEvent::evRequestOn},
    {"Verify", fsmupdatefg::FsmEvent::evRequestVerify}};

const std::map<std::string, std::array<fsmupdatefg::FsmEvent, 2>> g_state2resultEvent = {
    {"Off", {fsmupdatefg::FsmEvent::evSetStateSuccessOff, fsmupdatefg::FsmEvent::evSetStateFailedOff}},
    {"On", {fsmupdatefg::FsmEvent::evSetStateSuccessOn, fsmupdatefg::FsmEvent::evSetStateFailedOn}},
    {"Verify", {fsmupdatefg::FsmEvent::evSetStateSuccessVerify, fsmupdatefg::FsmEvent::evSetStateFailedVerify}},
    {"Invalid", {fsmupdatefg::FsmEvent::evSetStateFailed, fsmupdatefg::FsmEvent::evSetStateFailed}}};

CFsmUpdateFgImpl::CFsmUpdateFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg)
    : fsmupdatefg::FsmBehaviour()
    , m_eh(f_eh)
    , m_fg(f_fg)
{
    fsmupdatefg::Fsm* fsm{nullptr};

    if (fsmupdatefg::Fsm::createFSM(&fsm, this))
    {
        m_fsm.reset(fsm);
    }
    else
    {
        LOG_WARN() << "Failed to initialize FSM";
    }
}

const char* CFsmUpdateFgImpl::getCurrentState() const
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

void CFsmUpdateFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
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

void CFsmUpdateFgImpl::entryErrorState(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_INFO());
}

void CFsmUpdateFgImpl::entryOff(void* pArg)
{
    (void)pArg;
    LOG_INFO() << "Entering Off State...";
}

void CFsmUpdateFgImpl::entryOn(void* pArg)
{
    (void)pArg;
    LOG_INFO() << "Entering On State...";
}

void CFsmUpdateFgImpl::entryVerify(void* pArg)
{
    (void)pArg;
    LOG_INFO() << "Entering Verify State...";
}

void CFsmUpdateFgImpl::exitErrorState(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmUpdateFgImpl::exitOff(void* pArg)
{
    (void)pArg;
    LOG_DEBUG() << "Exiting Off State...";
}

void CFsmUpdateFgImpl::exitOn(void* pArg)
{
    (void)pArg;
    LOG_DEBUG() << "Exiting On State...";
}

void CFsmUpdateFgImpl::exitVerify(void* pArg)
{
    (void)pArg;
    LOG_DEBUG() << "Exiting Verify State...";
}

void CFsmUpdateFgImpl::requestSetStateOn(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string("On"));
}

void CFsmUpdateFgImpl::requestSetStateOff(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string("Off"));
}

void CFsmUpdateFgImpl::requestSetStateVerify(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    m_fg.setState(std::string("Verify"));
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
