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
/// @file      extras/plugins/external_interfaces/component_state_request/componentstaterequestplugin.cpp
/// @brief     Component State Request Plugin
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "componentstaterequestimpl.hpp"
#include "componentstaterequestplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CComponentStateRequestPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CComponentStateRequestPlugin ::CComponentStateRequestPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(1,
              "ComponentStateRequest",
              pluginmanager::EPluginType::externalInterfaceDefault,
              pluginmanager::EServerPlugin::eh)
{
}

void CComponentStateRequestPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                            ecucfg::CIConfigManager&           f_ecucfg,
                                                            persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_ecucfg);
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        m_impl = stm_make_shared<CComponentRequestSkeletonImpl>(f_eh);
    }
}

void CComponentStateRequestPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
