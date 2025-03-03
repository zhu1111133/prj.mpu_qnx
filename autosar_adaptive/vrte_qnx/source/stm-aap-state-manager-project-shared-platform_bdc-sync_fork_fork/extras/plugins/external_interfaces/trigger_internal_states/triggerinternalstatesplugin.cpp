//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/trigger_internal_states/triggerinternalstatesplugin.cpp
/// @brief     TriggerInternalStates plugin
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "triggerinternalstatesimpl.hpp"
#include "triggerinternalstatesplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CTriggerInternalStatesPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CTriggerInternalStatesPlugin::CTriggerInternalStatesPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(1,
              "TriggerInternalStates",
              pluginmanager::EPluginType::externalInterfaceDefault,
              pluginmanager::EServerPlugin::eh)
{
}

void CTriggerInternalStatesPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                            ecucfg::CIConfigManager&           f_ecucfg,
                                                            persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_ecucfg);
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        m_impl = stm_make_shared<CTriggerInternalStates>(f_eh);
    }
}

void CTriggerInternalStatesPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
