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
/// @file      tests/VRTE_UT/componentmanagerprj_UT/componentmanagerprj_UT.cpp
/// @brief     Unit test of CComponentManagerProject
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

///< ts_dt>Description</ts_dt><ts_dd>Unit test for the CComponentManagerProject class.</ts_dd>

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "bosch/vrte/stm/cm/icomponentplugin.hpp"
#include "bosch/vrte/stm/cm/mock_component.hpp"
#include "bosch/vrte/stm/cm/mock_componentplugin.hpp"
#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <gtest/gtest.h>

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::cm::testing;
using namespace bosch::vrte::stm::pluginmanager::testing;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;

/// @brief Subclass to CComponentManagerProject in order to get access to protected members.
class CComponentManagerProjectTest : public cm::CComponentManagerProject
{
public:
    CComponentManagerProjectTest(eh::CIEventHandler&             f_eh,
                                 pluginmanager::CIPluginManager& f_plugins,
                                 const ecucfg::CIConfigManager&  f_ecucfg,
                                 const String&                   f_subsystemName)
        : CComponentManagerProject(f_eh, f_plugins, f_ecucfg, f_subsystemName)
    {
    }

    void clearGroups()
    {
        m_groups.clear();
    }

    void addGroup(const String& f_name, const Vector<String>& f_components, uint64_t f_registered, uint64_t f_reached)
    {
        m_groups.push_back({f_name, f_components, f_registered, f_reached});
    }

    bool getIngoreShutdownRequests() const
    {
        return m_ignoreShutdownRequests;
    }
    void setIgnoreShutdownRequests(bool f_ignore)
    {
        m_ignoreShutdownRequests = f_ignore;
    }

    uint64_t getCurrentState()
    {
        return m_operationalState.current;
    }

    uint64_t getReachedState()
    {
        return m_operationalState.reached;
    }

    bool doHaveAllComponentsReachedNewState() const
    {
        return haveAllComponentsReachedNewState();
    }
};

class CComponentManagerProject_Test : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_component1     = std::make_shared<CMockComponent>();
        m_component2     = std::make_shared<CMockComponent>();
        m_component1Name = "Foo";
        m_component2Name = "Bar";
        m_plugin1_shared = std::make_shared<CMockComponentPlugin>();
        m_plugin2_shared = std::make_shared<CMockComponentPlugin>();
        m_plugin1        = m_plugin1_shared;
        m_plugin2        = m_plugin2_shared;

        EXPECT_CALL(*m_component1, getName())
            .Times(AnyNumber())
            .WillRepeatedly(::testing::Invoke([this]() -> const String& { return m_component1Name; }));
        EXPECT_CALL(*m_component2, getName())
            .Times(AnyNumber())
            .WillRepeatedly(::testing::Invoke([this]() -> const String& { return m_component2Name; }));

        EXPECT_CALL(m_plugins, getAll(pluginmanager::EServerPlugin::cm, pluginmanager::EPluginType::stateMachine))
            .WillRepeatedly(Return(Vector<std::weak_ptr<pluginmanager::CIPlugin>>{m_plugin1, m_plugin2}));
        EXPECT_CALL(m_plugins, get(pluginmanager::EServerPlugin::cm, m_component1Name))
            .WillRepeatedly(Return(m_plugin1_shared));
        EXPECT_CALL(m_plugins, get(pluginmanager::EServerPlugin::cm, m_component2Name))
            .WillRepeatedly(Return(m_plugin2_shared));
        EXPECT_CALL(m_plugins, registerCallback(_, _, _)).Times(AnyNumber());

        EXPECT_CALL(*m_plugin1.lock(), getName())
            .Times(AnyNumber())
            .WillRepeatedly(::testing::Invoke([this]() -> const String& { return String(m_component1Name.c_str()); }));

        EXPECT_CALL(*m_plugin2.lock(), getName())
            .Times(AnyNumber())
            .WillRepeatedly(::testing::Invoke([this]() -> const String& { return String(m_component2Name.c_str()); }));

        EXPECT_CALL(*m_plugin1.lock(), setEventHandler(_)).Times(1);
        EXPECT_CALL(*m_plugin2.lock(), setEventHandler(_)).Times(1);
    }

    eh::CIEventHandlerMockDelegate                 m_eh;
    CMockIPluginManager                            m_plugins;
    ecucfg::CIConfigManagerMockDelegate            m_config;
    std::shared_ptr<CMockComponent>                m_component1;
    std::shared_ptr<CMockComponent>                m_component2;
    String                                         m_component1Name;
    String                                         m_component2Name;
    std::weak_ptr<CMockComponentPlugin>            m_plugin1;
    std::shared_ptr<CMockComponentPlugin>          m_plugin1_shared;
    std::weak_ptr<CMockComponentPlugin>            m_plugin2;
    std::shared_ptr<CMockComponentPlugin>          m_plugin2_shared;
    Vector<std::weak_ptr<pluginmanager::CIPlugin>> m_pluginList;
};

