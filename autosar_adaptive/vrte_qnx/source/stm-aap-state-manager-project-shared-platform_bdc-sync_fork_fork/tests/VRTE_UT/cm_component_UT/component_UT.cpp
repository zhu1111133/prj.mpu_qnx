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
/// @file      tests/VRTE_UT/cm_component_UT/component_UT.cpp
/// @brief     Unit tests for STM class cm::CComponent
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CComponent class.</ts_dd>

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/cm/mock_componentplugin.hpp"
#include "bosch/vrte/stm/cm/mock_icomponentmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_tracing.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <gtest/gtest.h>

#include <memory>

using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::testing;
using namespace bosch::vrte::stm::cm::testing;

class Component_Test : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_plugin = std::make_shared<CMockComponentPlugin>();
    }

    std::shared_ptr<cm::CComponent> createComponent(const String& f_name)
    {
        EXPECT_CALL(*m_plugin, registerComponent(_)).Times(1);
        EXPECT_CALL(*m_plugin, unregisterComponent(_)).Times(1);

        return std::make_shared<cm::CComponent>(m_cm, m_eh, f_name, m_plugin);
    }

    CMockComponentManager                 m_cm;
    eh::CIEventHandlerMockDelegate        m_eh;
    std::shared_ptr<CMockComponentPlugin> m_plugin;
};

/// <dt>Description</dt><dd>Check that the constructor correctly stores given parameters and creates an FSM.</dd>
/// <dt>Expected result</dt><dd>Parameters and FSM available.</dd>
TEST_F(Component_Test, constructor__nameAndConnectionIdAvailable)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");
    EXPECT_STREQ("foo", component->getName().c_str());
    EXPECT_EQ(m_plugin, component->getPlugin().lock());
}

/// <dt>Description</dt><dd>Check that providing a nullptr as input interface will create an error trace.</dd>
/// <dt>Expected result</dt><dd>Error trace created.</dd>
TEST_F(Component_Test, constructor_noInputInterface_errorTrace)
{
    CCaptureTraces                       traces;
    std::weak_ptr<cm::CIComponentPlugin> plugin;
    cm::CComponent                       component(m_cm, m_eh, "foo", plugin);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "nullptr reference to component plugin."));
}

/// <dt>Description</dt><dd>Request a state change and then get the name of the last requested state.</dd>
/// <dt>Expected result</dt><dd>Last requested state has been provided.</dd>
TEST_F(Component_Test, getName__nameProvided)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("some-state"), _));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "some-state"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("some-state", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS); }));

    component->requestState("some-state", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));

    EXPECT_STREQ("some-state", component->getState().c_str());

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("some-other-state"), _));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "some-other-state"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("some-other-state", EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR); }));
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED, _)).Times(1);

    component->requestState("some-other-state", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));

    // Only successfull state changes should update the stored confirmed state.
    EXPECT_STREQ("some-state", component->getState().c_str());
}

/// <dt>Description</dt><dd>Create a new component.</dd>
/// <dt>Expected result</dt><dd>The provided plugin is the one with which the component is associated.</dd>
TEST_F(Component_Test, getPlugin__pluginProvided)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");
    EXPECT_EQ(m_plugin, component->getPlugin().lock());
}

/// <dt>Description</dt><dd>Requesting the Component to switch to state kOff.</dd>
/// <dt>Expected result</dt><dd>CM receives a request to forward kOff to the external IF.</dd>
TEST_F(Component_Test, requestState__componentStateRequestCalled)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1);

    component->requestState("kOff", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));
}

/// <dt>Description</dt><dd>Request state kOff and get SUCCESS from external IF..</dd>
/// <dt>Expected result</dt><dd>Component is now in state kOff.</dd>
TEST_F(Component_Test, requestState_respondSuccess_stateChanged)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    // Simulate a SUCCESS response by the external interface.
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS); }));

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOff"), EStdReturnType::OK)).Times(1);
    component->requestState("kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), false);

    EXPECT_TRUE(component->isStateTransitionFinished());
}

