//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/fsmmanagerosm_CT/fsmmanagerosm_CT.cpp
/// @brief     Component tests for fsmmanagerosm
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "helper/eh_client_receiver.hpp"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"
#include "osm/fsmmanagerosm/fsmmanagerosmimpl.hpp"
#include "osm/fsmmanagerosm/fsmmanagerosmplugin.hpp"

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::eh;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgReferee;

/// @brief CFsmManagerOSM test class
class CFsmManagerOSM_CT : public ::testing::Test
{
public:
    CFsmManagerOSM_CT()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        m_ecucfg.reloadEcuCfg();
        // OSM FSM Plugin
        m_fsm = std::make_shared<osm::CFsmManagerOsmPlugin>();
        m_plugins.loadPluginStatic(m_fsm);
        m_eh          = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_ecucfg, m_eventNames, m_persistency);
        m_osm         = std::make_shared<osm::COperationalStateManagerProject>(*m_eh, m_plugins, m_ecucfg, "OSM");
        m_ehFsmHelper = std::make_shared<EHFsmManagerOsmHelper>(*m_eh);

        m_eh->registerClient(m_osm.get(), "OSM", false);
        m_eh->run();
        m_eh->runExternalInterfaces();
        m_osm->run();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_osm.reset();
    }

protected:
    std::shared_ptr<osm::COperationalStateManagerProject> m_osm;
    std::shared_ptr<eh::CEventHandlerProject>             m_eh;
    std::shared_ptr<EHFsmManagerOsmHelper>                m_ehFsmHelper;
    ecucfg::CConfigManagerProject                         m_ecucfg;
    pluginmanager::CPluginManager                         m_plugins;
    eh::CEventNames                                       m_eventNames;
    persistency::testing::CMockIPersistencyHandler        m_persistency;
    std::shared_ptr<osm::CFsmManagerOsmPlugin>            m_fsm;
};

/// <dt>Description</dt><dd>Broadcast event to EH to enable afterRunTimer logic</dd>
/// <dt>Expected result</dt><dd>Timer is considered when a restart request is received.</dd>
TEST_F(CFsmManagerOSM_CT, AfterRunTimerOnBroadcastingEventRestart)
{
    std::chrono::steady_clock::time_point begin, end;

    m_ehFsmHelper->registerToEh();
    EXPECT_TRUE(m_ehFsmHelper->m_ehRegistration);

    // enable rapid shutdown, timer should be considered
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, "0");
    begin = std::chrono::steady_clock::now();

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(std::chrono::milliseconds(100)));
    EXPECT_EQ(m_ehFsmHelper->m_requested_event, EV_OSM_ECUERS_ACCEPTED);
    EXPECT_EQ(m_ehFsmHelper->m_event_data, "0");

    // send restart request
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_SET_FG_STATE,
                                    std::string("MachineFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Restart");
    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(*m_fsm, std::chrono::milliseconds(1100), "PREPARE_SHUTDOWN"));
    EXPECT_STREQ("PREPARE_SHUTDOWN", m_fsm->getCurrentState().c_str());
    end = std::chrono::steady_clock::now();
    EXPECT_TRUE(std::chrono::duration_cast<std::chrono::milliseconds>(end - begin) >= std::chrono::milliseconds(1000));
}

/// <dt>Description</dt><dd>Broadcast event to EH to disable afterRunTimer logic</dd>
/// <dt>Expected result</dt><dd>Timer is not considered when a restart request is received</dd>
TEST_F(CFsmManagerOSM_CT, AfterRunTimerOffBroadcastingEventRestart)
{
    std::chrono::steady_clock::time_point begin, end;

    m_ehFsmHelper->registerToEh();
    EXPECT_TRUE(m_ehFsmHelper->m_ehRegistration);

    // disable rapid shutdown, timer should not be considered
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, "1");
    begin = std::chrono::steady_clock::now();

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(std::chrono::milliseconds(100)));
    EXPECT_EQ(m_ehFsmHelper->m_requested_event, EV_OSM_ECUERS_ACCEPTED);
    EXPECT_EQ(m_ehFsmHelper->m_event_data, "1");

    // send restart request
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_SET_FG_STATE,
                                    std::string("MachineFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Restart");

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(*m_fsm, std::chrono::milliseconds(100), "PREPARE_SHUTDOWN"));
    EXPECT_STREQ("PREPARE_SHUTDOWN", m_fsm->getCurrentState().c_str());
    end = std::chrono::steady_clock::now();
    EXPECT_TRUE(std::chrono::duration_cast<std::chrono::milliseconds>(end - begin) < std::chrono::milliseconds(100));
}

