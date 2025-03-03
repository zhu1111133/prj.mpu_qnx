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
/// @file      tests/VRTE_UT/cm_componentpluginbase/componentpluginbase_UT.cpp
/// @brief     Unit tests for STM class cm::CComponentPluginBase
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CComponentPluginBase class.</ts_dd>

#include "bosch/vrte/stm/cm/componentpluginbase.hpp"
#include "bosch/vrte/stm/cm/mock_component.h"
#include "bosch/vrte/stm/eh/mock_eventhandler.h"
#include "bosch/vrte/stm/mock_logging.h"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::ReturnRef;
using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::testing;
using namespace bosch::vrte::stm::eh::testing;
using namespace bosch::vrte::stm::cm::testing;

class ComponentPluginBase_Text : public ::testing::Test
{
    void SetUp() override
    {
        EXPECT_CALL(m_component, getName()).WillRepeatedly(ReturnRef(m_componentName));
        EXPECT_CALL(m_component2, getName()).WillRepeatedly(ReturnRef(m_component2Name));
    }

protected:
    CMockComponent m_component;
    CMockComponent m_component2;

    std::string m_componentName  = "c1";
    std::string m_component2Name = "c2";
};

class CComponentPluginBaseTest : public cm::CComponentPluginBase
{
public:
    CComponentPluginBaseTest(const std::string&           f_name,
                             uint32_t                     f_version,
                             pluginmanager::EPluginType   f_type,
                             pluginmanager::EServerPlugin f_server)
        : CComponentPluginBase(f_name, f_version, f_type, f_server)
    {
    }

    // make method public
    void requestCallback(cm::CIComponent* f_component, const std::string& f_state, EStdReturnType f_status) override
    {
        CComponentPluginBase::requestCallback(f_component, f_state, f_status);
    }

    // make method public
    void requestState(const std::string&        f_state,
                      cm::ERequestMode          f_mode,
                      uint32_t                  f_retries,
                      std::chrono::milliseconds f_timeout,
                      cm::callback_t            f_callback,
                      bool                      f_abortCurrent)
    {
        CComponentPluginBase::requestState(f_state, f_mode, f_retries, f_timeout, f_callback, f_abortCurrent);
    }

    // not needed
    void acceptEvent(const uint64_t, const std::string&) override {}

    /// @brief Check that all registered components reached a certain state.
    bool reached(const std::string& f_state, EStdReturnType f_status)
    {
        for (const auto& component : m_components)
        {
            if (component.second.state != f_state || component.second.status != f_status)
            {
                return false;
            }
        }

        return true;
    }

    std::map<cm::CIComponent*, ComponentData> getComponents()
    {
        std::lock_guard<std::recursive_mutex> guard(m_componentsMutex);
        return m_components;
    }

    /// Make forwardToEH public for this test.
    void doForwardToEH(uint64_t f_event, const std::string& f_data)
    {
        forwardToEH(f_event, f_data);
    }

    void injectComponent(cm::CIComponent* f_component, const ComponentData& f_data)
    {
        std::lock_guard<std::recursive_mutex> guard(m_componentsMutex);
        m_components[f_component] = f_data;
    }
};

/// <dt>Description</dt><dd>Call CComponentPluginBase constructor.</dd>
/// <dt>Expected result</dt><dd>All parameters passed correctly.</dd>
TEST_F(ComponentPluginBase_Text, Constructor__passedAllArguments)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    EXPECT_STREQ(pluginBase.getName().c_str(), "foo");
    EXPECT_EQ(pluginBase.getVersion(), 1);
    EXPECT_EQ(pluginBase.getType(), pluginmanager::EPluginType::stateMachine);
    EXPECT_EQ(pluginBase.getServer(), pluginmanager::EServerPlugin::cm);
}

/// <dt>Description</dt><dd>Call registerComponent with nullptr.</dd>
/// <dt>Expected result</dt><dd>No component registered.</dd>
TEST_F(ComponentPluginBase_Text, registerComponent_nullptr_noComponentRegistered)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    pluginBase.registerComponent(nullptr);
    EXPECT_TRUE(pluginBase.getComponents().empty());
}

/// <dt>Description</dt><dd>Call requestState() with one registered component.</dd>
/// <dt>Expected result</dt><dd>Callback indicates success.</dd>
TEST_F(ComponentPluginBase_Text, requestCallbackOnOneComponent_singleComponent_successEventSent)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    pluginBase.registerComponent(&m_component);

    EXPECT_CALL(m_component, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component, "kOff", EStdReturnType::OK); }));

    ASSERT_FALSE(pluginBase.reached("kOff", EStdReturnType::OK));

    bool callbackCalled = false;
    pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string& f_state, EStdReturnType f_status) {
            EXPECT_STREQ(f_state.c_str(), "kOff");
            EXPECT_EQ(f_status, EStdReturnType::OK);
            callbackCalled = true;
        },
        true);

    ASSERT_TRUE(callbackCalled);
    ASSERT_TRUE(pluginBase.reached("kOff", EStdReturnType::OK));
}