/// <dt>Description</dt><dd>Enqueue a transition to kOn while transitioning to kOff.</dd>
/// <dt>Expected result</dt><dd>The final state will be kOn.</dd>
TEST_F(Component_Test, requestStateAndEnqueue_respondSuccess_stateChanged)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS); }));

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOn"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("kOn", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS); }));

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOff"), EStdReturnType::OK)).Times(1);
    component->requestState("kOff", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100), false);

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOn"), EStdReturnType::OK)).Times(1);
    component->requestState("kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100), false);

    EXPECT_TRUE(component->isStateTransitionFinished());
}

/// <dt>Description</dt><dd>External IF returns error on state change.</dd>
/// <dt>Expected result</dt><dd>State change is retried and finally callback is called with NOT_OK.</dd>
TEST_F(Component_Test, requestState_respondGeneralError_callbackWithError)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    // Simulate a GENERAL_ERROR response by the external interface.
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR); }));

    // Second and third request should be forced.
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_FORCED,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_INVALID); }));

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED, _)).Times(1);

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOff"), EStdReturnType::NOT_OK)).Times(1);
    component->requestState("kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(100), true);

    EXPECT_TRUE(component->isStateTransitionFinished());
}

/// <dt>Description</dt><dd>External IF continuously rejects state change request.</dd>
/// <dt>Expected result</dt><dd>State change is retried and finally callback is called with NOT_OK.</dd>
TEST_F(Component_Test, requestState_respondRequestRejected_callbackWithError)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    // Simulate a REJECTED response by the external interface.
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(2)
        .WillRepeatedly(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_REJECTED); }));

    // Last request should be forced.
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_FORCED,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs(
            [&]() { component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_REJECTED); }));

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED, _)).Times(1);

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOff"), EStdReturnType::NOT_OK)).Times(1);
    component->requestState("kOff", cm::ERequestMode::kVoluntary, 2, std::chrono::milliseconds(100),
                            true);  // retry count is 2

    EXPECT_TRUE(component->isStateTransitionFinished());
}

/// <dt>Description</dt><dd>Request component state with empty string.</dd>
/// <dt>Expected result</dt><dd>getConfirmedStatus returns default values. No call to external IF made.</dd>
TEST_F(Component_Test, requestState_emptyStateString_notStateChangeRequested)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), _, EStdReturnType::NOT_OK)).Times(1);
    component->requestState("", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));
}

/// <dt>Description</dt><dd>Request component state with empty string while plugin is expired</dd>
/// <dt>Expected result</dt><dd>No event fired to EH and no callback is invoked</dd>
TEST_F(Component_Test, requestState__emptyStateAndExpiredPlugin_NoEventFired____)
{
    EXPECT_CALL(*m_plugin, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin, unregisterComponent(_)).Times(0);
    EXPECT_CALL(*m_plugin, requestCallback(_, _, _)).Times(0);

    std::shared_ptr<cm::CComponent> component = std::make_shared<cm::CComponent>(m_cm, m_eh, "foo", m_plugin);

    m_plugin.reset();

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(_, _)).Times(0);

    component->requestState("", static_cast<cm::ERequestMode>(100U), 0, std::chrono::milliseconds(100));
}

/// <dt>Description</dt><dd>Request component state with invalid mode.</dd>
/// <dt>Expected result</dt><dd>getConfirmedStatus returns default values. No call to external IF made.</dd>
TEST_F(Component_Test, requestState_invalidMode_notStateChangeRequested)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOff"), EStdReturnType::NOT_OK)).Times(1);
    component->requestState("kOff", cm::ERequestMode::kInvalid, 0, std::chrono::milliseconds(100));
}

/// <dt>Description</dt><dd>Request component state twice.</dd>
/// <dt>Expected result</dt><dd>Second request is beeing ignored.</dd>
TEST_F(Component_Test, requestState_sameRequestAlreadyActive_requestIgnored)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOn"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1);

    component->requestState("kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));
    component->requestState("kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOn"), EStdReturnType::OK)).Times(1);
    component->onStateChanged("kOn", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS);
}

