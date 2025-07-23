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
/// @file      tests/VRTE_UT/common_plugin_UT/plugin_UT.cpp
/// @brief     Unittest of Plugin Class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/mock_logging.hpp"

#include "bosch/vrte/stm/pluginmanager/plugin.cpp"

using namespace bosch::vrte::stm::pluginmanager;

TEST(CPlugin_Test, constructor)
{
    CPlugin plugin(42, "some-name", EPluginType::stateMachine, EServerPlugin::fgm);

    EXPECT_EQ(42, plugin.getVersion());
    EXPECT_STREQ("some-name", plugin.getName());
    EXPECT_EQ(EPluginType::stateMachine, plugin.getType());
    EXPECT_EQ(EServerPlugin::fgm, plugin.getServer());
}
