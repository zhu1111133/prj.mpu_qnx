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
/// @file      extras/plugins/external_interfaces/update_request/updaterequestinterfaceplugin.cpp
/// @brief     Update plugin
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "updaterequestinterfaceimpl.hpp"
#include "updaterequestinterfaceplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CUpdateRequestPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CUpdateRequestPlugin::CUpdateRequestPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(
          1, "UpdateRequest", pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
{
}

void CUpdateRequestPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                    ecucfg::CIConfigManager&           f_ecucfg,
                                                    persistency::CIPersistencyHandler& f_persistency)
{
    if (!m_impl)
    {
        m_impl = stm_make_shared<CUpdateRequestSkeletonImpl>(f_eh, f_ecucfg, f_persistency);
    }
}

void CUpdateRequestPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
