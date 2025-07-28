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
/// @file      tests/VRTE_CT/componentmanager_CT/componentmanager_CT.cpp
/// @brief     Component tests for STM class cm::CComponentManager
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Component test for the CComponentManager class.</ts_dd>

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/cm/componentmanager.hpp"
#include "bosch/vrte/stm/cm/componentpluginbase.hpp"
#include "bosch/vrte/stm/cm/icomponentplugin.hpp"
#include "bosch/vrte/stm/eh/eventhandler.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/mock_tracing.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::pluginmanager::testing;

struct CComponentPluginTest : public cm::CComponentPluginBase
{
    /// @brief Constructor
    ///
    /// @param[in] f_name     Plugin name
    /// @param[in] f_version  Plugin version
    /// @param[in] f_type     Plugin type
    /// @param[in] f_server   Plugin server
    CComponentPluginTest(const String&                f_name,
                         uint32_t                     f_version,
                         pluginmanager::EPluginType   f_type,
                         pluginmanager::EServerPlugin f_server)
        : CComponentPluginBase(f_name, f_version, f_type, f_server)
    {
    }

    /// @brief Handle event.
    ///
    /// @param[in] f_event      Event
    void acceptEvent(const uint64_t f_event, const String& f_data) override
    {
        (void)f_event;
        (void)f_data;
    }

    void doRequestState(const String&             f_state,
                        cm::ERequestMode          f_mode,
                        uint32_t                  f_retries,
                        std::chrono::milliseconds f_timeout,
                        cm::callback_t            f_callback,
                        bool                      f_abortCurrent = false)
    {
        requestState(f_state, f_mode, f_retries, f_timeout, f_callback, f_abortCurrent);
    }
};

class ComponentManager_Test : public ::testing::Test
{
public:
    ComponentManager_Test() {}

    void SetUp() override
    {
        m_plugin = std::make_shared<CComponentPluginTest>("default", 1, pluginmanager::EPluginType::stateMachine,
                                                          pluginmanager::EServerPlugin::cm);

        EXPECT_CALL(m_plugins, getAll(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::stateMachine))
            .WillRepeatedly(Return(Vector<std::weak_ptr<pluginmanager::CIPlugin>>{m_plugin}));

        EXPECT_CALL(m_plugins, get(pluginmanager::EServerPlugin::cm, String("Component01")))
            .WillRepeatedly(Return(m_plugin));
        EXPECT_CALL(m_plugins, get(pluginmanager::EServerPlugin::cm, String("Component02")))
            .WillRepeatedly(Return(m_plugin));
        EXPECT_CALL(m_plugins, registerCallback(pluginmanager::EServerPlugin::cm, String("Component01"), _))
            .Times(AnyNumber());
        EXPECT_CALL(m_plugins, registerCallback(pluginmanager::EServerPlugin::cm, String("Component02"), _))
            .Times(AnyNumber());

#if VRTE_COMPONENT_TESTING
        m_pluginsPath = "/opt/vrte/tests/ct/componentmanager";
#else
        constexpr size_t PATHSIZE = 1024;
        char             path[PATHSIZE];
        if (getcwd(path, PATHSIZE) != path)
        {
            std::cerr << "getcwd() failed: " << strerror(errno);
        }
        m_pluginsPath = path;
#endif
    }

protected:
    eh::CIEventHandlerMockDelegate        m_eh;
    CMockIPluginManager                   m_plugins;
    std::shared_ptr<CComponentPluginTest> m_plugin;
    String                                m_pluginsPath;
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
};

