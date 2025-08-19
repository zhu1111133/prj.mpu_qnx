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
/// @file      tests/VRTE_UT/eventhandlerprj_UT/eventhandlerprj_UT.cpp
/// @brief     Unit test of CEventHandlerProject
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ceventhandler.hpp"
#include "bosch/vrte/stm/eh/mock_eventnames.hpp"
#include "bosch/vrte/stm/mock_event.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_pluginmanager.hpp"
#include "utilities/mock_env.hpp"
#include "utilities/mock_exit.hpp"

#define exit exitMock
#define private public
#define protected public
#define getenv getenvMock
#include "bosch/vrte/stm/eh/eventhandlerproject.cpp"
#undef private
#undef protected
#undef exit
#undef getenv

using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::StrEq;
namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @brief: Stub implementation of CExternalInterfacesFactory class
eh::CExternalInterfacesFactory::CExternalInterfacesFactory(eh::CIEventHandler& eh)
    : m_eh(eh)
{
}

eh::CExternalInterfacesFactory::~CExternalInterfacesFactory() {}

void eh::CExternalInterfacesFactory::start() {}

void eh::CExternalInterfacesFactory::create() {}

}  // namespace eh

/// @defgroup CEventHandlerPrj_Test CEventHandlerPrj unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CEventHandlerPrj_UT
///     :id: TS_UNIT_CEventHandlerPrj_UT
///     :tags: test_boundary
///
///     Tests creation and deletion of external interfaces plugins under different scenarios.
///
/// @endverbatim
class CEventHandlerPrj_UT : public StateManagementTest
{
public:
    static void SetUpTestCase()
    {
        m_plugin_shared = std::make_shared<pluginmanager::TestPlugin>();
        m_plugin        = m_plugin_shared;
        StateManagementTest::SetUpTestCase();
    }
    void SetUp() override
    {
        m_config = {
            {"TestPlugin", "/TestPlugin", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, true}};
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(testing::AnyNumber());
    }
    // todo
    std::shared_ptr<eh::CEventHandlerProject> create_CEventHandlerProject()
    {
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(_, _))
            .WillRepeatedly(Return(std::chrono::milliseconds(0U)));
        static String pluginname("plugin");
        // "getName" used for traces only
        EXPECT_CALL(*pluginmanager::mockCPluginPtr, getName()).WillRepeatedly(Return(pluginname.c_str()));
        return std::make_shared<eh::CEventHandlerProject>(pluginManager, configManager, eventNames, persistancyHander);
    }

    static std::map<uint64_t, const std::string>      eventMap;
    static bosch::vrte::stm::eh::CEventNames          eventNames;
    Vector<ecucfg::FunctionGroupInfo>                 m_config;
    static std::shared_ptr<pluginmanager::TestPlugin> m_plugin_shared;
    static std::weak_ptr<pluginmanager::TestPlugin>   m_plugin;
    pluginmanager::CPluginManager                     pluginManager;
    ecucfg::CIConfigManagerMockDelegate               configManager;
    persistency::CIPersistencyHandlerMockDelegate     persistancyHander;
};

std::map<uint64_t, const std::string>      CEventHandlerPrj_UT::eventMap;
eh::CEventNames                            CEventHandlerPrj_UT::eventNames(eventMap);
std::shared_ptr<pluginmanager::TestPlugin> CEventHandlerPrj_UT::m_plugin_shared;
std::weak_ptr<pluginmanager::TestPlugin>   CEventHandlerPrj_UT::m_plugin;

/////////////////////////////////////////

TEST_F(CEventHandlerPrj_UT, constructorAndDestructor)
{
    EXPECT_NO_THROW(create_CEventHandlerProject());
}

/////////////////////////////////////////

TEST_F(CEventHandlerPrj_UT, runExternalInterfaces_success)
{
    auto                                       eventHandler     = create_CEventHandlerProject();
    std::shared_ptr<pluginmanager::TestPlugin> m_plugin2_shared = std::make_shared<pluginmanager::TestPlugin>();
    std::weak_ptr<pluginmanager::TestPlugin>   m_plugin2        = m_plugin2_shared;
    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .WillOnce(Return(std::vector<std::weak_ptr<pluginmanager::CIPlugin>>{m_plugin, m_plugin2}));
    EXPECT_NO_THROW(eventHandler->runExternalInterfaces());
}

/////////////////////////////////////////

TEST_F(CEventHandlerPrj_UT, destroyExternalInterfaces_EmptyLists)
{
    auto eventHandler = create_CEventHandlerProject();
    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .WillOnce(Return(std::vector<std::weak_ptr<pluginmanager::CIPlugin>>()));
    EXPECT_NO_THROW(eventHandler->destroyExternalInterfaces());
}

TEST_F(CEventHandlerPrj_UT, destroyExternalInterfaces)
{
    auto eventHandler = create_CEventHandlerProject();
    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .WillOnce(Return(std::vector<std::weak_ptr<pluginmanager::CIPlugin>>{m_plugin}));
    EXPECT_NO_THROW(eventHandler->destroyExternalInterfaces());
}

/////////////////////////////////////////

TEST_F(CEventHandlerPrj_UT, createInterface_PluginNotValid)
{
    auto                                   eventHandler = create_CEventHandlerProject();
    std::weak_ptr<pluginmanager::CIPlugin> plugin;
    EXPECT_NO_THROW(eventHandler->createInterface(plugin));
}

TEST_F(CEventHandlerPrj_UT, createInterface_PluginNotExternalInterfaces)
{
    auto                                   eventHandler = create_CEventHandlerProject();
    std::weak_ptr<pluginmanager::CIPlugin> plugin       = m_plugin_shared;
    EXPECT_NO_THROW(eventHandler->createInterface(plugin));
}

TEST_F(CEventHandlerPrj_UT, createInterface_PluginExternalInterfaces)
{
    auto eventHandler                             = create_CEventHandlerProject();
    auto plugin_shared                            = std::make_shared<pluginmanager::TestPluginExternalInterfaceBase>();
    std::weak_ptr<pluginmanager::CIPlugin> plugin = plugin_shared;
    EXPECT_CALL(*pluginmanager::mockCPluginPtr, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_NO_THROW(eventHandler->createInterface(plugin));
}

/////////////////////////////////////////

TEST_F(CEventHandlerPrj_UT, destroyInterface_PluginNotValid)
{
    auto                                   eventHandler = create_CEventHandlerProject();
    std::weak_ptr<pluginmanager::CIPlugin> plugin;
    EXPECT_NO_THROW(eventHandler->destroyInterface(plugin));
}

TEST_F(CEventHandlerPrj_UT, destroyInterface_PluginNotExternalInterfaces)
{
    auto                                   eventHandler = create_CEventHandlerProject();
    std::weak_ptr<pluginmanager::CIPlugin> plugin       = m_plugin_shared;
    EXPECT_NO_THROW(eventHandler->destroyInterface(plugin));
}

TEST_F(CEventHandlerPrj_UT, destroyInterface_PluginExternalInterfaces)
{
    auto eventHandler                             = create_CEventHandlerProject();
    auto plugin_shared                            = std::make_shared<pluginmanager::TestPluginExternalInterfaceBase>();
    std::weak_ptr<pluginmanager::CIPlugin> plugin = plugin_shared;
    EXPECT_CALL(*pluginmanager::mockCPluginPtr, destroyExternalInterfaces()).Times(1);
    EXPECT_NO_THROW(eventHandler->destroyInterface(plugin));
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