/// <dt>Description</dt><dd>Call requestState(), with multiple registered components.</dd>
/// <dt>Expected result</dt><dd>Callback indicates success.</dd>
TEST_F(ComponentPluginBase_Text, requestCallbackOnOneComponent_multipleComponents_success)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    pluginBase.registerComponent(&m_component);
    pluginBase.registerComponent(&m_component2);

    EXPECT_CALL(m_component, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component, "kOff", EStdReturnType::OK); }));
    EXPECT_CALL(m_component2, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component2, "kOff", EStdReturnType::OK); }));

    bool callbackCalled = false;
    pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string& f_state, EStdReturnType f_status) {
            EXPECT_STREQ(f_state.c_str(), "kOff");
            EXPECT_EQ(f_status, EStdReturnType::OK);
            callbackCalled = true;
        },
        true);

    ASSERT_TRUE(callbackCalled);
    ASSERT_TRUE(pluginBase.reached("kOff", EStdReturnType::OK));
}

/// <dt>Description</dt><dd>Call requestState() with multiple registered components, but where one has been
/// deregistered again.</dd> <dt>Expected result</dt><dd>Callback indicates success.</dd>
TEST_F(ComponentPluginBase_Text, requestCallbackOnComponents_multipleComponentsButSecondComponentUnregistered_success)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    pluginBase.registerComponent(&m_component);
    pluginBase.registerComponent(&m_component2);
    pluginBase.unregisterComponent(&m_component2);

    EXPECT_CALL(m_component, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component, "kOff", EStdReturnType::OK); }));

    bool callbackCalled = false;
    pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string& f_state, EStdReturnType f_status) {
            EXPECT_STREQ(f_state.c_str(), "kOff");
            EXPECT_EQ(f_status, EStdReturnType::OK);
            callbackCalled = true;
        },
        true);

    ASSERT_TRUE(callbackCalled);
    ASSERT_TRUE(pluginBase.reached("kOff", EStdReturnType::OK));
}

/// <dt>Description</dt><dd>Call requestState() where one component returns NOT_OK.</dd>
/// <dt>Expected result</dt><dd>Callback indicates failure.</dd>
TEST_F(ComponentPluginBase_Text, requestCallbackOnAllComponentsWithOneFailing_multipleComponents_failure)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    pluginBase.registerComponent(&m_component);
    pluginBase.registerComponent(&m_component2);

    EXPECT_CALL(m_component, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component, "kOff", EStdReturnType::OK); }));
    EXPECT_CALL(m_component2, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component2, "kOff", EStdReturnType::NOT_OK); }));

    bool callbackCalled = false;
    pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string& f_state, EStdReturnType f_status) {
            EXPECT_STREQ(f_state.c_str(), "kOff");
            EXPECT_EQ(f_status, EStdReturnType::NOT_OK);
            callbackCalled = true;
        },
        true);

    ASSERT_TRUE(callbackCalled);
    ASSERT_FALSE(pluginBase.reached("kOff", EStdReturnType::OK));
}

/// <dt>Description</dt><dd>Call requestCallback() twice with different reached states. Then tried again with
/// success.</dd> <dt>Expected result</dt><dd>First callback is never called, second one is and indicates success. The
/// previous incident will be ignored.</dd>
TEST_F(ComponentPluginBase_Text, requestCallbackOnAllComponentsWithDifferentStates_multipleComponents_ignore)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    pluginBase.registerComponent(&m_component);
    pluginBase.registerComponent(&m_component2);

    EXPECT_CALL(m_component, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(2)
        .WillRepeatedly(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component, "kOff", EStdReturnType::OK); }));

    EXPECT_CALL(m_component2, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(2)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component2, "kOn", EStdReturnType::OK); }))
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component2, "kOff", EStdReturnType::OK); }));

    bool callback1Called = false;
    pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string& f_state, EStdReturnType f_status) {
            EXPECT_STREQ(f_state.c_str(), "kOff");
            EXPECT_EQ(f_status, EStdReturnType::OK);
            callback1Called = true;
        },
        true);

    ASSERT_FALSE(callback1Called);
    ASSERT_FALSE(pluginBase.reached("kOff", EStdReturnType::OK));

    bool callback2Called = false;
    pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string& f_state, EStdReturnType f_status) {
            EXPECT_STREQ(f_state.c_str(), "kOff");
            EXPECT_EQ(f_status, EStdReturnType::OK);
            callback2Called = true;
        },
        true);

    ASSERT_TRUE(callback2Called);
    ASSERT_TRUE(pluginBase.reached("kOff", EStdReturnType::OK));
}

