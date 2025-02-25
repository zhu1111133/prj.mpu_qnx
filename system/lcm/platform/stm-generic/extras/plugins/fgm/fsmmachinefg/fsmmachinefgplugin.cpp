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
/// @file      extras/plugins/fgm/fsmmachinefg/fsmmachinefgplugin.cpp
/// @brief     Implementation of fsmmachinefg glue class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "fsmmachinefgimpl.hpp"
#include "fsmmachinefgplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(stm::fgm::CFsmMachineFgPlugin) /*PRQA S 2642 ++*/
#endif

namespace stm
{
namespace fgm
{

CFsmMachineFgPlugin::CFsmMachineFgPlugin()
    : CIPlugin()
    , CPlugin(FGM_FG_MACHINESTATE_FSM_VERSION,
              FGM_FG_MACHINESTATE_FSM_LIB_NAME,
              pluginmanager::EPluginType::stateMachine,
              pluginmanager::EServerPlugin::fgm)
    , CIFunctionGroupPlugin()
    , m_impl(nullptr)
{
}

void CFsmMachineFgPlugin::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    if (m_impl)
    {
        m_impl->acceptEvent(f_event, f_data);
    }
}

void CFsmMachineFgPlugin::create(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg)
{
    m_impl = std::make_unique<CFsmMachineFgImpl>(event_helper, f_fg);
}

void CFsmMachineFgPlugin::destroy()
{
    m_impl.reset();
}

}  // namespace fgm
}  // namespace stm