/// <dt>Description</dt><dd>Configure two apps in one group and call onComponentRegistered for both.</dd>
/// <dt>Expected result</dt><dd>The event mapped to allComponentsRegistered is forwarded to EH only after both
/// registered and only once.</dd>
TEST_F(CComponentManagerProject_Test, onComponentRegistered_1Group2Apps_registeredEventSent)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");
    cm.clearGroups();

    cm.addGroup("Group", {"Foo", "Bar"}, 42, 43);

    // When only the first component is registered the allComponentsRegistered event shall not be sent.
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(42, _)).Times(0);
    cm.onComponentRegistered(m_component1);

    // When the last component is registered the event shall be sent.
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(42, _)).Times(1);
    cm.onComponentRegistered(m_component2);

    // Call a second time to check if acceptEvent is not called again with this event.
    cm.onComponentRegistered(m_component2);
}

/// <dt>Description</dt><dd>Call onComponentRegistered with a nullptr.</dd>
/// <dt>Expected result</dt><dd>No event sent and CM does not crash.</dd>
TEST_F(CComponentManagerProject_Test, onComponentRegistered_nullptr_noEventSent)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");
    cm.clearGroups();

    cm.addGroup("Group", {"Foo", "Bar"}, 42, 43);

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(_, _)).Times(0);
    cm.onComponentRegistered(nullptr);
}

/// <dt>Description</dt><dd>Configure two apps in one group and call onComponentRegistered and onComponentChangedState
/// for both.</dd> <dt>Expected result</dt><dd>The event mapped to allComponentReachedFirstState is forwarded to EH only
/// after both reached their fist state and only once.</dd>
TEST_F(CComponentManagerProject_Test, onComponentChangedState_1Group2Apps_reachedEventSent)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");

    cm.clearGroups();
    cm.addGroup("Group", {"Foo", "Bar"}, 42, 43);

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(42, _)).Times(1);
    cm.onComponentRegistered(m_component1);
    cm.onComponentRegistered(m_component2);

    // When only the first component changed state the allComponentReachedFirstState event shall not be sent.
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(43, _)).Times(0);
    cm.onComponentChangedState(m_component1);

    // When the last component changed state the event shall be sent.
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(43, _)).Times(1);
    cm.onComponentChangedState(m_component2);

    // Call a second time to check if acceptEvent is not called again with this event.
    cm.onComponentChangedState(m_component2);
}

/// <dt>Description</dt><dd>Call onComponentChangedState with a nullptr.</dd>
/// <dt>Expected result</dt><dd>No event sent and CM does not crash.</dd>
TEST_F(CComponentManagerProject_Test, onComponentChangedState_nullptr_noEventSent)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");
    cm.clearGroups();

    cm.addGroup("Group", {"Foo", "Bar"}, 42, 43);

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(_, _)).Times(0);
    cm.onComponentChangedState(nullptr);
}

/// @brief Paremeterized testing the Shutdown UseCase
///
/// Param:s
/// bool        Whether to perform test in "shutdown ignore" mode.
/// uint64_t    Event to handle by the CM
/// uint64_t    Event to be expected to forwarded to EH (EV_INVALID means none)
/// uint64_t    Event to be expected to forwarded to the plugins (EV_INVALID means none)
/// bool        Expected state of "shutdown ignore" after this test.
class ComponentManagerProjectShutdownUseCaseTest
    : public CComponentManagerProject_Test,
      public ::testing::WithParamInterface<std::tuple<bool, uint64_t, uint64_t, uint64_t, bool>>
{
};

