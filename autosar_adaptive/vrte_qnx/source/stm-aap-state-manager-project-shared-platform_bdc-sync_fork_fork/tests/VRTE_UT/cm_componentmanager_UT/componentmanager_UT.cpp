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
/// @file      tests/VRTE_UT/cm_componentmanager_UT/componentmanager_UT.cpp
/// @brief     Unit tests for STM class cm::CComponentManager
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CComponentManager class.</ts_dd>

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/cm/componentmanager.hpp"
#include "bosch/vrte/stm/cm/mock_componentplugin.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_tracing.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_iplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::testing;
using namespace bosch::vrte::stm::cm::testing;
using namespace bosch::vrte::stm::pluginmanager::testing;

class ComponentManager_Test : public ::testing::Test
{
public:
    ComponentManager_Test()
        : m_component01Name("Component01")
        , m_component02Name("Component02")
    {
    }

    void SetUp() override
    {
        EXPECT_CALL(m_plugins, getAll(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::stateMachine))
            .WillRepeatedly(::testing::Return(
                Vector<std::weak_ptr<pluginmanager::CIPlugin>>{m_plugin01, m_plugin02, m_plugin03, m_pluginNull}));

        EXPECT_CALL(m_plugins, get(pluginmanager::EServerPlugin::cm, String("Component01")))
            .WillRepeatedly(Return(std::weak_ptr<pluginmanager::CIPlugin>{m_plugin01}));
        EXPECT_CALL(m_plugins, get(pluginmanager::EServerPlugin::cm, String("Component02")))
            .WillRepeatedly(Return(std::weak_ptr<pluginmanager::CIPlugin>{m_plugin02}));
        EXPECT_CALL(m_plugins, get(pluginmanager::EServerPlugin::cm, String("default")))
            .WillRepeatedly(Return(m_pluginNull));
        EXPECT_CALL(m_plugins, registerCallback(pluginmanager::EServerPlugin::cm, String("Component01"), _))
            .Times(AnyNumber());
        EXPECT_CALL(m_plugins, registerCallback(pluginmanager::EServerPlugin::cm, String("Component02"), _))
            .Times(AnyNumber());

        EXPECT_CALL(*m_plugin01, getName()).WillRepeatedly(ReturnRef(m_component01Name));
        EXPECT_CALL(*m_plugin02, getName()).WillRepeatedly(ReturnRef(m_component02Name));
        EXPECT_CALL(*m_plugin01, setEventHandler(_)).Times(::testing::AtMost(1));
        EXPECT_CALL(*m_plugin02, setEventHandler(_)).Times(::testing::AtMost(1));
    }

protected:
    eh::CIEventHandlerMockDelegate        m_eh;
    CMockIPluginManager                   m_plugins;
    std::shared_ptr<CMockComponentPlugin> m_plugin01 = std::make_shared<CMockComponentPlugin>();
    std::shared_ptr<CMockComponentPlugin> m_plugin02 = std::make_shared<CMockComponentPlugin>();
    std::shared_ptr<CMockIPlugin>         m_plugin03 = std::make_shared<CMockIPlugin>();
    std::weak_ptr<CMockComponentPlugin>   m_pluginNull;
    String                                m_component01Name;
    String                                m_component02Name;
};

struct CComponentManagerTest : public cm::CComponentManager
{
    CComponentManagerTest(eh::CIEventHandler&             f_eh,
                          pluginmanager::CIPluginManager& f_plugins,
                          const String&                   f_subsystemName)
        : CComponentManager(f_eh, f_plugins, f_subsystemName)
    {
    }

    std::shared_ptr<cm::CComponent> const getComponent(cm::connection_t f_id)
    {
        std::lock_guard<std::mutex> lock(m_componentsMutex);
        auto                        it = m_components.find(f_id);
        if (it == m_components.end())
        {
            return nullptr;
        }
        return (*it).second;
    }

    void doHandleEvent(uint64_t f_event, const String& f_data)
    {
        handleEvent(f_event, f_data);
    }

    /// @brief Get number of registered components.
    ///
    /// @return |components|
    size_t componentCount()
    {
        return m_components.size();
    }
};

