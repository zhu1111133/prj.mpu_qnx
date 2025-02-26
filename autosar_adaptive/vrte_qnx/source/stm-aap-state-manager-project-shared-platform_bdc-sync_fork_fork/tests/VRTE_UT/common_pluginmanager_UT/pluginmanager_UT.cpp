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
/// @file      tests/VRTE_UT/common_pluginmanager_UT/pluginmanager_UT.cpp
/// @brief     Unittest of PluginManager Class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/mock_logging.hpp"
#include "mock_dirent.hpp"
#include "mock_dlfcn.hpp"
#include "std/mock_this_thread.hpp"

#include <thread>

#define dlerror Mock_dlerror
#define dlopen Mock_dlopen
#define dlsym Mock_dlsym
#define dlclose Mock_dlclose
#define opendir Mock_opendir
#define readdir Mock_readdir
#define closedir Mock_closedir
#define this_thread Mock_this_threadDelegate
#define private public
#define protected public
#include "bosch/vrte/stm/pluginmanager/pluginmanager.cpp"
#undef protected
#undef private
#undef this_thread
#undef opendir
#undef readdir
#undef closedir
#undef dlopen
#undef dlsym
#undef dlclose
#undef dlerror

using namespace bosch::vrte::stm;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::StrEq;

struct DummyPlugin : public pluginmanager::CIPlugin
{
    DummyPlugin(uint32_t version = 1)
        : m_version(version)
    {
    }

    uint32_t getVersion() const override
    {
        return m_version;
    }
    const char* getName() const override
    {
        return m_name.c_str();
    }
    pluginmanager::EPluginType getType() const override
    {
        return m_type;
    }
    pluginmanager::EServerPlugin getServer() const override
    {
        return m_server;
    }

    uint32_t                     m_version;
    String                       m_name{"some-plugin"};
    pluginmanager::EPluginType   m_type   = pluginmanager::EPluginType::stateMachine;
    pluginmanager::EServerPlugin m_server = pluginmanager::EServerPlugin::fgm;
};

pluginmanager::CIPlugin* plugin_init_mock()
{
    return new (std::nothrow) DummyPlugin();
}

pluginmanager::CIPlugin* plugin_init_mock_nullptr()
{
    return nullptr;
}

pluginmanager::CIPlugin* plugin_init_mock_invalid_version()
{
    return new (std::nothrow) DummyPlugin(0);
}

class CPluginManager_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _))
            .Times(AnyNumber());  //.WillRepeatedly(Invoke([](CLogger::Context, CLogger::LogLevel, const String&
                                  // message) { std::cout << message << std::endl; }));
        EXPECT_CALL(*std::g_mockthis_thread, sleep_for(_)).Times(AnyNumber());
    }

    void loadTwoPlugins(pluginmanager::CPluginManager& f_plugins)
    {
        Mock_direntStruct direntFoo(("lib" + String(pluginmanager::PLUGIN_STM_SIGNATURE) + "foo.so").c_str());
        Mock_direntStruct direntBar(("lib" + String(pluginmanager::PLUGIN_STM_SIGNATURE) + "bar.so").c_str());

        EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(m_dummydir));
        EXPECT_CALL(*g_mockdirent, closedir(_)).WillOnce(Return(1));
        EXPECT_CALL(*g_mockdirent, readdir(_))
            .WillOnce(Return(&direntFoo.dirent))
            .WillOnce(Return(&direntBar.dirent))
            .WillOnce(Return(nullptr));

        char dummyHandle;
        EXPECT_CALL(*g_mockdlfcn, dlopen(_, _)).WillRepeatedly(Return(&dummyHandle));
        EXPECT_CALL(*g_mockdlfcn, dlclose(&dummyHandle)).WillRepeatedly(Return(0));
        EXPECT_CALL(*g_mockdlfcn, dlsym(&dummyHandle, StrEq("plugin_init")))
            .WillOnce(Return(reinterpret_cast<void*>(&plugin_init_mock)))
            .WillOnce(Return(reinterpret_cast<void*>(&plugin_init_mock)));
        EXPECT_CALL(*g_mockdlfcn, dlerror()).WillRepeatedly(Return(nullptr));

        f_plugins.load(String("some-path"));
    }

    char m_dummyobj;
    DIR* m_dummydir = reinterpret_cast<DIR*>(
        &m_dummyobj);  // The content of dummydir is not important. We will only pass its address as a token
};

