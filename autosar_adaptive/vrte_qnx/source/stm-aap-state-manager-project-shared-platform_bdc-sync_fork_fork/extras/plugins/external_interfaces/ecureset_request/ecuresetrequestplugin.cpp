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
/// @file      extras/plugins/external_interfaces/ecureset_request/ecuresetrequestplugin.cpp
/// @brief     ECUResetRequest plugin implementation
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/processconfig.hpp"
#include "ecuresetrequestimpl.hpp"
#include "ecuresetrequestplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CEcuResetRequestPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CEcuResetRequestPlugin::CEcuResetRequestPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(
          1, "EcuResetRequest", pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
{
}

void CEcuResetRequestPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                      ecucfg::CIConfigManager&           f_ecucfg,
                                                      persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_persistency);
    if (!m_impl)
    {
        String instanceSpecifierPreamble{String(STM_EXECUTABLE_SHORT_NAME) + "/" +
                                         String(ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME) + "/" +
                                         String(SW_COMPONENT_PROTOTYPE_ECURESET_SHORT_NAME)};
        String instanceSpecificer{instanceSpecifierPreamble + "/PP_EcuResetRequest"};
        // Instantiate EcuResetRequestImpl class and provide them with event config
        m_impl = stm_make_shared<CEcuResetRequestImpl>(f_eh, f_ecucfg, instanceSpecificer);
    }
}

void CEcuResetRequestPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