/// <dt>Description</dt><dd>Call run and send an event into queue.</dd>
/// <dt>Expected result</dt><dd>Event is forwarded to handleEvent method.</dd>
TEST_F(ComponentManager_Test, runAndForwardEvent_init_noProblems)
{
    struct CComponentManagerTestWithOverriddenHandleEvent : public CComponentManagerTest
    {
        CComponentManagerTestWithOverriddenHandleEvent(eh::CIEventHandler&             f_eh,
                                                       pluginmanager::CIPluginManager& f_pluginmanager,
                                                       bool&                           f_done)
            : CComponentManagerTest(f_eh, f_pluginmanager, "CM")
            , done(f_done)
        {
        }

        void handleEvent(uint64_t f_event, const String& f_data) override
        {
            event     = f_event;
            eventData = f_data;
            done      = true;
            cond.notify_one();
        }

        uint64_t                event{0};
        String                  eventData;
        std::mutex              mutex;
        std::condition_variable cond;
        bool&                   done;
    };

    bool                                           done{false};
    CComponentManagerTestWithOverriddenHandleEvent cm(m_eh, m_plugins, done);
    cm.run();
    cm.acceptEvent(42, "");

    std::unique_lock<std::mutex> lock(cm.mutex);
    EXPECT_TRUE(cm.cond.wait_for(lock, std::chrono::seconds(1), [&done] { return done; }));
    EXPECT_EQ(42, cm.event);
}

/// <dt>Description</dt><dd>Check that a call to onStateChanged leads to registered components.</dd>
/// <dt>Expected result</dt><dd>Components have registered and the all-components-registered event is sent.</dd>
TEST_F(ComponentManager_Test, onStateChanged_init_componentRegistered)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_EQ(cm.componentCount(), 0);

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin02, registerComponent(_)).Times(1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_EQ(cm.componentCount(), 1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_REJECTED,
                     JoinStrings({"Component02", "kInit", "2"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_EQ(cm.componentCount(), 2);

    EXPECT_CALL(*m_plugin01, unregisterComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin02, unregisterComponent(_)).Times(1);
}

/// <dt>Description</dt><dd>Check that a second call to onStateChanged for the same component only updates its
/// status and does not lead to a second component beeing registered.</dd>
/// <dt>Expected result</dt><dd>Components have registered and the all-components-registered event is sent.</dd>
TEST_F(ComponentManager_Test, onStateChanged_twice_onlyOneComponentRegistered)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_EQ(cm.componentCount(), 0);

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_EQ(cm.componentCount(), 1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kOn", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_EQ(cm.componentCount(), 1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_REJECTED,
                     JoinStrings({"Component01", "kOn", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_EQ(cm.componentCount(), 1);

    EXPECT_CALL(*m_plugin01, unregisterComponent(_)).Times(1);
}

/// <dt>Description</dt><dd>Check that onStateChanged for a component without a matching plugin fails.</dd>
/// <dt>Expected result</dt><dd>Component not registered and error trace generated.</dd>
TEST_F(ComponentManager_Test, onStateChanged_noPlugin_noComponentAndErrorTrace)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_EQ(cm.componentCount(), 0);
    EXPECT_CALL(m_plugins, get(pluginmanager::EServerPlugin::cm, String("ComponentInvalid")))
        .WillRepeatedly(Return(m_pluginNull));

    CCaptureTraces traces;
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"ComponentInvalid", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_EQ(cm.componentCount(), 0);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "No plugin found"));
}

/// <dt>Description</dt><dd>Check that a call to onComponentDisconnected leads to a component not being registered
/// anymore.</dd> <dt>Expected result</dt><dd>Component not registered anymore.</dd>
TEST_F(ComponentManager_Test, onComponentDisconnected_componentRegistered_componentUnregistered)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(1);
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_EQ(cm.componentCount(), 1);

    EXPECT_CALL(*m_plugin01, unregisterComponent(_)).Times(1);
    cm.doHandleEvent(EV_EH_COMPONENT_DISCONNECTED, "1");
    EXPECT_EQ(cm.componentCount(), 0);
}

/// <dt>Description</dt><dd>Check that a call to onComponentDisconnected without a registered or an invalid connection
/// ID will result in no effect.</dd> <dt>Expected result</dt><dd>Nothing happening.</dd>
TEST_F(ComponentManager_Test, onComponentDisconnected_noComponentRegistered_noEffect)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");
    cm.doHandleEvent(EV_EH_COMPONENT_DISCONNECTED, "42");
    EXPECT_EQ(cm.componentCount(), 0);
}

