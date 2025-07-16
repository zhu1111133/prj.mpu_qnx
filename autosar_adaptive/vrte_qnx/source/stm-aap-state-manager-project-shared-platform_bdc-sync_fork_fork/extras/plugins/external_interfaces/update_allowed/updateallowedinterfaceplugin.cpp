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
/// @file      extras/plugins/external_interfaces/update_allowed/updateallowedinterfaceplugin.cpp
/// @brief     UpdateAllowed plugin
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam EM/STM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "updateallowedinterfaceimpl.hpp"
#include "updateallowedinterfaceplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CUpdateAllowedPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CUpdateAllowedPlugin::CUpdateAllowedPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(
          1, "UpdateAllowed", pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
{
}

void CUpdateAllowedPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                    ecucfg::CIConfigManager&           f_ecucfg,
                                                    persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_ecucfg);
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        m_impl = std::make_unique<CUpdateAllowedSkeletonImpl>(f_eh);
    }
}

void CUpdateAllowedPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
