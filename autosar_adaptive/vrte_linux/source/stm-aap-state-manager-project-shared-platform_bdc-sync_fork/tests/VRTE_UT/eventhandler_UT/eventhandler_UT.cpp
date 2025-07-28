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
/// @file      tests/VRTE_UT/eventhandler_UT/eventhandler_UT.cpp
/// @brief     Unit test of CEventHandlerProject
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/externalinterfacefactory.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandlerclient.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventnames.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"
#include "mocks/bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"

using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;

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

namespace testing
{

/// @brief: Mock External interface plugin
class CExternalInterfacePluginMock : public pluginmanager::CIPluginExternalInterfaceBase
{
public:
    CExternalInterfacePluginMock() = default;
    MOCK_CONST_METHOD0(getVersion, uint32_t());
    MOCK_CONST_METHOD0(getName, std::string&());
    MOCK_CONST_METHOD0(getType, pluginmanager::EPluginType());
    MOCK_CONST_METHOD0(getServer, pluginmanager::EServerPlugin());
    MOCK_METHOD3(createExternalInterfaces,
                 void(CIEventHandler&, ecucfg::CIConfigManager&, persistency::CIPersistencyHandler&));
    MOCK_METHOD0(destroyExternalInterfaces, void());
};

/// @brief: Interface plugin not derived from pluginmanager::CIPluginExternalInterfaceBase class. Such plugins are not
/// loaded by EH
class CInvalidExternalInterfacePlugin : public pluginmanager::CIPlugin
{
public:
    CInvalidExternalInterfacePlugin() = default;
    MOCK_CONST_METHOD0(getVersion, uint32_t());
    MOCK_CONST_METHOD0(getName, std::string&());
    MOCK_CONST_METHOD0(getType, pluginmanager::EPluginType());
    MOCK_CONST_METHOD0(getServer, pluginmanager::EServerPlugin());
    MOCK_METHOD3(createExternalInterfaces,
                 void(eh::CIEventHandler& f_eh, ecucfg::CIConfigManager& f_ecucfg, persistency::CIPersistencyHandler&));
    MOCK_METHOD0(destroyExternalInterfaces, void());
};

/// @brief: Class to access CEventHandlerProject members
class CMockEventHandlerProject : public eh::CEventHandlerProject
{
public:
    CMockEventHandlerProject(pluginmanager::CIPluginManager&    f_pluginManager,
                             ecucfg::CIConfigManager&           f_configManager,
                             CIEventNames&                      f_eventNames,
                             persistency::CIPersistencyHandler& f_persistency)
        : eh::CEventHandlerProject(f_pluginManager, f_configManager, f_eventNames, f_persistency)
    {
        m_destroyExtIfDelay =
            std::chrono::milliseconds(100);  // Create shorter delay duration for destroy interface in UT
    }

    std::unique_ptr<eh::CExternalInterfacesFactory>& getInterfacesFactoryPointer()
    {
        return m_interfaceFactory;
    }
};

/// @brief: Test fixture for testing CEventHandlerProject class
class CEventHandlerProject_UT : public ::testing::Test
{
public:
    void SetUp() override {}
    void TearDown() override {}

    pluginmanager::testing::CMockIPluginManager    mockPluginManager;
    ecucfg::testing::CMockConfigManager            mockConfigManager;
    persistency::testing::CMockIPersistencyHandler mockPersistencyHandler;
    eh::testing::CMockEventNames                   mockEventNames;
};

/// <dt>Description</dt><dd>Run External Interfaces</dd>
/// <dt>Expected result</dt><dd>External Interfaces are created and destroyed</dd>
TEST_F(CEventHandlerProject_UT, runAndStopExternalInterfaces)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceDefaultPlugins;
    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceConfiguredPlugins;

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                      EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

    auto extInterfaceDefaultPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by default
    auto extInterfaceConfiguredPlugin =
        std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration

    // (un-)load default external interface plugin
    EXPECT_CALL(*extInterfaceDefaultPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*extInterfaceDefaultPlugin, destroyExternalInterfaces).Times(1);
    EXPECT_CALL(*extInterfaceDefaultPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

    // (un-)load configured external interface plugin
    EXPECT_CALL(*extInterfaceConfiguredPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*extInterfaceConfiguredPlugin, destroyExternalInterfaces).Times(1);
    EXPECT_CALL(*extInterfaceConfiguredPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

    externalInterfaceDefaultPlugins.push_back(extInterfaceDefaultPlugin);
    externalInterfaceConfiguredPlugins.push_back(extInterfaceConfiguredPlugin);

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .Times(2)
        .WillRepeatedly(Return(externalInterfaceDefaultPlugins));

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig))
        .Times(1)
        .WillOnce(Return(externalInterfaceConfiguredPlugins));

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
        .Times(1)
        .WillOnce(Return(extInterfaceConfiguredPlugin));

    eventHandler.runExternalInterfaces();
    eventHandler.destroyExternalInterfaces();
}

/// <dt>Description</dt><dd>Run External Interfaces</dd>
/// <dt>Expected result</dt><dd>Configured plugin not found</dd>
TEST_F(CEventHandlerProject_UT, runExternalInterfaces_configuredPluginNotFound)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceDefaultPlugins;

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                      EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

    auto extInterfaceDefaultPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by default

    EXPECT_CALL(*extInterfaceDefaultPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*extInterfaceDefaultPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

    externalInterfaceDefaultPlugins.push_back(extInterfaceDefaultPlugin);

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .Times(1)
        .WillOnce(Return(externalInterfaceDefaultPlugins));
    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    // Plugin not available
    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
        .Times(1)
        .WillOnce(Return(std::weak_ptr<pluginmanager::CIPlugin>()));

    eventHandler.runExternalInterfaces();
}

/// <dt>Description</dt><dd>Run External Interfaces</dd>
/// <dt>Expected result</dt><dd>Configured plugin type mismatch/dd>
TEST_F(CEventHandlerProject_UT, runExternalInterfaces_configuredPluginTypeMismatch)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceDefaultPlugins;

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                      EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

    auto extInterfaceDefaultPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by default
    auto extInterfaceConfiguredPlugin =
        std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration

    EXPECT_CALL(*extInterfaceDefaultPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*extInterfaceDefaultPlugin, getName).WillRepeatedly(ReturnRef(pluginName));
    EXPECT_CALL(*extInterfaceConfiguredPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*extInterfaceConfiguredPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

    externalInterfaceDefaultPlugins.push_back(extInterfaceDefaultPlugin);

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .Times(1)
        .WillOnce(Return(externalInterfaceDefaultPlugins));
    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
        .Times(1)
        .WillOnce(Return(extInterfaceConfiguredPlugin));

    eventHandler.runExternalInterfaces();
}

/// <dt>Description</dt><dd>Run External Interfaces</dd>
/// <dt>Expected result</dt><dd>External interface not configured/dd>
TEST_F(CEventHandlerProject_UT, runExternalInterfaces_interfaceNotConfigured)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceDefaultPlugins;

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, false}};

    auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                      EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

    auto extInterfaceDefaultPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by default
    auto extInterfaceConfiguredPlugin =
        std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration

    EXPECT_CALL(*extInterfaceDefaultPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*extInterfaceDefaultPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

    externalInterfaceDefaultPlugins.push_back(extInterfaceDefaultPlugin);

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .Times(1)
        .WillOnce(Return(externalInterfaceDefaultPlugins));
    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    eventHandler.runExternalInterfaces();
}
/// <dt>Description</dt><dd>Run External Interfaces with no external plugins</dd>
/// <dt>Expected result</dt><dd>Only internal interfaces are created. No plugins found</dd>
TEST_F(CEventHandlerProject_UT, noExternalInterfaceFound)
{
    CMockEventHandlerProject               mockEventHandler(mockPluginManager, mockConfigManager, mockEventNames,
                                              mockPersistencyHandler);
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{};
    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceDefaultPlugins{
        std::weak_ptr<pluginmanager::CIPlugin>()};  // uninitialized weak_ptr

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .Times(2)
        .WillRepeatedly(Return(externalInterfaceDefaultPlugins));

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig))
        .Times(1);
    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));  // return empty config

    mockEventHandler.runExternalInterfaces();
    mockEventHandler.destroyExternalInterfaces();

    EXPECT_NE(mockEventHandler.getInterfacesFactoryPointer(), nullptr);
}

