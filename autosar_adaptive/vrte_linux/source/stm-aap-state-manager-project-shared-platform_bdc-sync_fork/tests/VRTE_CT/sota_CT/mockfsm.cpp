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
/// @file      tests/VRTE_CT/sota_CT/mockfsm.cpp
/// @brief     Mock for the update request state machine plugin (implementation).
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "mockfsm.hpp"

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroup.hpp"

// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::fgm::CStateMachineMock)

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

#ifndef PLUGIN_NAME
#error "Please define a plugin name."
#endif

#ifndef FSM_NAME
#error "Please define an FSM name."
#endif

CStateMachineMock::CStateMachineMock()
    : CPlugin(1, PLUGIN_NAME, pluginmanager::EPluginType::stateMachine, pluginmanager::EServerPlugin::fgm)
{
}

void CStateMachineMock::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    if (EV_EH_SET_FG_STATE == f_event)
    {
        if (m_fg)
        {
            if (f_data == "AfterUpdate")
            {
                m_fg->setState("On");  // map AfterUpdate to On as done in DefaultFG
            }
            else
            {
                m_fg->setState(f_data);
            }
        }
    }
}

void CStateMachineMock::create(eh::CIEventHandler& /*f_eh*/, CIFunctionGroup& f_fg)
{
    m_fg = &f_fg;
}

void CStateMachineMock::destroy()
{
    m_fg = nullptr;
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