/// <dt>Description</dt><dd>Broadcast event to EH with wrong type for afterRunTimer logic</dd>
/// <dt>Expected result</dt><dd>Timer is not considered when a restart request is received</dd>
TEST_F(CFsmManagerOSM_CT, AfterRunTimerOffWrongTypeBroadcastingEventRestart)
{
    std::chrono::steady_clock::time_point begin, end;

    m_ehFsmHelper->registerToEh();
    EXPECT_TRUE(m_ehFsmHelper->m_ehRegistration);

    // send unsuported type, this means that timer should not be considered
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, "3");
    begin = std::chrono::steady_clock::now();

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(std::chrono::milliseconds(100)));
    EXPECT_EQ(m_ehFsmHelper->m_requested_event, EV_OSM_ECUERS_REJECTED);
    EXPECT_EQ(m_ehFsmHelper->m_event_data, "ResetTypeNotSupported");

    // send restart request
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_SET_FG_STATE,
                                    std::string("MachineFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Restart");

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(*m_fsm, std::chrono::milliseconds(100), "PREPARE_SHUTDOWN"));
    EXPECT_STREQ("PREPARE_SHUTDOWN", m_fsm->getCurrentState().c_str());
    end = std::chrono::steady_clock::now();
    EXPECT_TRUE(std::chrono::duration_cast<std::chrono::milliseconds>(end - begin) < std::chrono::milliseconds(100));
}

/// <dt>Description</dt><dd>Broadcast event to EH to enable afterRunTimer logic</dd>
/// <dt>Expected result</dt><dd>Timer is considered when a shutdown request is received.</dd>
TEST_F(CFsmManagerOSM_CT, AfterRunTimerOnBroadcastingEventShutdown)
{
    std::chrono::steady_clock::time_point begin, end;

    m_ehFsmHelper->registerToEh();
    EXPECT_TRUE(m_ehFsmHelper->m_ehRegistration);

    // enable rapid shutdown, timer should be considered
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, "0");
    begin = std::chrono::steady_clock::now();

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(std::chrono::milliseconds(100)));
    EXPECT_EQ(m_ehFsmHelper->m_requested_event, EV_OSM_ECUERS_ACCEPTED);
    EXPECT_EQ(m_ehFsmHelper->m_event_data, "0");

    // send shutdown request
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_SET_FG_STATE,
                                    std::string("MachineFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Shutdown");
    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(*m_fsm, std::chrono::milliseconds(1500), "PREPARE_SHUTDOWN"));
    EXPECT_STREQ("PREPARE_SHUTDOWN", m_fsm->getCurrentState().c_str());
    end = std::chrono::steady_clock::now();
    EXPECT_TRUE(std::chrono::duration_cast<std::chrono::milliseconds>(end - begin) >= std::chrono::milliseconds(1000));
}

/// <dt>Description</dt><dd>Broadcast event to EH to disable afterRunTimer logic</dd>
/// <dt>Expected result</dt><dd>Timer is not considered when a shutdown request is received</dd>
TEST_F(CFsmManagerOSM_CT, AfterRunTimerOffBroadcastingEventShutdown)
{
    std::chrono::steady_clock::time_point begin, end;

    m_ehFsmHelper->registerToEh();
    EXPECT_TRUE(m_ehFsmHelper->m_ehRegistration);

    // disable rapid shutdown, timer should not be considered
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, "1");
    begin = std::chrono::steady_clock::now();

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(std::chrono::milliseconds(100)));
    EXPECT_EQ(m_ehFsmHelper->m_requested_event, EV_OSM_ECUERS_ACCEPTED);
    EXPECT_EQ(m_ehFsmHelper->m_event_data, "1");

    // send shutdown request
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_SET_FG_STATE,
                                    std::string("MachineFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Shutdown");

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(*m_fsm, std::chrono::milliseconds(100), "PREPARE_SHUTDOWN"));
    EXPECT_STREQ("PREPARE_SHUTDOWN", m_fsm->getCurrentState().c_str());
    end = std::chrono::steady_clock::now();
    EXPECT_TRUE(std::chrono::duration_cast<std::chrono::milliseconds>(end - begin) < std::chrono::milliseconds(100));
}

/// <dt>Description</dt><dd>Broadcast event to EH with wrong type for afterRunTimer logic</dd>
/// <dt>Expected result</dt><dd>Timer is not considered when a shutdown request is received</dd>
TEST_F(CFsmManagerOSM_CT, AfterRunTimerOffWrongTypeBroadcastingEventShutdown)
{
    std::chrono::steady_clock::time_point begin, end;

    m_ehFsmHelper->registerToEh();
    EXPECT_TRUE(m_ehFsmHelper->m_ehRegistration);

    // send unsuported type, this means that timer should not be considered
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, "3");
    begin = std::chrono::steady_clock::now();

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(std::chrono::milliseconds(100)));
    EXPECT_EQ(m_ehFsmHelper->m_requested_event, EV_OSM_ECUERS_REJECTED);
    EXPECT_EQ(m_ehFsmHelper->m_event_data, "ResetTypeNotSupported");

    // send shutdown request
    m_ehFsmHelper->m_eh.acceptEvent(EV_EH_SET_FG_STATE,
                                    std::string("MachineFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Shutdown");

    EXPECT_TRUE(m_ehFsmHelper->waitForCondition(*m_fsm, std::chrono::milliseconds(100), "PREPARE_SHUTDOWN"));
    EXPECT_STREQ("PREPARE_SHUTDOWN", m_fsm->getCurrentState().c_str());
    end = std::chrono::steady_clock::now();
    EXPECT_TRUE(std::chrono::duration_cast<std::chrono::milliseconds>(end - begin) < std::chrono::milliseconds(100));
}