/// <dt>Description</dt><dd>Call handleEvent on an event created by the CM plugins.</dd>
/// <dt>Expected result</dt><dd>The event is forwarded to all plugins and to the EH.</dd>
TEST_F(ComponentManager_Test, handleEvent_eventFromPlugins_eventForwarderToPluginsAndEH)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin02, registerComponent(_)).Times(1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component02", "kInit", "2"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    uint64_t event = EV_VERSION | EV_CM | (1ull << EV_OFFS_STATEMACHINE) | 42ull;

    EXPECT_CALL(*m_plugin01, acceptEvent(event, String(""))).Times(1);
    EXPECT_CALL(*m_plugin02, acceptEvent(event, String(""))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(event, String(""))).Times(1);

    cm.doHandleEvent(event, "");

    EXPECT_CALL(*m_plugin01, unregisterComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin02, unregisterComponent(_)).Times(1);
}

/// <dt>Description</dt><dd>Call handleEvent on an event created by the OSM.</dd>
/// <dt>Expected result</dt><dd>The event is forwarded to all plugins.</dd>
TEST_F(ComponentManager_Test, handleEvent_externalEvent_eventForwarderToPlugins)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin02, registerComponent(_)).Times(1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component02", "kInit", "2"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    uint64_t event = EV_VERSION | EV_OSM | 0 | 42ull;

    EXPECT_CALL(*m_plugin01, acceptEvent(event, String(""))).Times(1);
    EXPECT_CALL(*m_plugin02, acceptEvent(event, String(""))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(event, String(""))).Times(0);

    cm.doHandleEvent(event, "");

    EXPECT_CALL(*m_plugin01, unregisterComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin02, unregisterComponent(_)).Times(1);
}

/// <dt>Description</dt><dd>Call getComponentDebugInfos.</dd>
/// <dt>Expected result</dt><dd>Both registered components are correctly represented in the debug infos.</dd>
TEST_F(ComponentManager_Test, getComponentDebugInfos_componentsRegistered_infoContainsCorrectNames)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin02, registerComponent(_)).Times(1);

    EXPECT_CALL(*m_plugin01, unregisterComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin02, unregisterComponent(_)).Times(1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"Component01", "kOn"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1);
    cm.getComponent(1)->requestState("kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));
    EXPECT_CALL(*m_plugin01, requestCallback(_, String("kOn"), EStdReturnType::OK)).Times(1);
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kOn", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component02", "kInit", "2"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"Component02", "kOn"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1);
    cm.getComponent(2)->requestState("kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));
    EXPECT_CALL(*m_plugin02, requestCallback(_, String("kOn"), EStdReturnType::OK)).Times(1);
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component02", "kOn", "2"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    auto infos = cm.getComponentDebugInfos();

    EXPECT_EQ(infos.size(), 2);

    EXPECT_STREQ(infos[0].name.c_str(), "Component01");
    EXPECT_STREQ(infos[0].state.c_str(), "kOn");
    EXPECT_STREQ(infos[0].plugin.c_str(), m_plugin01->getName().c_str());

    EXPECT_STREQ(infos[1].name.c_str(), "Component02");
    EXPECT_STREQ(infos[1].state.c_str(), "kOn");
    EXPECT_STREQ(infos[1].plugin.c_str(), m_plugin02->getName().c_str());
}

