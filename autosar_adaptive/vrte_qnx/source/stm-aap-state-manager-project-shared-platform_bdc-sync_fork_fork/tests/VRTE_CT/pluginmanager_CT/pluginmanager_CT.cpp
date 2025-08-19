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
/// @file      tests/VRTE_CT/pluginmanager_CT/pluginmanager_CT.cpp
/// @brief     Component tests for STM class CPluginManager
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/mock_logging.hpp"

#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

using namespace bosch::vrte::stm;

using testing::_;
using testing::HasSubstr;
using testing::AtLeast;
using testing::AnyNumber;

class PluginManager_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }
};

TEST_F(PluginManager_Test, load_oneLibraryWithoutInit_onlyOnePlugin)
{
    pluginmanager::CPluginManager plugins;

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Info, HasSubstr("Load plugins from /opt/vrte/tests/ct/pluginmanager")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Info, HasSubstr("Plugin loaded (path:")))
        .Times(AtLeast(1));
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error, HasSubstr("Invalid data:")))
        .Times(AnyNumber());

    plugins.load("/opt/vrte/tests/ct/pluginmanager");

    auto pluginVec = plugins.getAll(pluginmanager::EServerPlugin::fgm, pluginmanager::EPluginType::stateMachine);

    EXPECT_EQ(1U, pluginVec.size());

    auto pluginShared = pluginVec.at(0).lock();
    EXPECT_TRUE(pluginShared);
    EXPECT_STREQ("DummyPlugin-WithInit", pluginShared->getName());
}