/// <dt>Description</dt><dd>Run External Interfaces derived from wrong plugin base class</dd>
/// <dt>Expected result</dt><dd>Plugins are not loaded</dd>
TEST_F(CEventHandlerProject_UT, externalInterfacePluginTypeInvalid)
{
    CMockEventHandlerProject               mockEventHandler(mockPluginManager, mockConfigManager, mockEventNames,
                                              mockPersistencyHandler);
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{};
    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceDefaultPlugins;

    auto interfacePlugin =
        std::make_shared<CInvalidExternalInterfacePlugin>();  // external interface plugin not
                                                              // derived from CIPluginExternalInterfaceBase

    std::string pluginName = "InvalidPlugin";
    EXPECT_CALL(*interfacePlugin, getName).WillRepeatedly(ReturnRef(pluginName));

    externalInterfaceDefaultPlugins.push_back(interfacePlugin);
    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .Times(2)
        .WillRepeatedly(Return(externalInterfaceDefaultPlugins));

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig))
        .Times(1);
    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));  // return empty config

    mockEventHandler.runExternalInterfaces();
    mockEventHandler.destroyExternalInterfaces();

    EXPECT_NE(mockEventHandler.getInterfacesFactoryPointer(), nullptr);
}

/// <dt>Description</dt><dd>Process prepareupdate incoming event with two FG to be updated </dd>
/// <dt>Expected result</dt><dd>EH shall unload the plugin and sent the EV_EH_PREPARE_UPDATE_SET_FG_STATE event</dd>
TEST_F(CEventHandlerProject_UT, sotaPrepareUpdateEvent)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);
    std::vector<std::string> fgList{"DefaultFG", "UpdateFG"};
    std::string              reqFgString = JoinStrings(fgList, FUNCTION_GROUP_LIST_DELIMITER);
    std::string              uSession    = "PREPARE_UPDATE";
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true},
                                                  {"UpdateFG", "Off", {"Off", "On"}, {}, true}};

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> v_externalInterfaceConfigPlugins;
    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> v_externalInterfaceDefaultPlugins;

    auto defultPluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" + EH_INTERFACE_PLUGIN_EXTENSION;
    auto updatePluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "updatefg" + EH_INTERFACE_PLUGIN_EXTENSION;

    auto interfaceConfigPlugin  = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration
    auto interfaceDefaultPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by default

    v_externalInterfaceDefaultPlugins.push_back(interfaceDefaultPlugin);
    v_externalInterfaceConfigPlugins.push_back(interfaceConfigPlugin);

    // load default external interface plugin
    EXPECT_CALL(*interfaceConfigPlugin, createExternalInterfaces(_, _, _)).Times(2);
    EXPECT_CALL(*interfaceConfigPlugin, getName).WillRepeatedly(ReturnRef(updatePluginName));
    EXPECT_CALL(*interfaceDefaultPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*interfaceDefaultPlugin, getName).WillRepeatedly(ReturnRef(defultPluginName));
    EXPECT_CALL(*interfaceConfigPlugin, destroyExternalInterfaces).Times(2);

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .Times(1)
        .WillOnce(Return(v_externalInterfaceDefaultPlugins));

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(2).WillRepeatedly(Return(fgInfo));

    EXPECT_CALL(mockPluginManager, get(pluginmanager::EServerPlugin::eh,
                                       pluginmanager::EPluginType::externalInterfaceConfig, defultPluginName))
        .Times(2)
        .WillRepeatedly(Return(interfaceConfigPlugin));
    EXPECT_CALL(mockPluginManager, unload(pluginmanager::EServerPlugin::eh, defultPluginName))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(mockPluginManager, get(pluginmanager::EServerPlugin::eh,
                                       pluginmanager::EPluginType::externalInterfaceConfig, updatePluginName))
        .Times(2)
        .WillRepeatedly(Return(interfaceConfigPlugin));
    EXPECT_CALL(mockPluginManager, unload(pluginmanager::EServerPlugin::eh, updatePluginName))
        .Times(1)
        .WillOnce(Return(true));

    eventHandler.runExternalInterfaces();
    eventHandler.handleEvent(EV_EH_PREPARE_UPDATE, reqFgString);
}