/// <dt>Description</dt><dd>Parameterized tests of the Ignore Shutdown Use-Case.</dd>
/// <dt>Expected result</dt><dd>Events to be forwarded as expected and mode to be changed as expected.</dd>
TEST_P(ComponentManagerProjectShutdownUseCaseTest, ShutdownUsecase)
{
    bool     ignoreShutdown     = std::get<0>(GetParam());
    uint64_t inputEvent         = std::get<1>(GetParam());
    uint64_t forwardedToEH      = std::get<2>(GetParam());
    uint64_t forwardedToPlugins = std::get<3>(GetParam());
    bool     ignoreEntered      = std::get<4>(GetParam());

    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");
    cm.clearGroups();
    cm.addGroup("Group", {"Foo", "Bar"}, 42, 43);

    // The EV_OSM_PREPARE_SHUTDOWN_ENTERED event will also lead to EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN
    // beeing forwarded to EH.
    if (EV_OSM_PREPARE_SHUTDOWN_ENTERED == inputEvent && !ignoreShutdown)
    {
        EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN, _)).Times(1);
    }

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(42, _)).Times(1);
    cm.onComponentRegistered(m_component1);
    cm.onComponentRegistered(m_component2);

    cm.setIgnoreShutdownRequests(ignoreShutdown);

    if (EV_INVALID != forwardedToEH)
    {
        EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(forwardedToEH, _)).Times(1);
    }
    if (EV_INVALID != forwardedToPlugins)
    {
        EXPECT_CALL(*m_plugin1_shared, acceptEvent(forwardedToPlugins, _)).Times(1);
        EXPECT_CALL(*m_plugin2_shared, acceptEvent(forwardedToPlugins, _)).Times(1);
    }
    cm.handleEvent(inputEvent, "");

    EXPECT_EQ(ignoreEntered, cm.getIngoreShutdownRequests());
}

INSTANTIATE_TEST_CASE_P(
    ShutdownUsecase,
    ComponentManagerProjectShutdownUseCaseTest,
    ::testing::Values(
        std::make_tuple(false, EV_OSM_PREPARE_SHUTDOWN_ENTERED, EV_INVALID, EV_OSM_PREPARE_SHUTDOWN_ENTERED, false),
        std::make_tuple(true, EV_OSM_PREPARE_SHUTDOWN_ENTERED, EV_INVALID, EV_INVALID, true),
        std::make_tuple(false,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_SW_UPDATE,
                        EV_CM_KEEP_SYSTEM_UP_REQUEST_SW_UPDATE,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_SW_UPDATE,
                        true),
        std::make_tuple(true,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_SW_UPDATE,
                        EV_CM_KEEP_SYSTEM_UP_REQUEST_SW_UPDATE,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_SW_UPDATE,
                        true),
        std::make_tuple(false,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_GENERIC,
                        EV_CM_KEEP_SYSTEM_UP_REQUEST_GENERIC,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_GENERIC,
                        false),
        std::make_tuple(true,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_GENERIC,
                        EV_CM_KEEP_SYSTEM_UP_REQUEST_GENERIC,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_GENERIC,
                        false),
        std::make_tuple(false,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_NONE,
                        EV_CM_KEEP_SYSTEM_UP_REQUEST_NONE,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_NONE,
                        false),
        std::make_tuple(true,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_NONE,
                        EV_CM_KEEP_SYSTEM_UP_REQUEST_NONE,
                        EV_EH_PDMCC_DOMAIN_ON_REASON_NONE,
                        false),
        std::make_tuple(true, 42, EV_INVALID, 42, true),
        std::make_tuple(false, 42, EV_INVALID, 42, false)));

/// <dt>Description</dt><dd>Handle an OSM state event and simulate all components reached the new state.</dd>
/// <dt>Expected result</dt><dd>Reached events are beeing sent to EH.</dd>
TEST_F(CComponentManagerProject_Test, OSMstateChangePrepareShutdown_componentsChangeState_reachedEventSent)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");

    cm.clearGroups();
    cm.addGroup("Group", {"Foo", "Bar"}, 42, 43);

    EXPECT_CALL(*m_plugin1.lock(), registerComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin2.lock(), registerComponent(_)).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(42, _)).Times(1);

    cm.handleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                   JoinStrings({"Foo", "kOff", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));
    cm.handleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                   JoinStrings({"Bar", "kOff", "2"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    EXPECT_CALL(*m_plugin1.lock(), acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs([&]() {
            m_component1->requestState("kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100), false);
        }));
    EXPECT_CALL(*m_plugin2.lock(), acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _))
        .Times(1)
        .WillOnce(::testing::InvokeWithoutArgs([&]() {
            m_component2->requestState("kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::milliseconds(100), false);

            // Before both components finished their state change, haveAllComponentsReachedNewState() should
            // return false.
            EXPECT_FALSE(cm.doHaveAllComponentsReachedNewState());
        }));

    EXPECT_CALL(*m_component1, requestState(_, _, _, _, _)).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
        cm.onComponentChangedState(m_component1);
    }));
    EXPECT_CALL(*m_component2, requestState(_, _, _, _, _)).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
        cm.onComponentChangedState(m_component2);
    }));
    EXPECT_CALL(*m_plugin1.lock(), unregisterComponent(_)).Times(1);
    EXPECT_CALL(*m_plugin2.lock(), unregisterComponent(_)).Times(1);

    // We expect the overall reached event and the component group reached event.
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN, _)).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(43, _)).Times(1);

    // Trigger a state change by sending an event from OSM.
    cm.handleEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, "");
    EXPECT_EQ(EV_OSM_PREPARE_SHUTDOWN_ENTERED, cm.getCurrentState());
}

