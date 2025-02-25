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

#define STM_LOG_CONTEXT ALL
#include "logging.hpp"


#include "fgm/ifunctiongroup.hpp"
#include "processconfig.hpp"
#include "stringutils.hpp"

#include <array>
#include <map>
#include <thread>
#include "fsmplatformfgimpl.hpp"
#include "fsmplatformfgplugin.hpp"
#include "evt/message_fgm.hpp"
#include "global_config.hpp"

namespace stm
{
namespace fgm
{

const std::map<std::string, fsmplatformfg::FsmEvent> CFsmPlatformFgImpl::m_state2requestEvent = {
    {"On", fsmplatformfg::FsmEvent::evSetPlatformFgOn},
    {"Off", fsmplatformfg::FsmEvent::evSetPlatformFgOff},
    {"Verify", fsmplatformfg::FsmEvent::evSetPlatformFgVerify}
};

const std::map<std::string, std::array<fsmplatformfg::FsmEvent, 2>> CFsmPlatformFgImpl::m_state2resultEvent = {
    {"Off", {fsmplatformfg::FsmEvent::evSetStateSuccessOff, fsmplatformfg::FsmEvent::evSetStateFailedOff}},
    {"On", {fsmplatformfg::FsmEvent::evSetStateSuccessOn, fsmplatformfg::FsmEvent::evSetStateFailedOn}},
    {"Verify", {fsmplatformfg::FsmEvent::evSetStateSuccessVerify, fsmplatformfg::FsmEvent::evSetStateFailedVerify}},
    {"Invalid", {fsmplatformfg::FsmEvent::evSetStateFailed, fsmplatformfg::FsmEvent::evSetStateFailed}}};

CFsmPlatformFgImpl::CFsmPlatformFgImpl(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg)
    : fsmplatformfg::FsmBehaviour()
    , _event_helper(event_helper)
    , m_fg(f_fg)
{
    fsmplatformfg::Fsm* fsm{nullptr};

    if (fsmplatformfg::Fsm::createFSM(&fsm, this))
    {
        m_fsm.reset(fsm);
    }
    else
    {
        LOG_WARN << "Failed to initialize FSM";
    }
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

void CFsmPlatformFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data) const
{
    switch (f_event)
    {
    case evt::EV_EH_SET_FG_STATE:
    {
        LOG_DEBUG << " current state: " + quote(std::string(getCurrentState()));

        if (!f_data.empty())
        {
            const auto& it = getRequestEventMap().find(f_data);
            if (it != getRequestEventMap().end())
            {
                if (m_fsm)
                {
                    m_fsm->acceptEvent(it->second, nullptr);
                }
            }
            else
            {
                LOG_WARN << "Unknown state: " << quote(f_data);
            }
        }
        else
        {
            LOG_DEBUG << "Event is skipped";
        }
    }
    break;

    case evt::EV_FGM_SET_FG_STATE_SUCCESS:
    case evt::EV_FGM_SET_FG_STATE_FAIL:
    {
        const auto& it = getResultEventMap().find(f_data);
        if (it != getResultEventMap().end())
        {
            // Depending on whether the event is success or not, we take the first event or the second.
            const bool success = (evt::EV_FGM_SET_FG_STATE_SUCCESS == f_event);
            if (m_fsm)
            {
                m_fsm->acceptEvent(it->second[success ? 0UL : 1UL], nullptr);
            }
        }
        else
        {
            LOG_WARN << "Unknown state: " << quote(f_data);
        }
    }
    break;

    default:
    {
         break;
    }
    }
}

void CFsmPlatformFgImpl::requestSetStateOn(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(std::string(FunctionGroupPlatformState::STM_PLATFORMFUNCTIONGROUP_ON));
}

void CFsmPlatformFgImpl::requestSetStateOff(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(std::string(FunctionGroupCommon::OFF));
}

void CFsmPlatformFgImpl::requestSetStateVerify(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(std::string(FunctionGroupPlatformState::STM_PLATFORMFUNCTIONGROUP_VERIFY));
}

}  // namespace fgm
}  // namespace stm