TEST_F(CPluginManager_Test, loadTwoPlugins)
{
    pluginmanager::CPluginManager plugins;
    loadTwoPlugins(plugins);
}

TEST_F(CPluginManager_Test, load_dlopen_fails)
{
    pluginmanager::CPluginManager plugins;

    Mock_direntStruct direntFoo(("lib" + String(pluginmanager::PLUGIN_STM_SIGNATURE) + "foo.so").c_str());

    EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(m_dummydir));
    EXPECT_CALL(*g_mockdirent, closedir(_)).WillOnce(Return(1));
    EXPECT_CALL(*g_mockdirent, readdir(_)).WillOnce(Return(&direntFoo.dirent)).WillOnce(Return(nullptr));

    char dlerror_str[] = "dlopen failed";
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(dlerror_str));
    EXPECT_CALL(*g_mockdlfcn, dlopen(_, _)).WillOnce(Return(nullptr));

    plugins.load(String("some-path"));
}

TEST_F(CPluginManager_Test, load_dlsym_fails)
{
    pluginmanager::CPluginManager plugins;

    Mock_direntStruct direntFoo(("lib" + String(pluginmanager::PLUGIN_STM_SIGNATURE) + "foo.so").c_str());

    EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(m_dummydir));
    EXPECT_CALL(*g_mockdirent, closedir(_)).WillOnce(Return(1));
    EXPECT_CALL(*g_mockdirent, readdir(_)).WillOnce(Return(&direntFoo.dirent)).WillOnce(Return(nullptr));

    char dlerror_str[] = "dlsym failed";
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(nullptr)).WillOnce(Return(dlerror_str));

    char dummyHandle;
    EXPECT_CALL(*g_mockdlfcn, dlopen(_, _)).WillOnce(Return(&dummyHandle));
    EXPECT_CALL(*g_mockdlfcn, dlclose(&dummyHandle)).WillOnce(Return(0));

    EXPECT_CALL(*g_mockdlfcn, dlsym(&dummyHandle, StrEq("plugin_init"))).WillOnce(Return(nullptr));

    plugins.load(String("some-path"));
}

TEST_F(CPluginManager_Test, load_pluginInit_returns_nullptr)
{
    pluginmanager::CPluginManager plugins;

    Mock_direntStruct direntFoo(("lib" + String(pluginmanager::PLUGIN_STM_SIGNATURE) + "foo.so").c_str());

    EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(m_dummydir));
    EXPECT_CALL(*g_mockdirent, closedir(_)).WillOnce(Return(1));
    EXPECT_CALL(*g_mockdirent, readdir(_)).WillOnce(Return(&direntFoo.dirent)).WillOnce(Return(nullptr));

    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(nullptr)).WillOnce(Return(nullptr));

    char dummyHandle;
    EXPECT_CALL(*g_mockdlfcn, dlopen(_, _)).WillOnce(Return(&dummyHandle));
    EXPECT_CALL(*g_mockdlfcn, dlclose(&dummyHandle)).WillOnce(Return(0));

    EXPECT_CALL(*g_mockdlfcn, dlsym(&dummyHandle, StrEq("plugin_init")))
        .WillOnce(Return(reinterpret_cast<void*>(&plugin_init_mock_nullptr)));

    plugins.load(String("some-path"));
}

