//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_pluginmanager/pluginmanager_UT.cpp
/// @brief     Unittest of PluginManager Class
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT PLG
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "bosch/vrte/stm/eh/mock_eventhandler.h"
#include "bosch/vrte/stm/mock_logging.h"
#include "bosch/vrte/stm/osm/mock_fsmmanagerosm.h"
#include "bosch/vrte/stm/osm/mock_ioperationalstatemanager.h"

#include "bosch/vrte/stm/pluginmanager/mock_iplugin.h"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "bosch/vrte/stm/types.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <iostream>
#include <map>
#include <memory>  // std::shared_ptr
#include <mutex>
#include <string>
#include <vector>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using namespace bosch::vrte::stm::pluginmanager::testing;
using namespace bosch::vrte::stm::testing;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

class CPluginManagerTest : public pluginmanager::CPluginManager
{
public:
    bool callUnLoadPlugins()
    {
        return this->unloadAll();
    }
    uint32_t callCheckVersion(const std::shared_ptr<pluginmanager::CIPlugin>& f_plugin)
    {
        return this->checkVersion(f_plugin);
    }
    void* callDlopen(const std::string& f_path)
    {
        return dlopen(f_path);
    }
    void* callDlsym(void* f_handle, const char* f_symbol)
    {
        return dlsym(f_handle, f_symbol);
    }
    size_t pluginCount() const
    {
        return m_plugins.size();
    }
    void setUnloadTimeout(std::chrono::milliseconds f_timeout)
    {
        m_unloadTimeout = f_timeout;
    }
};

constexpr uint64_t PATHSIZE = 1024;

class PluginManager_Test : public ::testing::Test
{
public:
    PluginManager_Test()
    {
#if VRTE_UNIT_TESTING
        m_pluginDir = "/opt/vrte/tests/UT/lib";
#else
        char path[PATHSIZE];
        if (getcwd(path, PATHSIZE) != path)
        {
            LOG_ERROR() << "getcwd() failed: " << strerror(errno);
        }
        m_pluginDir = path;
#endif
    }

    std::string        m_pluginDir;
    CPluginManagerTest m_plg;
};