/// <dt>Description</dt><dd>Process prepareupdate incoming event with two FG to be updated </dd>
/// <dt>Expected result</dt><dd>EH shall unload the plugin and sent the EV_EH_PREPARE_ROLLBACK_SET_FG_STATE event</dd>
TEST_F(CEventHandlerProject_UT, sotaPrepareRollbackEvent)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);
    std::vector<std::string> fgList{"DefaultFG", "UpdateFG"};
    std::string              reqFgString = JoinStrings(fgList, FUNCTION_GROUP_LIST_DELIMITER);
    std::string              uSession    = "PREPARE_ROLLBACK";
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true},
                                                  {"UpdateFG", "Off", {"Off", "On"}, {}, true}};

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> v_externalInterfaceConfigPlugins;
    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> v_externalInterfaceDefaultPlugins;

    auto defultPluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" + EH_INTERFACE_PLUGIN_EXTENSION;
    auto updatePluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "updatefg" + EH_INTERFACE_PLUGIN_EXTENSION;

    auto interfaceConfigPlugin  = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration
    auto interfaceDefaultPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by default

    v_externalInterfaceDefaultPlugins.push_back(interfaceDefaultPlugin);
    EXPECT_CALL(*interfaceDefaultPlugin, getName).WillRepeatedly(ReturnRef(defultPluginName));
    v_externalInterfaceConfigPlugins.push_back(interfaceConfigPlugin);
    EXPECT_CALL(*interfaceConfigPlugin, getName).WillRepeatedly(ReturnRef(updatePluginName));

    // load default external interface plugin
    EXPECT_CALL(*interfaceConfigPlugin, createExternalInterfaces(_, _, _)).Times(2);
    EXPECT_CALL(*interfaceDefaultPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*interfaceConfigPlugin, destroyExternalInterfaces).Times(2);

    EXPECT_CALL(mockPluginManager,
                getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
        .Times(1)
        .WillOnce(Return(v_externalInterfaceDefaultPlugins));

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(2).WillRepeatedly(Return(fgInfo));

    EXPECT_CALL(mockPluginManager, get(pluginmanager::EServerPlugin::eh,
                                       pluginmanager::EPluginType::externalInterfaceConfig, defultPluginName))
        .Times(2)
        .WillRepeatedly(Return(interfaceConfigPlugin));
    EXPECT_CALL(mockPluginManager, unload(pluginmanager::EServerPlugin::eh, defultPluginName))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(mockPluginManager, get(pluginmanager::EServerPlugin::eh,
                                       pluginmanager::EPluginType::externalInterfaceConfig, updatePluginName))
        .Times(2)
        .WillRepeatedly(Return(interfaceConfigPlugin));
    EXPECT_CALL(mockPluginManager, unload(pluginmanager::EServerPlugin::eh, updatePluginName))
        .Times(1)
        .WillOnce(Return(true));

    eventHandler.runExternalInterfaces();
    eventHandler.handleEvent(EV_EH_PREPARE_ROLLBACK, reqFgString);
}

/// <dt>Description</dt><dd>Create an Interface defined in Config by giving name of it</dd>
/// <dt>Expected result</dt><dd>The interface will be created and function will return true</dd>
TEST_F(CEventHandlerProject_UT, createConfigInterfaces_selectInterface)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceConfiguredPlugins;

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true},
        {"UpdateFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                      EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

    auto extInterfaceConfiguredPlugin =
        std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration

    // (un-)load configured external interface plugin
    EXPECT_CALL(*extInterfaceConfiguredPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*extInterfaceConfiguredPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
        .Times(1)
        .WillOnce(Return(extInterfaceConfiguredPlugin));

    EXPECT_TRUE(eventHandler.createConfigInterfaces({"DefaultFG"}));
}

/// <dt>Description</dt><dd>Try to create an Interface not defined in Config</dd>
/// <dt>Expected result</dt><dd>The interface will not be created and function will return false</dd>
TEST_F(CEventHandlerProject_UT, createConfigInterfaces_undefinedFG)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    auto interfacePlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration

    // load default external interface plugin
    EXPECT_CALL(*interfacePlugin, createExternalInterfaces(_, _, _)).Times(0);

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillRepeatedly(Return(fgInfo));

    EXPECT_CALL(mockPluginManager, get(_, _, _)).Times(0);

    EXPECT_FALSE(eventHandler.createConfigInterfaces({"UndefinedFG"}));
}