/// <dt>Description</dt><dd></dd>
/// <dt>Expected result</dt><dd></dd>
TEST_F(CComponentManagerProject_Test, haveAllComponentsReachedNewState_noCurrentOSMState_returnsFalse)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");

    EXPECT_FALSE(cm.doHaveAllComponentsReachedNewState());
}

/// <dt>Description</dt><dd>Handle an OSM state event when a component not finished its initial transition</dd>
/// <dt>Expected result</dt><dd>All components reached OSM state event is not sent to EH</dd>
TEST_F(CComponentManagerProject_Test,
       OSMstateChangePrepareShutdown_componentIntialStateTransitionNotFinished_allComponentsReachedOSMStateEventNotSent)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");
    cm::CIComponent*             componentPtr{nullptr};

    cm.clearGroups();

    EXPECT_CALL(*m_plugin1.lock(), registerComponent(_)).Times(1).WillOnce(::testing::SaveArg<0>(&componentPtr));

    cm.handleEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
                   JoinStrings({"Foo", "kOff", "1"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR));

    // forward to plugins
    EXPECT_CALL(*m_plugin1.lock(), acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _)).Times(1);
    EXPECT_CALL(*m_plugin2.lock(), acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _)).Times(1);
    EXPECT_CALL(*m_plugin1.lock(), unregisterComponent(_)).Times(1);

    EXPECT_NE(componentPtr, nullptr);

    if (componentPtr)
    {
        EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY, _)).Times(1);
        // request state without receiving acknowledgement to fail initial state transition finished check
        componentPtr->requestState("kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::seconds(1000), false);
        EXPECT_FALSE(cm.doHaveAllComponentsReachedNewState());
    }

    // No overall reached event
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN, _)).Times(0);

    // Trigger a state change by sending an event from OSM.
    cm.handleEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, "");
}

/// <dt>Description</dt><dd>Handle an OSM event that is not defined among state reached events.</dd>
/// <dt>Expected result</dt><dd>No event is sent to EH</dd>
TEST_F(CComponentManagerProject_Test, OSMEventNotDefinedInReachedEvents_noEventSentToEH)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");

    cm.clearGroups();

    // forward to plugins
    EXPECT_CALL(*m_plugin1.lock(), acceptEvent(EV_OSM_INIT, _)).Times(1);
    EXPECT_CALL(*m_plugin2.lock(), acceptEvent(EV_OSM_INIT, _)).Times(1);

    // No event to EH
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(_, _)).Times(0);

    cm.handleEvent(EV_OSM_INIT, "");
}

/// <dt>Description</dt><dd>Receive SH Alive Token event from EH</dd>
/// <dt>Expected result</dt><dd>Send Alive Token Response to EH</dd>
TEST_F(CComponentManagerProject_Test, acceptEventFromEh_respondToShAliveToken)
{
    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, String("CM"))).Times(1);

    cm.handleEvent(EV_SH_ALIVE_TOKEN, "");
}

// <dt>Description</dt><dd>Read response timeout duration from config</dd>
/// <dt>Expected result</dt><dd> Timout value is forwarded to plugins </dd>
TEST_F(CComponentManagerProject_Test, readResponseTimeoutDurationFromConfig_ForwardToPlugins)
{
    // forward to plugins
    EXPECT_CALL(*m_plugin1.lock(), acceptEvent(EV_CM_SET_COMPONENT_RESPONSE_TIMEOUT, String("1234"))).Times(1);
    EXPECT_CALL(*m_plugin2.lock(), acceptEvent(EV_CM_SET_COMPONENT_RESPONSE_TIMEOUT, String("1234"))).Times(1);

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr,
                getStmConfigParameter(_, String(ecucfg::CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME), _, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<0>("1234"), Return(true)));

    CComponentManagerProjectTest cm(m_eh, m_plugins, m_config, "CM");
}