/// <dt>Description</dt><dd>Get plugin after calling load function</dd>
/// <dt>Expected result</dt><dd>Get success</dd>
TEST_F(PluginManager_Test, Get_OK)
{
    m_plg.load(m_pluginDir);
    auto plugin = std::dynamic_pointer_cast<osm::CIOperationalStatePlugin>(
        m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so").lock());
    EXPECT_STREQ(plugin->getName().c_str(), "librb-sm-plugin-osm-dummy.so");
}

/// <dt>Description</dt><dd>Get plugin by server, type and name</dd>
/// <dt>Expected result</dt><dd>Get success</dd>
TEST_F(PluginManager_Test, Get_CorrectTypeOK)
{
    m_plg.load(m_pluginDir);
    auto weak = m_plg.get(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::stateMachine,
                          "librb-sm-plugin-osm-dummy.so");
    EXPECT_FALSE(weak.expired());
    auto plugin = std::dynamic_pointer_cast<osm::CIOperationalStatePlugin>(weak.lock());
    EXPECT_STREQ(plugin->getName().c_str(), "librb-sm-plugin-osm-dummy.so");
}

/// <dt>Description</dt><dd>Get plugin by server, name, and invalid type</dd>
/// <dt>Expected result</dt><dd>Plugin was not returned</dd>
TEST_F(PluginManager_Test, Get_WrongTypeNotOk)
{
    m_plg.load(m_pluginDir);
    auto plugin = m_plg.get(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::externalInterfaceDefault,
                            "librb-sm-plugin-osm-dummy.so");
    EXPECT_TRUE(plugin.expired());
}

/// <dt>Description</dt><dd>Try to load plugins from a not existing directory.</dd>
/// <dt>Expected result</dt><dd>Error traces generated. No plugins loaded.</dd>
TEST_F(PluginManager_Test, load_dirDoesNotExist_errorTrace)
{
    CCaptureTraces traces;
    m_plg.load("not-existing-directory");
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Unable to scan directory"));
    EXPECT_EQ(0, m_plg.pluginCount());
}

/// <dt>Description</dt><dd>Unload A plugin</dd>
/// <dt>Expected result</dt><dd>unload success</dd>
TEST_F(PluginManager_Test, UnloadAPlugin_OK)
{
    m_plg.load(m_pluginDir);
    m_plg.unload(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so");
    auto plugin = std::dynamic_pointer_cast<osm::CIOperationalStatePlugin>(
        m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so").lock());
    EXPECT_EQ(plugin, nullptr);
}

/// <dt>Description</dt><dd>Unload A plugin and reload</dd>
/// <dt>Expected result</dt><dd>reload success</dd>
TEST_F(PluginManager_Test, UnloadAPlugin_Reload_OK)
{
    m_plg.load(m_pluginDir);
    m_plg.unload(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so");
    m_plg.load(m_pluginDir);
    auto plugin = std::dynamic_pointer_cast<osm::CIOperationalStatePlugin>(
        m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so").lock());
    m_plg.load(m_pluginDir);
    EXPECT_STREQ(plugin->getName().c_str(), "librb-sm-plugin-osm-dummy.so");
}

/// <dt>Description</dt><dd>reload plugin twice without unload</dd>
/// <dt>Expected result</dt><dd>plugin is add once</dd>
TEST_F(PluginManager_Test, UnloadAPlugin_Reload_Twice_OK)
{
    m_plg.load(m_pluginDir);
    m_plg.unload(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so");
    m_plg.load(m_pluginDir);
    m_plg.load(m_pluginDir);
    auto plugins = m_plg.getAll(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::stateMachine);
    EXPECT_EQ(plugins.size(), 1);
}

// <dt>Description</dt><dd>Unload a list of plugins due to type</dd>
/// <dt>Expected result</dt><dd>Unload success</dd>
TEST_F(PluginManager_Test, UnloadAListPlugin_OK)
{
    m_plg.load(m_pluginDir);
    m_plg.unload(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::stateMachine);
    auto plugin = std::dynamic_pointer_cast<osm::CIOperationalStatePlugin>(
        m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so").lock());
    EXPECT_EQ(plugin, nullptr);
}

/// <dt>Description</dt><dd>Calling get plugin without load</dd>
/// <dt>Expected result</dt><dd>Can not get plugin</dd>
TEST_F(PluginManager_Test, GetWithoutLoad_OK)
{
    auto plugin = std::dynamic_pointer_cast<osm::CIOperationalStatePlugin>(
        m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so").lock());
    EXPECT_EQ(plugin, nullptr);
}

/// <dt>Description</dt><dd>Call get one plugin after calling unload function</dd>
/// <dt>Expected result</dt><dd>Get one plugin success</dd>
TEST_F(PluginManager_Test, GetAfterUnload_OK)
{
    m_plg.load(m_pluginDir);
    m_plg.callUnLoadPlugins();
    auto plugin = std::dynamic_pointer_cast<osm::CIOperationalStatePlugin>(
        m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so").lock());
    EXPECT_EQ(plugin, nullptr);
}

/// <dt>Description</dt><dd>Calling getAll plugins function</dd>
/// <dt>Expected result</dt><dd>Get success</dd>
TEST_F(PluginManager_Test, GetAll_OK)
{
    m_plg.load(m_pluginDir);
    auto plugins = m_plg.getAll(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::stateMachine);
    for (auto pluginWeak : plugins)
    {
        if (auto plugin = pluginWeak.lock())
        {
            EXPECT_EQ(plugin->getName(), "librb-sm-plugin-osm-dummy.so");
        }
    }
}

/// <dt>Description</dt><dd>Get all plugins after unload all plugins in pluginmanager</dd>
/// <dt>Expected result</dt><dd>Can not get plugin</dd>
TEST_F(PluginManager_Test, GetAllAfterunload_NotOK)
{
    m_plg.load(m_pluginDir);
    m_plg.callUnLoadPlugins();
    auto plugins = m_plg.getAll(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::stateMachine);
    EXPECT_TRUE(plugins.empty());
}

/// <dt>Description</dt><dd>Get all plugins of osm in case not calling load function</dd>
/// <dt>Expected result</dt><dd>Can not get plugin</dd>
TEST_F(PluginManager_Test, GetAllWithoutLoad_NotOK)
{
    auto plugins = m_plg.getAll(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::stateMachine);
    EXPECT_TRUE(plugins.empty());
}

/// <dt>Description</dt><dd>Get Plugin version to check current version of plugin server</dd>
/// <dt>Expected result</dt><dd>Get the right version of each server and plugin type</dd>
TEST_F(PluginManager_Test, checkVersion_validPlugins_OK)
{
    std::shared_ptr<CMockIPlugin> plugin = std::make_shared<CMockIPlugin>();

    EXPECT_CALL(*plugin, getType()).WillRepeatedly(Return(pluginmanager::EPluginType::stateMachine));

    EXPECT_CALL(*plugin, getServer()).WillOnce(Return(pluginmanager::EServerPlugin::osm));
    EXPECT_CALL(*plugin, getVersion()).WillOnce(Return(1));
    EXPECT_TRUE(m_plg.callCheckVersion(plugin));

    EXPECT_CALL(*plugin, getServer()).WillOnce(Return(pluginmanager::EServerPlugin::fgm));
    EXPECT_CALL(*plugin, getVersion()).WillOnce(Return(1));
    EXPECT_TRUE(m_plg.callCheckVersion(plugin));

    EXPECT_CALL(*plugin, getServer()).WillOnce(Return(pluginmanager::EServerPlugin::cm));
    EXPECT_CALL(*plugin, getVersion()).WillOnce(Return(3));
    EXPECT_TRUE(m_plg.callCheckVersion(plugin));

    EXPECT_CALL(*plugin, getType()).WillRepeatedly(Return(pluginmanager::EPluginType::externalInterfaceDefault));
    EXPECT_CALL(*plugin, getServer()).WillOnce(Return(pluginmanager::EServerPlugin::eh));
    EXPECT_CALL(*plugin, getVersion()).WillOnce(Return(1));
    EXPECT_TRUE(m_plg.callCheckVersion(plugin));
}

/// <dt>Description</dt><dd>Check version of a plugin with an invalid plugin</dd>
/// <dt>Expected result</dt><dd>Get the right version of each server and plugin type</dd>
TEST_F(PluginManager_Test, checkVersion_invalidPlugins_NotOK)
{
    // nullptr check
    EXPECT_FALSE(m_plg.callCheckVersion(nullptr));

    std::string                   pluginName{"plugin"};
    std::shared_ptr<CMockIPlugin> plugin = std::make_shared<CMockIPlugin>();
    EXPECT_CALL(*plugin, getName()).WillRepeatedly(ReturnRef(pluginName));

    // No valid server
    EXPECT_CALL(*plugin, getServer()).WillOnce(Return(static_cast<pluginmanager::EServerPlugin>(0xFF)));
    EXPECT_FALSE(m_plg.callCheckVersion(plugin));

    // No valid plugin type
    EXPECT_CALL(*plugin, getServer()).WillOnce(Return(pluginmanager::EServerPlugin::osm));
    EXPECT_CALL(*plugin, getType()).WillOnce(Return(static_cast<pluginmanager::EPluginType>(0xFF)));
    EXPECT_FALSE(m_plg.callCheckVersion(plugin));

    // Invalid version for plugin
    EXPECT_CALL(*plugin, getServer()).WillOnce(Return(pluginmanager::EServerPlugin::osm));
    EXPECT_CALL(*plugin, getType()).WillOnce(Return(pluginmanager::EPluginType::stateMachine));
    EXPECT_CALL(*plugin, getVersion()).WillRepeatedly(Return(std::numeric_limits<uint32_t>::max()));
    EXPECT_FALSE(m_plg.callCheckVersion(plugin));
}

/// <dt>Description</dt><dd>Trying to unload a plugin that does not exist.</dd>
/// <dt>Expected result</dt><dd>Error trace being generated.</dd>
TEST_F(PluginManager_Test, unload_pluginDoesNotExist_errorTrace)
{
    CCaptureTraces traces;
    m_plg.unload(pluginmanager::EServerPlugin::cm, "not-existing");
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Cannot find plugin"));
}

/// <dt>Description</dt><dd>Trying to unload a plugin that does not exist using the second unload method.</dd>
/// <dt>Expected result</dt><dd>Error trace being generated.</dd>
TEST_F(PluginManager_Test, unload2_pluginDoesNotExist_errorTrace)
{
    CCaptureTraces traces;
    m_plg.unload(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::debug);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Cannot find plugin"));
}

/// <dt>Description</dt><dd>Add a statically linked plugin with an invalid version.</dd>
/// <dt>Expected result</dt><dd>Error trace being generated.</dd>
TEST_F(PluginManager_Test, loadPluginStatic_invalidVersion_errorTrace)
{
    std::string                   pluginName{"somename"};
    std::shared_ptr<CMockIPlugin> plugin = std::make_shared<CMockIPlugin>();
    EXPECT_CALL(*plugin, getType()).WillRepeatedly(Return(pluginmanager::EPluginType::stateMachine));
    EXPECT_CALL(*plugin, getServer()).WillRepeatedly(Return(pluginmanager::EServerPlugin::eh));
    EXPECT_CALL(*plugin, getName()).WillRepeatedly(ReturnRef(pluginName));

    CCaptureTraces traces;
    m_plg.loadPluginStatic(plugin);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Plugin version mismatch. Ignoring plugin"));
    EXPECT_FALSE(m_plg.get(pluginmanager::EServerPlugin::eh, pluginName).lock());
}

/// <dt>Description</dt><dd>Add a statically linked plugin with an invalid version.</dd>
/// <dt>Expected result</dt><dd>Error trace being generated.</dd>
TEST_F(PluginManager_Test, loadPluginStatic_nullptr_errorTrace)
{
    CCaptureTraces traces;
    m_plg.loadPluginStatic(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Nullptr plugin"));
    EXPECT_EQ(m_plg.pluginCount(), 0);
}

/// <dt>Description</dt><dd>Add a statically linked plugin.</dd>
/// <dt>Expected result</dt><dd>Plugin can be retrieved afterwards.</dd>
TEST_F(PluginManager_Test, loadPluginStatic_validVersion_pluginAdded)
{
    std::string                   pluginName{"somePlugin"};
    std::shared_ptr<CMockIPlugin> plugin = std::make_shared<CMockIPlugin>();
    EXPECT_CALL(*plugin, getType()).WillRepeatedly(Return(pluginmanager::EPluginType::stateMachine));
    EXPECT_CALL(*plugin, getServer()).WillRepeatedly(Return(pluginmanager::EServerPlugin::osm));
    EXPECT_CALL(*plugin, getVersion()).WillRepeatedly(Return(1));
    EXPECT_CALL(*plugin, getName()).WillRepeatedly(ReturnRef(pluginName));

    m_plg.loadPluginStatic(plugin);

    EXPECT_TRUE(m_plg.get(pluginmanager::EServerPlugin::osm, pluginName).lock());
}

/// <dt>Description</dt><dd>Call dlopen on a not existing plugin.</dd>
/// <dt>Expected result</dt><dd>Error trace generated.</dd>
TEST_F(PluginManager_Test, dlopen_notExisting_errorTrace)
{
    std::string    notExistingPath{"this/does/not/exist.so"};
    CCaptureTraces traces;
    EXPECT_EQ(nullptr, m_plg.callDlopen(notExistingPath));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "dlopen(\"" + notExistingPath + "\") failed:"));
}

/// <dt>Description</dt><dd>Call dlsym with an invalid symbol name.</dd>
/// <dt>Expected result</dt><dd>Error trace generated.</dd>
TEST_F(PluginManager_Test, dlsym_invalidInvalidSymbol_errorTrace)
{
    CCaptureTraces traces;
    void*          handle = m_plg.callDlopen(m_pluginDir + "/librb-sm-plugin-osm-dummy.so");
    EXPECT_EQ(nullptr, m_plg.callDlsym(handle, "some symbol"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Cannot load symbol"));
}

/// <dt>Description</dt><dd>Call dlsym without a handle.</dd>
/// <dt>Expected result</dt><dd>Error trace generated.</dd>
TEST_F(PluginManager_Test, dlsym_noHandle_errorTrace)
{
    CCaptureTraces traces;
    EXPECT_EQ(nullptr, m_plg.callDlsym(nullptr, "some symbol"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "No handle provided to dlsym()"));
}

/// <dt>Description</dt><dd>Receive a string-data event from the plugin.</dd>
/// <dt>Expected result</dt><dd>The string should be a deep copy.</dd>
TEST_F(PluginManager_Test, acceptEventCallback_eventDataFromPlugin_dataIsDeepCopy)
{
    m_plg.load(m_pluginDir);

    auto plugin = std::dynamic_pointer_cast<osm::CIOperationalStatePlugin>(
        (m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so")).lock());

    eh::testing::CMockEventHandler              eh;
    osm::testing::CMockIOperationalStateManager osm;
    ecucfg::testing::CMockConfigManager         ecucfg;
    plugin->create(eh, osm, ecucfg);

    EXPECT_CALL(osm, acceptEvent(42, "42")).Times(1);

    // Trigger plugin to send us an event with string data.
    plugin->acceptEvent(1234);
}

/// <dt>Description</dt><dd>Register a valid callback before loading plugins.</dd>
/// <dt>Expected result</dt><dd>Callback for the plugin that has been loaded is called.</dd>
TEST_F(PluginManager_Test, registerCallback_knownPlugin_callbackCalled)
{
    bool callbackcalled{false};

    m_plg.registerCallback(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so",
                           [&](std::weak_ptr<pluginmanager::CIPlugin> plugin) {
                               EXPECT_FALSE(plugin.expired());
                               callbackcalled = true;
                           });

    m_plg.load(m_pluginDir);

    EXPECT_TRUE(callbackcalled);
}

/// <dt>Description</dt><dd>Register a callback for a not existing plugin before loading plugins.</dd>
/// <dt>Expected result</dt><dd>Callback for the plugin that has been loaded is not called.</dd>
TEST_F(PluginManager_Test, registerCallback_unknownPluginName_callbackNotCalled)
{
    bool callbackcalled{false};

    m_plg.registerCallback(pluginmanager::EServerPlugin::osm, "some name",
                           [&](std::weak_ptr<pluginmanager::CIPlugin> /*plugin*/) { callbackcalled = true; });

    m_plg.load(m_pluginDir);

    EXPECT_FALSE(callbackcalled);
}

/// <dt>Description</dt><dd>Register a callback for a not existing plugin before loading plugins.</dd>
/// <dt>Expected result</dt><dd>Callback for the plugin that has been loaded is not called.</dd>
TEST_F(PluginManager_Test, registerCallback_unknownPluginServer_callbackNotCalled)
{
    bool callbackcalled{false};

    m_plg.registerCallback(pluginmanager::EServerPlugin::cm, "some name",
                           [&](std::weak_ptr<pluginmanager::CIPlugin> /*plugin*/) { callbackcalled = true; });

    m_plg.load(m_pluginDir);

    EXPECT_FALSE(callbackcalled);
}

/// <dt>Description</dt><dd>Register an invalid callback before loading plugins.</dd>
/// <dt>Expected result</dt><dd>An error trace is beeing generated.</dd>
TEST_F(PluginManager_Test, registerCallback_invalidCallback_errorTrace)
{
    m_plg.registerCallback(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so", nullptr);

    CCaptureTraces traces;
    m_plg.load(m_pluginDir);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "callback invalid"));
}

/// <dt>Description</dt><dd>Try to unload a plugin while still holding a reference to it.</dd>
/// <dt>Expected result</dt><dd>Unload fails.</dd>
TEST_F(PluginManager_Test, unloadPlugin_sharedPtrCopy_failure)
{
    m_plg.load(m_pluginDir);

    // Create a shared_ptr
    auto plugin = m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so").lock();

    // Update unload timeout in order to speed up test.
    m_plg.setUnloadTimeout(std::chrono::milliseconds(50));

    // Unload
    EXPECT_FALSE(m_plg.unload(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so"));
}

/// <dt>Description</dt><dd>Try to unload all plugins while still holding a reference to it.</dd>
/// <dt>Expected result</dt><dd>Unload fails.</dd>
TEST_F(PluginManager_Test, unloadAll_sharedPtrCopy_failure)
{
    m_plg.load(m_pluginDir);

    // Create a shared_ptr
    auto plugin = m_plg.get(pluginmanager::EServerPlugin::osm, "librb-sm-plugin-osm-dummy.so").lock();

    // Update unload timeout in order to speed up test.
    m_plg.setUnloadTimeout(std::chrono::milliseconds(50));

    // Unload
    EXPECT_FALSE(m_plg.callUnLoadPlugins());
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
