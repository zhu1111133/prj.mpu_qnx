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
/// @file      extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_plugin.cpp
/// @brief     TriggerOut interface plugin implementation
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "trigger_out_state_machine_impl.hpp"
#include "trigger_out_state_machine_plugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CTriggerOutStateMachinePlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CTriggerOutStateMachinePlugin::CTriggerOutStateMachinePlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(1,
              "TriggerOutService",
              pluginmanager::EPluginType::externalInterfaceDefault,
              pluginmanager::EServerPlugin::eh)
{
}

void CTriggerOutStateMachinePlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                             ecucfg::CIConfigManager&           f_ecucfg,
                                                             persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_persistency);
    if (!m_impl)
    {
        m_impl = std::make_unique<CTriggerOutStateMachineImpl>(f_eh, f_ecucfg);
    }
}

void CTriggerOutStateMachinePlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