/// <dt>Description</dt><dd>Create all Interfaces defined in Config by not specifying any FG</dd>
/// <dt>Expected result</dt><dd>The interfaces will be created and function will return true</dd>
TEST_F(CEventHandlerProject_UT, createConfigInterfaces_givenEmptylist_createAll)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> externalInterfaceConfiguredPlugins;

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true},
        {"UpdateFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    {
        // DefaultFG related expectations

        auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                          EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

        auto extInterfaceConfiguredPlugin =
            std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration

        // (un-)load configured external interface plugin
        EXPECT_CALL(*extInterfaceConfiguredPlugin, createExternalInterfaces(_, _, _)).Times(1);
        EXPECT_CALL(*extInterfaceConfiguredPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

        EXPECT_CALL(mockPluginManager, get(pluginmanager::EServerPlugin::eh,
                                           pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
            .Times(1)
            .WillOnce(Return(extInterfaceConfiguredPlugin));
    }

    {
        // UpdateFG related expectations

        auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "updatefg" +
                          EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

        auto extInterfaceConfiguredPlugin =
            std::make_shared<CExternalInterfacePluginMock>();  // plugin loaded by configuration

        // (un-)load configured external interface plugin
        EXPECT_CALL(*extInterfaceConfiguredPlugin, createExternalInterfaces(_, _, _)).Times(1);
        EXPECT_CALL(*extInterfaceConfiguredPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

        EXPECT_CALL(mockPluginManager, get(pluginmanager::EServerPlugin::eh,
                                           pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
            .Times(1)
            .WillOnce(Return(extInterfaceConfiguredPlugin));
    }

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    EXPECT_TRUE(eventHandler.createConfigInterfaces({} /*create all*/));
}

/// <dt>Description</dt><dd>Try to destroy an Interface that is configured without triggerinout interface</dd>
/// <dt>Expected result</dt><dd>Destroying interface is skipped and function returns true</dd>
TEST_F(CEventHandlerProject_UT, destroyFGInterfaces_hasNotTriggerInOutInterface_returnTrue)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);
    std::vector<std::string> fgList{"DefaultFG"};
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, false /*has not an interface*/}};  // function group config

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).WillOnce(Return(fgInfo));

    bosch::vrte::stm::testing::CCaptureTraces traces;
    // Unload and destroy a configured interface of type Config
    EXPECT_EQ(eventHandler.destroyFGInterfaces(fgList), true);
    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Error, "TriggerInOut Interface is not configured for \"DefaultFG\""));
}

/// <dt>Description</dt><dd>Try to destroy an Interface when its plugin pointer is expired</dd>
/// <dt>Expected result</dt><dd>Attempt is failed and destroy function returns false</dd>
TEST_F(CEventHandlerProject_UT, destroyFGInterfaces_pluginPointerExpired_returnFalse)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);
    std::vector<std::string> fgList{"DefaultFG"};
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).WillOnce(Return(fgInfo));

    auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                      EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

    auto extInterfaceConfiguredPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin
    std::weak_ptr<CExternalInterfacePluginMock> extInterfaceConfiguredPluginWeakPtr = extInterfaceConfiguredPlugin;
    extInterfaceConfiguredPlugin.reset();  // make weak ptr expired

    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
        .Times(1)
        .WillOnce(Return(extInterfaceConfiguredPluginWeakPtr));  // return expired weak ptr

    bosch::vrte::stm::testing::CCaptureTraces traces;
    // Unload and destroy a configured interface of type Config
    EXPECT_EQ(eventHandler.destroyFGInterfaces(fgList), false);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "Plugin not found for external interface plugin of function group \"DefaultFG\""));
}