/// <dt>Description</dt><dd>Request component state while a previous request has not yet finished.</dd>
/// <dt>Expected result</dt><dd>Both requests are performed in order.</dd>
TEST_F(Component_Test, requestState_anotherRequestAlreadyActive_requestQueud)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    ::testing::Expectation expect1 =
        EXPECT_CALL(*eh::g_mockCIEventHandler,
                    acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                                JoinStrings({"foo", "kOn"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
            .Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .After(expect1);

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOn"), EStdReturnType::OK)).Times(1);
    component->requestState("kOn", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(1000));

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOff"), EStdReturnType::OK)).Times(1);
    component->requestState("kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(1000));

    component->onStateChanged("kOn", EV_EH_REQUEST_COMPONENT_STATE_UNCHANGED);
    component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS);
}

/// <dt>Description</dt><dd>Request component state while a previous request has not yet finished on an extended
/// component.</dd> <dt>Expected result</dt><dd>First request is ignored.</dd>
TEST_F(Component_Test, requestState_anotherRequestAlreadyActiveOnExtendedComponent_firstRequestIgnored)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    ::testing::Expectation expect1 =
        EXPECT_CALL(*eh::g_mockCIEventHandler,
                    acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                                JoinStrings({"foo", "kOn"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
            .Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1)
        .After(expect1);

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOn"), _)).Times(1);
    component->requestState("kOn", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(1000), true);

    component->requestState("kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(1000), true);

    component->onStateChanged("kOn", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS);
    component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS);
}

/// <dt>Description</dt><dd>External interface returns kAborted on a state request.</dd>
/// <dt>Expected result</dt><dd>Callback is called with NOT_OK.</dd>
TEST_F(Component_Test, requestState_externalInterfaceAborts_returnsNotOk)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1);

    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("kOff"), EStdReturnType::NOT_OK)).Times(1);
    component->requestState("kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(1000), true);

    component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_ABORTED);
}

/// <dt>Description</dt><dd>External interface returns kPending on a state request.</dd>
/// <dt>Expected result</dt><dd>Callback is not called.</dd>
TEST_F(Component_Test, requestState_externalInterfaceReturnsPending_callbackNotCalled)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "kOff"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(1);

    component->requestState("kOff", cm::ERequestMode::kVoluntary, 1, std::chrono::milliseconds(1000), true);

    component->onStateChanged("kOff", EV_EH_REQUEST_COMPONENT_STATE_PENDING);
}

/// <dt>Description</dt><dd>Calling timeoutCallback().</dd>
/// <dt>Expected result</dt><dd>onStateChanged is called with status kTimeout.</dd>
TEST_F(Component_Test, timeoutCallback__onStateChangedCalled)
{
    struct CComponentTimeoutTest : public cm::CComponent
    {
        CComponentTimeoutTest(cm::CIComponentManager&                f_cm,
                              eh::CIEventHandler&                    f_eh,
                              const String&                          f_name,
                              std::shared_ptr<cm::CIComponentPlugin> f_plugin)
            : CComponent(f_cm, f_eh, f_name, f_plugin)
        {
        }

        void runTimeoutCallback()
        {
            {
                std::unique_lock<std::mutex> guard(m_requestsMutex);
                Request request{"state", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100)};
                m_requests.push(request);
            }
            timeoutCallback();
        }

        void onStateChanged(const String& f_state, uint64_t f_event) override
        {
            m_state = f_state;
            m_event = f_event;
        }

        String   m_state;
        uint64_t m_event = EV_INVALID;
    };

    EXPECT_CALL(*m_plugin, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin, unregisterComponent(_)).Times(1);

    auto component = std::make_shared<CComponentTimeoutTest>(m_cm, m_eh, "foo", m_plugin);
    component->runTimeoutCallback();

    EXPECT_EQ(component->m_event, EV_EH_REQUEST_COMPONENT_STATE_TIMEOUT);
    EXPECT_STREQ(component->m_state.c_str(), "state");
}