TEST_F(CPluginManager_Test, load_pluginInit_invalidVersion)
{
    pluginmanager::CPluginManager plugins;

    Mock_direntStruct direntFoo(("lib" + String(pluginmanager::PLUGIN_STM_SIGNATURE) + "foo.so").c_str());

    EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(m_dummydir));
    EXPECT_CALL(*g_mockdirent, closedir(_)).WillOnce(Return(1));
    EXPECT_CALL(*g_mockdirent, readdir(_)).WillOnce(Return(&direntFoo.dirent)).WillOnce(Return(nullptr));

    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(nullptr)).WillOnce(Return(nullptr));

    char dummyHandle;
    EXPECT_CALL(*g_mockdlfcn, dlopen(_, _)).WillOnce(Return(&dummyHandle));
    EXPECT_CALL(*g_mockdlfcn, dlclose(&dummyHandle)).WillOnce(Return(0));

    EXPECT_CALL(*g_mockdlfcn, dlsym(&dummyHandle, StrEq("plugin_init")))
        .WillOnce(Return(reinterpret_cast<void*>(&plugin_init_mock_invalid_version)));

    plugins.load(String("some-path"));
}

TEST_F(CPluginManager_Test, load_pluginInit_pluginAlreadyLoaded)
{
    pluginmanager::CPluginManager plugins;

    Mock_direntStruct direntFoo(("lib" + String(pluginmanager::PLUGIN_STM_SIGNATURE) + "foo.so").c_str());

    EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(m_dummydir));
    EXPECT_CALL(*g_mockdirent, closedir(_)).WillOnce(Return(1));
    EXPECT_CALL(*g_mockdirent, readdir(_))
        .WillOnce(Return(&direntFoo.dirent))
        .WillOnce(Return(&direntFoo.dirent))
        .WillOnce(Return(nullptr));

    char dummyHandle;
    EXPECT_CALL(*g_mockdlfcn, dlopen(_, _)).WillOnce(Return(&dummyHandle));
    EXPECT_CALL(*g_mockdlfcn, dlclose(&dummyHandle)).WillOnce(Return(0));
    EXPECT_CALL(*g_mockdlfcn, dlsym(&dummyHandle, StrEq("plugin_init")))
        .WillOnce(Return(reinterpret_cast<void*>(&plugin_init_mock)));
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillRepeatedly(Return(nullptr));

    plugins.load(String("some-path"));
}

TEST_F(CPluginManager_Test, loadPlugins_opendir_failed)
{
    pluginmanager::CPluginManager plugins;

    EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(nullptr));

    plugins.listPlugins(String("some-path"));
}

TEST_F(CPluginManager_Test, loadPlugins_closedir_failed)
{
    pluginmanager::CPluginManager plugins;

    EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(m_dummydir));
    EXPECT_CALL(*g_mockdirent, closedir(_)).WillOnce(Return(-1));
    EXPECT_CALL(*g_mockdirent, readdir(_)).WillOnce(Return(nullptr));

    plugins.listPlugins(String("some-path"));
}

TEST_F(CPluginManager_Test, loadPlugins_filename_does_not_match)
{
    pluginmanager::CPluginManager plugins;

    Mock_direntStruct direntFoo("libfoo.so");

    EXPECT_CALL(*g_mockdirent, opendir(StrEq("some-path"))).WillOnce(Return(m_dummydir));
    EXPECT_CALL(*g_mockdirent, closedir(_)).WillOnce(Return(-1));
    EXPECT_CALL(*g_mockdirent, readdir(_)).WillOnce(Return(&direntFoo.dirent)).WillOnce(Return(nullptr));

    plugins.listPlugins(String("some-path"));
}