/// <dt>Description</dt><dd>Component disconnects, plugins are reloaded, component reconnecds.</dd>
/// <dt>Expected result</dt><dd>No issues.</dd>
TEST_F(ComponentManager_Test, plugin_reloading_default)
{
    CMockIPluginManager                   plugins;
    std::shared_ptr<CMockComponentPlugin> plugin = std::make_shared<CMockComponentPlugin>();

    pluginmanager::CIPluginManager::callback_t onPluginLoadedCallback;

    EXPECT_CALL(plugins, get(pluginmanager::EServerPlugin::cm, String("Component01"))).WillRepeatedly(Return(plugin));
    EXPECT_CALL(plugins, getAll(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::stateMachine))
        .WillRepeatedly(Return(Vector<std::weak_ptr<pluginmanager::CIPlugin>>{plugin}));
    EXPECT_CALL(plugins, registerCallback(pluginmanager::EServerPlugin::cm, String("Component01"), _))
        .WillRepeatedly(Invoke(
            [&](pluginmanager::EServerPlugin /*f_server*/, const String& /*f_name*/,
                pluginmanager::CIPluginManager::callback_t f_callback) { onPluginLoadedCallback = f_callback; }));

    // At first, the plugin is available
    EXPECT_CALL(*plugin, registerComponent(_)).Times(1);
    // Plugin is destroyed before the component, which is why unregisterComponent is not called.
    // EXPECT_CALL(*plugin, unregisterComponent(_)).Times(1);
    EXPECT_CALL(*plugin, getName()).WillRepeatedly(ReturnRef(m_component01Name));
    EXPECT_CALL(*plugin, setEventHandler(_)).Times(1);

    CComponentManagerTest cm(m_eh, plugins, "CM");

    // 1. Connect component
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    // 2. Disconnect component
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kOff", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    // 3. Unload plugin
    plugin.reset();

    // 4. Create new plugin
    plugin = std::make_shared<CMockComponentPlugin>();
    EXPECT_CALL(*plugin, registerComponent(_)).Times(1);
    EXPECT_CALL(*plugin, unregisterComponent(_)).Times(1);
    EXPECT_CALL(*plugin, getName()).WillRepeatedly(ReturnRef(m_component01Name));
    EXPECT_CALL(*plugin, setEventHandler(_)).Times(1);
    onPluginLoadedCallback(plugin);

    // 5. Reconnect component
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
}

/// <dt>Description</dt><dd>Check that component disconnected event is not processed when connection id is not
/// decodable</dd> <dt>Expected result</dt><dd>Component is not removed from the components list.</dd>
TEST_F(ComponentManager_Test, handleComponentDisconnectedEvent_improperEventData_componentNotDisconnected)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_EQ(cm.componentCount(), 0);

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    EXPECT_EQ(cm.componentCount(), 1);

    CCaptureTraces traces;

    cm.doHandleEvent(EV_EH_COMPONENT_DISCONNECTED, JoinStrings({"Component01", "kInit", "UndecodableConnId"},
                                                               cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Could not convert"));

    EXPECT_EQ(cm.componentCount(), 1);

    EXPECT_CALL(*m_plugin01, unregisterComponent(_)).Times(1);
}

/// <dt>Description</dt><dd>Check that events are discarded if data attached to it is not proper</dd>
/// <dt>Expected result</dt><dd>No component is added to component list.</dd>
TEST_F(ComponentManager_Test, handleComponentConnectedEvents_improperEventData_componentNotConnected)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_EQ(cm.componentCount(), 0);

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(0);

    for (const auto ev : {EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR,
                          EV_EH_REQUEST_COMPONENT_STATE_PENDING, EV_EH_REQUEST_COMPONENT_STATE_INVALID,
                          EV_EH_REQUEST_COMPONENT_STATE_ABORTED, EV_EH_REQUEST_COMPONENT_STATE_REJECTED,
                          EV_EH_REQUEST_COMPONENT_STATE_UNCHANGED})
    {

        cm.doHandleEvent(ev, JoinStrings({"Component01", "kInit", "UndecodableConnId"},
                                         cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
        EXPECT_EQ(cm.componentCount(), 0);

        cm.doHandleEvent(ev, JoinStrings({"Component01", "kInit", "1", "moreElements"},
                                         cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
        EXPECT_EQ(cm.componentCount(), 0);
    }
}

TEST_F(ComponentManager_Test, handleAliveTokenEvent_sendAliveTokenResponseEventWithOwnSubsystemName)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, cm.getSubsystemName())).Times(1);

    cm.doHandleEvent(EV_SH_ALIVE_TOKEN, "");
}

/// <dt>Description</dt><dd>Call getComponentDebugInfo when plugin is expired.</dd>
/// <dt>Expected result</dt><dd>No component info is returned</dd>
TEST_F(ComponentManager_Test, getComponentDebugInfos_componentsRegistered_pluginIsExpired_noInfoIsReturned)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_CALL(*m_plugin01, registerComponent(_)).Times(1);

    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    {
        auto infos = cm.getComponentDebugInfos();

        EXPECT_EQ(infos.size(), 1);
    }

    m_plugin01.reset(new CMockComponentPlugin());

    {
        auto infos = cm.getComponentDebugInfos();

        EXPECT_EQ(infos.size(), 0);
    }
}

TEST_F(ComponentManager_Test, getSubsystemName_nameIsEqualToTheOnePassedViaConstructor)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    EXPECT_STREQ("CM", cm.getSubsystemName().c_str());
}
