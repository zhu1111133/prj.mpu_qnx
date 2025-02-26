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
/// @file      tests/VRTE_CT/mocks/mockextif.cpp
/// @brief     Mock for the update request interface plugin (implementation).
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "mockextif.hpp"

// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CExternalInterfaceMock)

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

#ifndef PLUGIN_NAME
#error "Please define a plugin name."
#endif

CExternalInterfaceMock::CExternalInterfaceMock()
    : CPlugin(1, PLUGIN_NAME, pluginmanager::EPluginType::externalInterfaceConfig, pluginmanager::EServerPlugin::eh)
{
}

void CExternalInterfaceMock ::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                       ecucfg::CIConfigManager&           f_ecucfg,
                                                       persistency::CIPersistencyHandler& f_persistency)
{
    (void)f_eh;
    (void)f_ecucfg;
    (void)f_persistency;
}

void CExternalInterfaceMock::destroyExternalInterfaces() {}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