/// <dt>Description</dt><dd>Call requestState without a component beeing registered.</dd>
/// <dt>Expected result</dt><dd>Callback indicating success.</dd>
TEST_F(ComponentPluginBase_Text, requestCallback_componentNotRegistered_errorMessage)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    bool callbackCalled = false;
    pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string& f_state, EStdReturnType f_status) {
            EXPECT_STREQ(f_state.c_str(), "kOff");
            EXPECT_EQ(f_status, EStdReturnType::OK);
            callbackCalled = true;
        },
        true);

    ASSERT_TRUE(callbackCalled);
    ASSERT_TRUE(pluginBase.reached("kOff", EStdReturnType::OK));
}

/// <dt>Description</dt><dd>Register component when state has already changed.</dd>
/// <dt>Expected result</dt><dd>requestState() is called on newly registered output object as well, callback
/// only called once.</dd>
TEST_F(ComponentPluginBase_Text, registerComponent_stateAlreadyChanged_statechangeRequestedOnNewSink)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    pluginBase.registerComponent(&m_component);

    EXPECT_CALL(m_component, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component, "kOff", EStdReturnType::OK); }));

    int callbackCalled = 0;
    pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string& f_state, EStdReturnType f_status) {
            EXPECT_STREQ(f_state.c_str(), "kOff");
            EXPECT_EQ(f_status, EStdReturnType::OK);
            callbackCalled++;
        },
        true);

    ASSERT_EQ(callbackCalled, 1);
    ASSERT_TRUE(pluginBase.reached("kOff", EStdReturnType::OK));

    EXPECT_CALL(m_component2, requestState(_, cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { pluginBase.requestCallback(&m_component2, "kOff", EStdReturnType::OK); }));

    pluginBase.registerComponent(&m_component2);

    ASSERT_TRUE(pluginBase.reached("kOff", EStdReturnType::OK));

    ASSERT_EQ(callbackCalled, 1);
}

/// <dt>Description</dt><dd>Call requestCallback on a not registered component.</dd>
/// <dt>Expected result</dt><dd>No reaction but an error trace.</dd>
TEST_F(ComponentPluginBase_Text, requestCallback_componentNotRegistered_errorTrace)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    CCaptureTraces traces;
    pluginBase.requestCallback(&m_component, "kOff", EStdReturnType::OK);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Component object is not in map."));
}

/// <dt>Description</dt><dd>Unregister a not registered component.</dd>
/// <dt>Expected result</dt><dd>No reaction. This shall simply be ignored by the CComponentPluginBase.</dd>
TEST_F(ComponentPluginBase_Text, unregisterComponent_componentNotRegistered_warningTrace)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    CCaptureTraces traces;
    pluginBase.unregisterComponent(&m_component);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn,
                                "Tried to unregister component from a plugin that was not previously registered."));
}

/// <dt>Description</dt><dd>Unregister a nullptr.</dd>
/// <dt>Expected result</dt><dd>No reaction. This shall simply be ignored by the CComponentPluginBase.</dd>
TEST_F(ComponentPluginBase_Text, unregisterComponent_nullptr_errorTrace)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    CCaptureTraces traces;
    pluginBase.unregisterComponent(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "No component provided!"));
}

/// <dt>Description</dt><dd>Try to forward an event to the EH without it beeing registered.</dd>
/// <dt>Expected result</dt><dd>Error trace generated.</dd>
TEST_F(ComponentPluginBase_Text, forwardToEH_noEHdefined_errorTrace)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    CCaptureTraces traces;
    pluginBase.doForwardToEH(42, "");
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "EH has not yet been assigned"));
}

/// <dt>Description</dt><dd>Forward event to EH.</dd>
/// <dt>Expected result</dt><dd>Event forwarded to EH.</dd>
TEST_F(ComponentPluginBase_Text, forwardToEH_EHdefined_errorTrace)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    CMockEventHandler eh;
    pluginBase.setEventHandler(&eh);
    EXPECT_CALL(eh, acceptEvent(42, ""));
    pluginBase.doForwardToEH(42, "");
}

// <dt>Description</dt><dd>Call requestState() with two registered component one of which is null</dd>
/// <dt>Expected result</dt><dd>Only one component request state function is invoked</dd>
TEST_F(ComponentPluginBase_Text, requestState_OneOfTwoComponentsIsNull_RequestStateOnce)
{
    CComponentPluginBaseTest pluginBase("foo", 1, pluginmanager::EPluginType::stateMachine,
                                        pluginmanager::EServerPlugin::cm);

    pluginBase.registerComponent(&m_component);

    EXPECT_CALL(m_component, requestState(_, _, _, _, _)).Times(1);

    pluginBase.injectComponent(nullptr, {"", EStdReturnType::NOT_OK});

    EXPECT_EQ(pluginBase.getComponents().size(), 2U);

    EXPECT_NO_THROW(pluginBase.requestState(
        "kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100),
        [&](const std::string&, EStdReturnType) {}, true));
}
