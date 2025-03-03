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
/// @file      tests/VRTE_CT/pluginmanager_CT/pluginwithinit.cpp
/// @brief     Dummy plugin with an plugin_init() function
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "dummyplugin.hpp"

STM_PLUGIN(bosch::vrte::stm::CDummyPlugin)

namespace bosch
{
namespace vrte
{
namespace stm
{

CDummyPlugin::CDummyPlugin()
    : pluginmanager::CPlugin(
          1, "DummyPlugin-WithInit", pluginmanager::EPluginType::stateMachine, pluginmanager::EServerPlugin::fgm)
{
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
