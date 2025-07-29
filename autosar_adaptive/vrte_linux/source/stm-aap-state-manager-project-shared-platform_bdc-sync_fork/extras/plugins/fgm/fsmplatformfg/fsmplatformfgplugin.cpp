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
/// @file      extras/plugins/fgm/fsmplatformfg/fsmplatformfgplugin.cpp
/// @brief     Implementation of fsmplatformfg glue class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

#include "fsmplatformfgimpl.hpp"
#include "fsmplatformfgplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::fgm::CFsmPlatformFgPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

constexpr const char* FuncGroupPlatformFunctionGroup::STM_PLATFORMFUNCTIONGROUP_FUNCTIONGROUP;

constexpr const char* FunctionGroupPlatformState::STM_PLATFORMFUNCTIONGROUP_OFF;
constexpr const char* FunctionGroupPlatformState::STM_PLATFORMFUNCTIONGROUP_ON;
constexpr const char* FunctionGroupPlatformState::STM_PLATFORMFUNCTIONGROUP_VERIFY;

CFsmPlatformFgPlugin::CFsmPlatformFgPlugin()
    : CPlugin(FGM_FG_PLATFORMFUNCTIONGROUP_FSM_VERSION,
              FGM_FG_PLATFORMFUNCTIONGROUP_FSM_LIB_NAME,
              pluginmanager::EPluginType::stateMachine,
              pluginmanager::EServerPlugin::fgm)
{
}

void CFsmPlatformFgPlugin::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    if (m_impl)
    {
        m_impl->acceptEvent(f_event, f_data);
    }
}

void CFsmPlatformFgPlugin::create(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg)
{
    m_impl = std::make_unique<CFsmPlatformFgImpl>(f_eh, f_fg);
}

void CFsmPlatformFgPlugin::destroy()
{
    m_impl.reset();
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
