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
/// @file      extras/plugins/eh/seh_ecuresetrequest/sehecurstreqplugin.cpp
/// @brief     Special Event Handler plugin implementation for EcuResetRequest functionality
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "sehecurstreqimpl.hpp"
#include "sehecurstreqplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CSehEcuRstReqPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CSehEcuRstReqPlugin::CSehEcuRstReqPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(SEH_ECURESETREQUEST_VERSION,
              "librb-sm-plugin-seh-ecureset-request.so",
              pluginmanager::EPluginType::externalInterfaceDefault,
              pluginmanager::EServerPlugin::eh)
{
}

void CSehEcuRstReqPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                   ecucfg::CIConfigManager&           f_ecucfg,
                                                   persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        m_impl = stm_make_shared<CSehEcuRstReqImpl>(f_eh, f_ecucfg);
    }
}

void CSehEcuRstReqPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