TEST_F(CPluginManager_Test, get)
{
    // get before any plugins were loaded-
    pluginmanager::CPluginManager plugins;
    EXPECT_FALSE(plugins.get(pluginmanager::EServerPlugin::fgm, String("some-plugin")).lock());
    EXPECT_FALSE(
        plugins.get(pluginmanager::EServerPlugin::fgm, pluginmanager::EPluginType::stateMachine, String("some-plugin"))
            .lock());

    // Load plugins
    loadTwoPlugins(plugins);

    EXPECT_TRUE(plugins.get(pluginmanager::EServerPlugin::fgm, String("some-plugin")).lock());
    EXPECT_TRUE(
        plugins.get(pluginmanager::EServerPlugin::fgm, pluginmanager::EPluginType::stateMachine, String("some-plugin"))
            .lock());
    EXPECT_FALSE(plugins.get(pluginmanager::EServerPlugin::eh, String("some-plugin")).lock());
    EXPECT_FALSE(
        plugins.get(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::stateMachine, String("some-plugin"))
            .lock());
    EXPECT_FALSE(plugins
                     .get(pluginmanager::EServerPlugin::fgm, pluginmanager::EPluginType::externalInterfaceConfig,
                          String("some-plugin"))
                     .lock());
    EXPECT_FALSE(
        plugins.get(pluginmanager::EServerPlugin::fgm, pluginmanager::EPluginType::stateMachine, String("unknown-name"))
            .lock());
    EXPECT_FALSE(plugins.get(pluginmanager::EServerPlugin::fgm, String("unknown-name")).lock());

    EXPECT_EQ(2U, plugins.getAll(pluginmanager::EServerPlugin::fgm, pluginmanager::EPluginType::stateMachine).size());
    EXPECT_EQ(0U, plugins.getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::stateMachine).size());
}

TEST_F(CPluginManager_Test, unload1)
{
    pluginmanager::CPluginManager plugins;
    loadTwoPlugins(plugins);

    EXPECT_FALSE(plugins.unload(pluginmanager::EServerPlugin::eh, String("some-plugin")));
    EXPECT_TRUE(plugins.unload(pluginmanager::EServerPlugin::fgm, String("some-plugin")));
}

TEST_F(CPluginManager_Test, unload2)
{
    pluginmanager::CPluginManager plugins;
    loadTwoPlugins(plugins);

    EXPECT_FALSE(plugins.unload(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::stateMachine));
    EXPECT_TRUE(plugins.unload(pluginmanager::EServerPlugin::fgm, pluginmanager::EPluginType::stateMachine));
}

TEST_F(CPluginManager_Test, loadPluginStatic)
{
    pluginmanager::CPluginManager plugins;

    plugins.loadPluginStatic(std::make_shared<DummyPlugin>());

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Nullptr plugin")));
    plugins.loadPluginStatic(nullptr);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Plugin version mismatch. Ignoring plugin")));
    plugins.loadPluginStatic(std::make_shared<DummyPlugin>(0));
}

TEST_F(CPluginManager_Test, unload_sharedPtrStillInUse)
{
    pluginmanager::CPluginManager plugins;
    loadTwoPlugins(plugins);

    auto plugin = plugins.get(pluginmanager::EServerPlugin::fgm, String("some-plugin")).lock();

    plugins.m_unloadTimeout = std::chrono::milliseconds(100);
    plugins.unloadAll();

    plugins.unload(pluginmanager::EServerPlugin::fgm, String("some-plugin"));
}

TEST_F(CPluginManager_Test, dlsym_noHandle)
{
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("No handle provided to dlsym()")));

    pluginmanager::plugin_init_func pluginInitFunc;
    EXPECT_FALSE(
        pluginmanager::CPluginManager::dlSym(nullptr, "plugin_init", reinterpret_cast<void**>(&pluginInitFunc)));
}

TEST_F(CPluginManager_Test, dlclose_fails)
{
    char dummyHandle;
    char dlerror_str[] = "just no";

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("dlclose() for \"some-file\" failed")));
    EXPECT_CALL(*g_mockdlfcn, dlclose(&dummyHandle)).WillOnce(Return(1));
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(dlerror_str));

    pluginmanager::CPluginManager::dlClose(static_cast<void*>(&dummyHandle), String("some-file"));
}

TEST_F(CPluginManager_Test, dlclose_nullptr_input)
{
    pluginmanager::CPluginManager::dlClose(nullptr, String("some-file"));
}

TEST_F(CPluginManager_Test, dlclose_fails_with_no_error)
{
    char dummyHandle;
    char dlerror_str[] = "just no";

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("dlclose() for \"some-file\" failed")));
    EXPECT_CALL(*g_mockdlfcn, dlclose(&dummyHandle)).WillOnce(Return(1));
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(nullptr));

    pluginmanager::CPluginManager::dlClose(static_cast<void*>(&dummyHandle), String("some-file"));
}