/// <dt>Description</dt><dd>Calling timeoutCallback() could result in a deadlock, if the mutex is not released before
/// calling onStateChanged().</dd> <dt>Expected result</dt><dd>Exception "deadlock-avoided" is NOT thrown by
/// std::condition_variable.</dt>
TEST_F(Component_Test, timeoutCallback__noDeadLock)
{
    struct CComponentTimeoutTest : public cm::CComponent
    {
        CComponentTimeoutTest(cm::CIComponentManager&                f_cm,
                              eh::CIEventHandler&                    f_eh,
                              const String&                          f_name,
                              std::shared_ptr<cm::CIComponentPlugin> f_plugin)
            : CComponent(f_cm, f_eh, f_name, f_plugin)
        {
        }

        void runTimeoutCallback()
        {
            {
                std::unique_lock<std::mutex> guard(m_requestsMutex);
                Request request{"state", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100)};
                m_requests.push(request);
            }
            timeoutCallback();
        }
    };

    EXPECT_CALL(*m_plugin, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin, unregisterComponent(_)).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED, _)).Times(1);

    auto component = std::make_shared<CComponentTimeoutTest>(m_cm, m_eh, "foo", m_plugin);
    EXPECT_CALL(*m_plugin, requestCallback(component.get(), String("state"), _)).Times(1);
    component->runTimeoutCallback();
}

/// <dt>Description</dt><dd>Update the component plugin before the old plugin has been removed.</dd>
/// <dt>Expected result</dt><dd>A warning should be created, but the new plugin be used.</dd>
TEST_F(Component_Test, onPluginLoaded_oldPluginStillAvailable_pluginOverriddenAndWarningTraced)
{
    CCaptureTraces traces;
    auto           newPlugin = std::make_shared<CMockComponentPlugin>();

    EXPECT_CALL(*m_plugin, registerComponent(_)).Times(1);

    std::shared_ptr<cm::CComponent> component = std::make_shared<cm::CComponent>(m_cm, m_eh, "foo", m_plugin);

    String pluginName{"foo"};
    EXPECT_CALL(*newPlugin, getName()).WillRepeatedly(ReturnRef(pluginName));
    EXPECT_CALL(*newPlugin, setEventHandler(&m_eh)).Times(1);
    EXPECT_CALL(*newPlugin, registerComponent(component.get())).Times(1);
    EXPECT_CALL(*newPlugin, unregisterComponent(component.get())).Times(1);

    // Set new plugin
    component->onPluginLoaded(newPlugin);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn, "without previous plugin being unloaded first"));
    EXPECT_TRUE(newPlugin == component->getPlugin().lock());
}

/// <dt>Description</dt><dd>The provided plugin has a wrong name.</dd>
/// <dt>Expected result</dt><dd>Error trace is generated.</dd>
TEST_F(Component_Test, onPluginLoaded_invalidPluginName_errorTraceGenerated)
{
    CCaptureTraces traces;
    auto           newPlugin = std::make_shared<CMockComponentPlugin>();

    EXPECT_CALL(*m_plugin, registerComponent(::testing::_)).Times(1);

    std::shared_ptr<cm::CComponent> component = std::make_shared<cm::CComponent>(m_cm, m_eh, "bar", m_plugin);

    String pluginName{"foo"};
    EXPECT_CALL(*newPlugin, getName()).WillRepeatedly(::testing::ReturnRef(pluginName));

    // Set new plugin
    component->onPluginLoaded(newPlugin);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn, "Plugin name does not match component name (component:"));
}

/// <dt>Description</dt><dd>Update the component plugin after the old plugin has been removed.</dd>
/// <dt>Expected result</dt><dd>The new plugin should be used.</dd>
TEST_F(Component_Test, onPluginLoaded_oldPluginUnloaded_pluginOverriddenAndWarningTraced)
{
    auto oldPlugin = std::make_shared<CMockComponentPlugin>();
    auto newPlugin = std::make_shared<CMockComponentPlugin>();

    EXPECT_CALL(*oldPlugin, registerComponent(_)).Times(1);

    std::shared_ptr<cm::CComponent> component = std::make_shared<cm::CComponent>(m_cm, m_eh, "foo", oldPlugin);

    // remove old plugin
    oldPlugin.reset();

    String pluginName{"foo"};
    EXPECT_CALL(*newPlugin, getName()).WillRepeatedly(ReturnRef(pluginName));
    EXPECT_CALL(*newPlugin, setEventHandler(&m_eh)).Times(1);
    EXPECT_CALL(*newPlugin, registerComponent(component.get())).Times(1);
    EXPECT_CALL(*newPlugin, unregisterComponent(component.get())).Times(1);

    // Set new plugin
    component->onPluginLoaded(newPlugin);

    EXPECT_TRUE(newPlugin == component->getPlugin().lock());
}