/// <dt>Description</dt><dd>Try to destroy an Interface when unload fails</dd>
/// <dt>Expected result</dt><dd>Attempt is failed and destroy function returns false</dd>
TEST_F(CEventHandlerProject_UT, destroyFGInterfaces_unloadFails_returnFalse)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);
    std::vector<std::string> fgList{"DefaultFG"};
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).WillOnce(Return(fgInfo));

    auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                      EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

    auto extInterfaceConfiguredPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin

    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
        .Times(1)
        .WillOnce(Return(extInterfaceConfiguredPlugin));

    EXPECT_CALL(*extInterfaceConfiguredPlugin, destroyExternalInterfaces).Times(1);

    EXPECT_CALL(mockPluginManager, unload(pluginmanager::EServerPlugin::eh, pluginName))
        .Times(1)
        .WillOnce(Return(false));  // unload fails

    bosch::vrte::stm::testing::CCaptureTraces traces;
    // Unload and destroy a configured interface of type Config
    EXPECT_EQ(eventHandler.destroyFGInterfaces(fgList), false);
    EXPECT_FALSE(
        traces.contains(CLogger::LogLevel::Error,
                        "Interface destroyed but plugin unloaded unsuccessfully for FG \"DefaultFG\""));  // no error
}

/// <dt>Description</dt><dd>Try to destroy an Interface with incorrect function group</dd>
/// <dt>Expected result</dt><dd>Attempt is failed and destroy function returns false</dd>
TEST_F(CEventHandlerProject_UT, destroyFGInterfaces_unknown_functiongroup_returnFalse)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);
    std::vector<std::string> fgList{"UnknownFG"};
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).WillOnce(Return(fgInfo));

    bosch::vrte::stm::testing::CCaptureTraces traces;
    // Unload and destroy a configured interface of type Config
    EXPECT_EQ(eventHandler.destroyFGInterfaces(fgList), false);
    EXPECT_FALSE(
        traces.contains(CLogger::LogLevel::Error, "Requested FG \"DefaultFG\" does not exist in ecucfg."));  // no error
}

// contains tests of handleEventExtIf for the case destroying interface plugins is failed
class FunctionGroupManagerProjectTest_handleEventExtIf_destroyFGInterfacesFailure
    : public CEventHandlerProject_UT,
      public ::testing::WithParamInterface<std::tuple<uint64_t, uint64_t>>
{
};

/// <dt>Description</dt><dd>Fail to destroy a triggerinout interface upon receiving an update event</dd>
/// <dt>Expected result</dt><dd>Corresponding event indicating update step is failed is broadcasted</dd>
TEST_P(FunctionGroupManagerProjectTest_handleEventExtIf_destroyFGInterfacesFailure, emitFailureEvent)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true /*has an interface*/}};  // function group config

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).WillOnce(Return(fgInfo));

    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, _))
        .Times(1)
        .WillOnce(Return(std::weak_ptr<CExternalInterfacePluginMock>{}));  // return expired weak ptr

    eh::testing::CMockEventHandlerClient eventListener;

    EXPECT_CALL(eventListener, acceptEventFromEh(std::get<1>(GetParam()), _));
    eventHandler.intRegisterAtEventHandler(eventListener, "TEST", false);
    eventHandler.run();
    eventHandler.handleEventExtIf(std::get<0>(GetParam()), "DefaultFG");
    eventHandler.stop();
}

INSTANTIATE_TEST_CASE_P(Parameterized,
                        FunctionGroupManagerProjectTest_handleEventExtIf_destroyFGInterfacesFailure,
                        ::testing::Values(std::make_tuple(EV_EH_PREPARE_UPDATE, EV_EH_PREPARE_UPDATE_FAILURE),
                                          std::make_tuple(EV_EH_PREPARE_ROLLBACK,
                                                          EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE)));