TEST_F(CPluginManager_Test, checkVersion)
{
    pluginmanager::CPluginManager plugins;

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Nullptr plugin")));
    plugins.checkVersion(nullptr);

    auto plugin      = std::make_shared<DummyPlugin>();
    plugin->m_server = pluginmanager::EServerPlugin::max;
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("No valid server configured for plugin")));
    plugins.checkVersion(plugin);

    plugin->m_server = pluginmanager::EServerPlugin::fgm;
    plugin->m_type   = pluginmanager::EPluginType::max;
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("No valid plugin type configured for plugin")));
    plugins.checkVersion(plugin);
}

TEST_F(CPluginManager_Test, informCallbacks)
{
    pluginmanager::CPluginManager plugins;

    bool callbackCalled{false};
    plugins.registerCallback(pluginmanager::EServerPlugin::fgm, String("some-plugin"),
                             [&callbackCalled](std::weak_ptr<pluginmanager::CIPlugin>) { callbackCalled = true; });

    plugins.informCallbacks(std::make_shared<DummyPlugin>());
    EXPECT_TRUE(callbackCalled);

    // Name not found
    auto plugin    = std::make_shared<DummyPlugin>();
    plugin->m_name = "other";
    callbackCalled = false;
    plugins.informCallbacks(plugin);
    EXPECT_FALSE(callbackCalled);

    // Callback invalid
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("callback invalid")));
    plugins.m_callbacks[pluginmanager::EServerPlugin::fgm][String("some-plugin")] = nullptr;
    plugins.informCallbacks(std::make_shared<DummyPlugin>());
}

TEST_F(CPluginManager_Test, dlSym__init_function_pointer_is_not_null__success)
{
    pluginmanager::CPluginManager   plugins;
    pluginmanager::plugin_init_func pluginInitFunc;
    char                            dummyHandle;

    EXPECT_CALL(*g_mockdlfcn, dlsym(&dummyHandle, StrEq("plugin_init")))
        .WillOnce(Return(reinterpret_cast<void*>(&plugin_init_mock)));
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillRepeatedly(Return(nullptr));

    EXPECT_TRUE(plugins.dlSym(&dummyHandle, "plugin_init", reinterpret_cast<void**>(&pluginInitFunc)));
}

TEST_F(CPluginManager_Test, dlSym__init_function_pointer_is_null__failure)
{
    pluginmanager::CPluginManager plugins;
    char                          dummyHandle;

    EXPECT_CALL(*g_mockdlfcn, dlsym(&dummyHandle, StrEq("plugin_init"))).Times(0);
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(nullptr));

    EXPECT_FALSE(plugins.dlSym(&dummyHandle, "plugin_init", nullptr));
}

TEST_F(CPluginManager_Test, dlsym__init_function_pointer_is_null__failure)
{
    pluginmanager::CPluginManager plugins;
    char                          dummyHandle;

    EXPECT_CALL(*g_mockdlfcn, dlsym(&dummyHandle, StrEq("plugin_init"))).Times(0);
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(nullptr));

    EXPECT_FALSE(plugins.dlSym(&dummyHandle, "plugin_init", nullptr));
}

TEST_F(CPluginManager_Test, dlOpen__dlerror_returns_error__log_with_error)
{
    pluginmanager::CPluginManager plugins;

    char dlerror_str[] = "dlopen failed";
    EXPECT_CALL(*g_mockdlfcn, dlopen(_, _)).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(dlerror_str));

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("dlopen failed")));

    EXPECT_FALSE(plugins.dlOpen("some-path"));
}

TEST_F(CPluginManager_Test, dlOpen__dlerror_returns_nullptr__log_without_error)
{
    pluginmanager::CPluginManager plugins;

    EXPECT_CALL(*g_mockdlfcn, dlopen(_, _)).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_mockdlfcn, dlerror()).WillOnce(Return(nullptr));

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("no-error")));

    EXPECT_FALSE(plugins.dlOpen("some-path"));
}