/// <dt>Description</dt><dd>The provided plugin has a wrong type.</dd>
/// <dt>Expected result</dt><dd>Error trace is generated.</dd>
TEST_F(Component_Test, onPluginLoaded_invalidPlugin_errorTraceGenerated)
{
    class BadType : public pluginmanager::CIPlugin
    {
    public:
        BadType()
            : m_name("bad-type-name")
        {
        }

        /// @brief Get plugin version
        uint32_t getVersion() const override
        {
            return 0;
        }
        /// @brief Get the name of plugin
        const String& getName() const override
        {
            return m_name;
        }
        /// @brief Get the type of plugin
        pluginmanager::EPluginType getType() const override
        {
            return pluginmanager::EPluginType::stateMachine;
        };
        /// @brief get STM component that this plugin is for (CM, OSM, FGM, EH)
        pluginmanager::EServerPlugin getServer() const override
        {
            return pluginmanager::EServerPlugin::cm;
        }

        String m_name;
    };

    EXPECT_CALL(*m_plugin, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin, unregisterComponent(_)).Times(1);
    std::shared_ptr<cm::CComponent> component = std::make_shared<cm::CComponent>(m_cm, m_eh, "foo", m_plugin);

    auto           badPlugin = std::make_shared<BadType>();
    CCaptureTraces traces;
    component->onPluginLoaded(badPlugin);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Could not convert plugin to CIComponentPlugin."));
}
/// <dt>Description</dt><dd>No plugin is provided</dd>
/// <dt>Expected result</dt><dd>Stored plugin is not changed</dd>
TEST_F(Component_Test, onPluginLoaded_noPlugin_noAction)
{
    EXPECT_CALL(*m_plugin, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin, unregisterComponent(_)).Times(1);
    std::shared_ptr<cm::CComponent> component  = std::make_shared<cm::CComponent>(m_cm, m_eh, "foo", m_plugin);
    const auto                      lastplugin = m_plugin;

    component->onPluginLoaded({});

    EXPECT_EQ(lastplugin, m_plugin);
}

/// <dt>Description</dt><dd>An invalid value for the ClientReturnType is being passed to onStateChanged.</dd>
/// <dt>Expected result</dt><dd>Error trace is generated.</dd>
TEST_F(Component_Test, onStateChanged_invalidClientReturnType_errorTraceGenerated)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                            JoinStrings({"foo", "some-state"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR)))
        .Times(2)
        .WillOnce(::testing::InvokeWithoutArgs([&]() { component->onStateChanged("some-state", EV_INVALID); }))
        .WillOnce(Return());  // ignore state change retry

    CCaptureTraces traces;
    component->requestState("some-state", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Received unknown state change return status"));
}

/// <dt>Description</dt><dd>Requesting the Component state with an undefined request mode.</dd>
/// <dt>Expected result</dt><dd>No event fired to EH.</dd>
TEST_F(Component_Test, requestState__undefinedRequestMode_NoEventFired)
{
    std::shared_ptr<cm::CComponent> component = createComponent("foo");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(_, _)).Times(0);

    component->requestState("kOff", static_cast<cm::ERequestMode>(100U), 0, std::chrono::milliseconds(100000));
}

/// <dt>Description</dt><dd>Call timeoutCallback() when no request is in the queue</dd>
/// <dt>Expected result</dt><dd>No action is taken</dt>
TEST_F(Component_Test, timeoutCallback__noRequestActive_noAction)
{
    struct CComponentTimeoutTest : public cm::CComponent
    {
        CComponentTimeoutTest(cm::CIComponentManager&                f_cm,
                              eh::CIEventHandler&                    f_eh,
                              const String&                          f_name,
                              std::shared_ptr<cm::CIComponentPlugin> f_plugin)
            : CComponent(f_cm, f_eh, f_name, f_plugin)
        {
        }

        void runTimeoutCallback()
        {
            timeoutCallback();
        }
    };

    EXPECT_CALL(*m_plugin, registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin, unregisterComponent(_)).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(_, _)).Times(0);

    auto component = std::make_shared<CComponentTimeoutTest>(m_cm, m_eh, "foo", m_plugin);
    EXPECT_CALL(*m_plugin, requestCallback(_, _, _)).Times(0);
    component->runTimeoutCallback();
}