/// <dt>Description</dt><dd>Fail to create a triggerinout interface upon receiving verify update event</dd>
/// <dt>Expected result</dt><dd>Corresponding event indicating update step is failed is broadcasted</dd>
TEST_F(CEventHandlerProject_UT,
       handleEventExtIf_VerifyUpdateEventReceived_AnInterfaceNotConfigredForFG_emitFailureEvent)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true /*has an interface*/}};  // function group config

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).WillOnce(Return(fgInfo));

    EXPECT_CALL(mockPluginManager, load(_)).Times(1);

    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, _))
        .Times(1)
        .WillOnce(Return(std::weak_ptr<CExternalInterfacePluginMock>{}));  // return expired weak ptr

    eh::testing::CMockEventHandlerClient eventListener;

    EXPECT_CALL(eventListener, acceptEventFromEh(EV_EH_VERIFY_UPDATE_FAILURE, _));
    eventHandler.intRegisterAtEventHandler(eventListener, "TEST", false);
    eventHandler.run();

    bosch::vrte::stm::testing::CCaptureTraces traces;
    eventHandler.handleEventExtIf(EV_EH_VERIFY_UPDATE, "DefaultFG");
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "New ara::com interfaces couldn't be loaded or run, VERIFY UPDATE failed"));

    eventHandler.stop();
}

/// <dt>Description</dt><dd>Verify update event is received with proper data</dd>
/// <dt>Expected result</dt><dd>Interface is created and related success event is broadcasted</dd>
TEST_F(CEventHandlerProject_UT, handleEventExtIf_VerifyUpdateEventReceived_emitSuccesEvent)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true}};  // function group config

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).WillOnce(Return(fgInfo));

    auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + "defaultfg" +
                      EH_INTERFACE_PLUGIN_EXTENSION;  // uppercase will be converted to lower case

    auto extInterfaceConfiguredPlugin = std::make_shared<CExternalInterfacePluginMock>();  // plugin

    EXPECT_CALL(mockPluginManager, load(_)).Times(1);
    EXPECT_CALL(mockPluginManager,
                get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName))
        .Times(1)
        .WillOnce(Return(extInterfaceConfiguredPlugin));

    EXPECT_CALL(*extInterfaceConfiguredPlugin, createExternalInterfaces(_, _, _)).Times(1);
    EXPECT_CALL(*extInterfaceConfiguredPlugin, getName).WillRepeatedly(ReturnRef(pluginName));

    eh::testing::CMockEventHandlerClient eventListener;

    EXPECT_CALL(eventListener, acceptEventFromEh(EV_EH_VERIFY_UPDATE_RELOAD_FGS, "DefaultFG"));
    eventHandler.intRegisterAtEventHandler(eventListener, "TEST", false);
    eventHandler.run();

    const char* defaultPluginsPathOriginal = ::getenv("LOAD_STM_PLUGINS_PATH");

    // Set environment variable
    ::setenv("LOAD_STM_PLUGINS_PATH", pluginmanager::DEFAULT_LOAD_PLUGINS_PATH, 1);
    eventHandler.handleEventExtIf(EV_EH_VERIFY_UPDATE, "DefaultFG");
    eventHandler.stop();

    // Revert environment variable
    if (defaultPluginsPathOriginal)
    {
        ::setenv("LOAD_STM_PLUGINS_PATH", defaultPluginsPathOriginal, 1);
    }
    else
    {
        ::unsetenv("LOAD_STM_PLUGINS_PATH");
    }
}

/// <dt>Description</dt><dd>Receive an unhandled an external interface event</dd>
/// <dt>Expected result</dt><dd>No action is taken</dd>
TEST_F(CEventHandlerProject_UT, handleEventExtIf_unhandledEventReceived_NoAction)
{
    CMockEventHandlerProject eventHandler(mockPluginManager, mockConfigManager, mockEventNames, mockPersistencyHandler);

    EXPECT_CALL(mockConfigManager, getFGDataInfoList()).Times(0);  // no config loading

    eh::testing::CMockEventHandlerClient eventListener;

    EXPECT_CALL(eventListener, acceptEventFromEh(_, _)).Times(0);  // no response
    eventHandler.intRegisterAtEventHandler(eventListener, "TEST", false);
    eventHandler.run();
    eventHandler.handleEventExtIf(EV_INVALID, "DefaultFG");
    eventHandler.stop();
}

}  // namespace testing
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