/// <dt>Description</dt><dd></dd>
/// <dt>Expected result</dt><dd></dd>
TEST_F(ComponentManager_Test, runAndForwardEvent_init_noProblems)
{
    CComponentManagerTest cm(m_eh, m_plugins, "CM");

    // First component registered.
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    std::shared_ptr<cm::CComponent> component1 = cm.getComponent(1);
    EXPECT_TRUE(component1);

    // Simulate a SUCCESS response by the external interface.
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"Component01", "kOn"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component1->onStateChanged("kOn", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS); }));

    // // State change request by plugin.
    bool callbackCalled = false;
    m_plugin->doRequestState(
        "kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::seconds(1),
        [&callbackCalled](const String& f_state, EStdReturnType f_return) {
            callbackCalled = true;
            EXPECT_EQ(f_state, "kOn");
            EXPECT_EQ(f_return, EStdReturnType::OK);
        },
        false);

    EXPECT_TRUE(callbackCalled);

    // We will register a second component und thus expect it to receive a state change
    // request just like the previous component.
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"Component02", "kOn"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1);

    // Second component registered.
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component02", "kInit", "2"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
}

/// <dt>Description</dt><dd>Dynamically change the FSM plugin for a component with the plugin disconnecting first.</dd>
/// <dt>Expected result</dt><dd>Component can successfully connect after plugin reload.</dd>
TEST_F(ComponentManager_Test, dynamicallyChangePlugin_componentDisconnected_Success)
{
    eh::CEventNames               eventNames(g_eventNameMap);
    eh::CEventHandler             eh(eventNames);
    pluginmanager::CPluginManager plugins;

    plugins.load(m_pluginsPath);

    CComponentManagerTest cm(eh, plugins, "CM");

    // First component registered.
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    // component disconnected.
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kOff", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    EXPECT_FALSE(plugins.getAll(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::stateMachine).empty());
    EXPECT_TRUE(plugins.unload(pluginmanager::EServerPlugin::cm, "Component01"));
    EXPECT_TRUE(plugins.getAll(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::stateMachine).empty());

    plugins.load(m_pluginsPath);

    // Component back on.
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
}

/// <dt>Description</dt><dd>A component state change was successfull while the plugin was unloaded.</dd>
/// <dt>Expected result</dt><dd>This should generate a warning, but work nontheless.</dd>
TEST_F(ComponentManager_Test, onStateChanged_pluginUnloaded)
{
    std::mutex                    mutex;
    std::condition_variable       condition;
    bool                          called{false};
    eh::CEventNames               eventNames(g_eventNameMap);
    eh::CEventHandler             eh(eventNames);
    pluginmanager::CPluginManager plugins;

    eh.run();

    plugins.load(m_pluginsPath);

    class CExternalIF : public eh::CIExternalInterface
    {
    public:
        CExternalIF(std::mutex& f_mutex, std::condition_variable& f_condition, bool& f_called)
            : m_mutex(f_mutex)
            , m_condition(f_condition)
            , m_called(f_called)
        {
        }

        void acceptEventFromEh(const uint64_t /*f_event*/, const String& /*f_data*/) override
        {
            std::unique_lock<std::mutex> guard(m_mutex);
            m_called = true;
            m_condition.notify_one();
        }

        std::mutex&              m_mutex;
        std::condition_variable& m_condition;
        bool&                    m_called;
    };
    CExternalIF extif(mutex, condition, called);

    EXPECT_EQ(eh.intRegisterAtEventHandler(extif, "CM", true), EStdReturnType::OK);

    CComponentManagerTest cm(eh, plugins, "CM");

    // First component registered.
    cm.doHandleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                     JoinStrings({"Component01", "kInit", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    std::shared_ptr<cm::CComponent> component1 = cm.getComponent(1);
    EXPECT_TRUE(component1);

    // Request state change by special event '42'
    std::weak_ptr<cm::CIComponentPlugin> plugin = std::dynamic_pointer_cast<cm::CIComponentPlugin>(
        plugins.get(pluginmanager::EServerPlugin::cm, "Component01").lock());
    EXPECT_FALSE(plugin.expired());
    plugin.lock()->acceptEvent(42);

    // Wait for event to come back
    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return called; }));

    // Unload plugin
    EXPECT_FALSE(plugins.getAll(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::stateMachine).empty());
    plugins.unload(pluginmanager::EServerPlugin::cm, "Component01");
    EXPECT_TRUE(plugins.getAll(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::stateMachine).empty());

    // Simulate successfull state change response.
    component1->onStateChanged("kOn", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS);
}
