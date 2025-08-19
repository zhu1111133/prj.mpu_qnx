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
/// @file      tests/VRTE_UT/diagnosticmonitorimpl_UT/diagnosticmonitorimpl_UT.cpp
/// @brief     Unit test of CDiagnosticMonitorImpl
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CDiagnosticMonitorImpl class.</ts_dd>
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "ara/diag/diag_error_domain.h"
#include "ara/diag/mock_diagmonitor.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_semaphore.hpp"
#include "external_interfaces/diagnostic_monitor/diagnosticmonitorimpl.hpp"

#include <condition_variable>
#include <gtest/gtest.h>
#include <mutex>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;

bosch::vrte::stm::Semaphore g_diagnostic_startup_sync_semaphore;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{

class CDiagnosticMonitorImpl_UT : public StateManagementTest
{
public:
    void TearDown() override
    {
        m_testObj = nullptr;
        StateManagementTest::TearDown();
    }

    void configureEvents()
    {
        CDiagnosticMonitorImpl::MonitorConfig config;
        config.name   = "pport_1";
        config.passed = {{0xFFFFFFFFFFFFFFEF, bosch::vrte::stm::String()}};
        config.failed = {{0xFFFFFFFFFFFFFFFF, bosch::vrte::stm::String()}};
        m_testObj->init({config});
    }

protected:
    eh::CIEventHandlerMockDelegate              m_eh;
    ecucfg::CIConfigManagerMockDelegate         m_ecucfg;
    std::shared_ptr<CDiagnosticMonitorImpl>     m_testObj;
    bosch::vrte::stm::mock::MockCAraDiagMonitor m_aradiagmock;
};

/// <dt>Description</dt><dd>Create Monitor instances with duplicate events</dd>
/// <dt>Expected result</dt><dd> Monitor instances are created and offered. Duplicate events are not added </dd>
TEST_F(CDiagnosticMonitorImpl_UT, initWithDuplicateEvents)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);

    ASSERT_TRUE(m_testObj);

    CDiagnosticMonitorImpl::MonitorConfig config;
    config.name   = "pport_1";
    config.passed = {{0xFFFFFFFFFFFFFFEF, bosch::vrte::stm::String()},
                     {0xFFFFFFFFFFFFFFEF, bosch::vrte::stm::String()}};
    config.failed = {{0xFFFFFFFFFFFFFFFF, bosch::vrte::stm::String()},
                     {0xFFFFFFFFFFFFFFFF, bosch::vrte::stm::String()}};
    m_testObj->init({config});
}

/// <dt>Description</dt><dd>Report Error event kFailed</dd>
/// <dt>Expected result</dt><dd> Error is reported via MonitorAction Event </dd>
TEST_F(CDiagnosticMonitorImpl_UT, reportErrorEvent_Failed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    EXPECT_CALL(m_aradiagmock, ReportMonitorAction(ara::diag::MonitorAction::kFailed));
    m_testObj->handleEvent(0xFFFFFFFFFFFFFFFF);
}

/// <dt>Description</dt><dd>Report Error event kPassed</dd>
/// <dt>Expected result</dt><dd> Error is reported via MonitorAction Event </dd>
TEST_F(CDiagnosticMonitorImpl_UT, reportErrorEvent_Passed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    EXPECT_CALL(m_aradiagmock, ReportMonitorAction(ara::diag::MonitorAction::kFailed));
    EXPECT_CALL(m_aradiagmock, ReportMonitorAction(ara::diag::MonitorAction::kPassed));

    m_testObj->handleEvent(0xFFFFFFFFFFFFFFFF);  // send failed event
    m_testObj->handleEvent(0xFFFFFFFFFFFFFFEF);  // send passed event
}

/// <dt>Description</dt><dd>Report Error event kPassed repeatedly</dd>
/// <dt>Expected result</dt><dd> kPassed is reported only once </dd>
TEST_F(CDiagnosticMonitorImpl_UT, reportErrorEvent_Passed_multipleTimes)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    EXPECT_CALL(m_aradiagmock, ReportMonitorAction(ara::diag::MonitorAction::kFailed)).Times(1);
    EXPECT_CALL(m_aradiagmock, ReportMonitorAction(ara::diag::MonitorAction::kPassed)).Times(1);

    m_testObj->handleEvent(0xFFFFFFFFFFFFFFFF);  // send failed event
    m_testObj->handleEvent(0xFFFFFFFFFFFFFFEF);  // send passed event
    m_testObj->handleEvent(0xFFFFFFFFFFFFFFEF);  // send passed event
}

/// @brief : Class to test with multi parameters
class CDiagnosticMonitorImpl_MultiReason_UT : public CDiagnosticMonitorImpl_UT,
                                              public ::testing::WithParamInterface<ara::diag::InitMonitorReason>
{
public:
    static void SetUpTestCase()
    {
        CDiagnosticMonitorImpl_UT::SetUpTestCase();
    }

    static void TearDownTestCase()
    {
        CDiagnosticMonitorImpl_UT::TearDownTestCase();
    }
};

// @todo : Temporarily disable below test case which failes under Linux only to
//         get the build pipeline green and avoid a further delay of the overall
//         development. We will create a PWI (problem work item) to remember
//         that we still have to investigate this issue when there is more time.

/// <dt>Description</dt><dd>kPassed sent when Init monitor is called</dd>
/// <dt>Expected result</dt><dd> kPassed is sent on the interface </dd>
TEST_P(CDiagnosticMonitorImpl_MultiReason_UT, initMonitor)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    std::mutex              mut;
    std::condition_variable condVar;
    bool                    processingDone{false};

    ara::diag::InitMonitorReason initType = GetParam();

    ASSERT_NE(nullptr, m_aradiagmock.m_initMonitor);
    EXPECT_CALL(m_aradiagmock, ReportMonitorAction(ara::diag::MonitorAction::kPassed))
        .WillOnce([&](ara::diag::MonitorAction) {
            std::unique_lock<std::mutex> lock(mut);
            processingDone = true;
            condVar.notify_all();
        });

    m_aradiagmock.m_initMonitor(initType);

    // Sync Barrier. Proceed only after event is processed
    {
        std::unique_lock<std::mutex> lock(mut);
        EXPECT_TRUE(condVar.wait_for(lock, std::chrono::seconds(5), [&]() { return processingDone; }));
    }
}

INSTANTIATE_TEST_CASE_P(initMonitorReason_parameter,
                        CDiagnosticMonitorImpl_MultiReason_UT,
                        ::testing::Values(ara::diag::InitMonitorReason::kClear,
                                          ara::diag::InitMonitorReason::kRestart,
                                          ara::diag::InitMonitorReason::kReenabled,
                                          ara::diag::InitMonitorReason::kDisabled));

/// <dt>Description</dt><dd>Failed to register with EH</dd>
/// <dt>Expected result</dt><dd> Eh Registration failed </dd>
TEST_F(CDiagnosticMonitorImpl_UT, failedRegistrationWithEh)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();
}

/// <dt>Description</dt><dd>Accept event from EH</dd>
/// <dt>Expected result</dt><dd> Event accepted </dd>
TEST_F(CDiagnosticMonitorImpl_UT, acceptEventFromEh)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    m_testObj->acceptEventFromEh(0xFFFFFFFFFFFFFFFD, "");  // invalid event
}

TEST_F(CDiagnosticMonitorImpl_UT, sendErrorEvent)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    struct CDiagnosticMonitorPublic : public CDiagnosticMonitorImpl
    {
        explicit CDiagnosticMonitorPublic(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
            : CDiagnosticMonitorImpl(f_eh, f_ecucfg)
        {
        }
        void doSendErrorEvent(const bosch::vrte::stm::String& f_monitorName, bool f_status)
        {
            sendErrorEvent(f_monitorName, f_status);
        }
        void insertNullInstance(const bosch::vrte::stm::String& f_monitorName)
        {
            static_cast<void>(m_monitors.insert({f_monitorName, nullptr}));
        }
    };

    CDiagnosticMonitorPublic monitor(m_eh, m_ecucfg);

    CDiagnosticMonitorImpl::MonitorConfig config;
    config.name   = "pport_1";
    config.passed = {{0xFFFFFFFFFFFFFFEF, bosch::vrte::stm::String()}};
    config.failed = {{0xFFFFFFFFFFFFFFFF, bosch::vrte::stm::String()}};
    monitor.init({config});
    monitor.insertNullInstance("pport_2");

    EXPECT_CALL(m_aradiagmock, ReportMonitorAction(ara::diag::MonitorAction::kFailed));
    monitor.doSendErrorEvent("pport_1", false);

    // Error trace
    monitor.doSendErrorEvent("pport_2", false);

    // Error trace
    monitor.doSendErrorEvent("pport_3", false);
}

/// <dt>Description</dt><dd>Dynamic register monitor instance</dd>
/// <dt>Expected result</dt><dd>Register monitor instance and events in diagmonitor</dd>
TEST_F(CDiagnosticMonitorImpl_UT, registerToMonitorInstance_test)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    Vector<ecucfg::FunctionGroupInfo> ecuconfig = {
        {"TestFG", "/TestFG", "Off", {"Off", "On", "Calibrate", "Verify"}, true}};

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).WillRepeatedly(::testing::Return(ecuconfig));

    auto instanceSpecifierPreamble = JoinStrings({bosch::vrte::stm::String(STM_EXECUTABLE_SHORT_NAME),
                                                  bosch::vrte::stm::String(ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME),
                                                  bosch::vrte::stm::String(SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME)},
                                                 '/');
    auto monitorInstance_1         = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_TestFG1";
    auto monitorInstanceData_1     = JoinStrings({monitorInstance_1, "TestFG"}, COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_CREATE_INSTANCE, monitorInstanceData_1);

    auto excludeStateList = JoinStrings({"Off", "Startup", "ShutdownOS", "RestartOS"}, SEMICOLON_DELIMITER);

    auto monitorInstance_2     = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_TestFG2";
    auto monitorInstanceData_2 = JoinStrings({monitorInstance_2, "MachineFG", excludeStateList}, COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_CREATE_INSTANCE, monitorInstanceData_2);

    auto monitorInstanceDuplicate     = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_TestFG1";
    auto monitorInstanceDataDuplicate = JoinStrings({monitorInstanceDuplicate, "TestFG"}, COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_CREATE_INSTANCE, monitorInstanceDataDuplicate);

    auto monitorInstanceError = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_TestFG2";
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_CREATE_INSTANCE, monitorInstanceError);

    auto eventData = JoinStrings({"TestFG", "Off"}, FUNCTION_GROUP_STATE_ADD_DELIMITER);

    auto eventIdSuccess =
        JoinStrings({monitorInstance_1, "passedEvent",
                     bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_SUCCESS)), eventData},
                    COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdSuccess);

    auto eventIdFail = JoinStrings(
        {monitorInstance_1, "failEvent", bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_FAIL)), eventData},
        COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFail);

    auto eventIdInvalidArgs = JoinStrings(
        {monitorInstance_1, "failEvent", bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_INVALID))},
        COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdInvalidArgs);

    auto eventIdSuccessDuplicate =
        JoinStrings({monitorInstance_1, "passedEvent",
                     bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_SUCCESS)), eventData},
                    COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdSuccessDuplicate);

    auto eventIdFailDuplicate = JoinStrings(
        {monitorInstance_1, "failEvent", bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_FAIL)), eventData},
        COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFailDuplicate);

    auto failToUint64 = JoinStrings(
        {monitorInstance_1, "failEvent", bosch::vrte::stm::String(std::to_string(1.5)), eventData}, COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, failToUint64);
}

/// <dt>Description</dt><dd>Dynamic register monitor instance state is in excluded list</dd>
/// <dt>Expected result</dt><dd>Register monitor instance and events in diagmonitor</dd>
TEST_F(CDiagnosticMonitorImpl_UT, registerToMonitorInstance_state_excluded_test)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    Vector<ecucfg::FunctionGroupInfo> ecuconfig = {
        {"TestFG", "/TestFG", "Off", {"Off", "On", "Calibrate", "Verify"}, true}};

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).WillRepeatedly(::testing::Return(ecuconfig));

    auto instanceSpecifierPreamble = JoinStrings({bosch::vrte::stm::String(STM_EXECUTABLE_SHORT_NAME),
                                                  bosch::vrte::stm::String(ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME),
                                                  bosch::vrte::stm::String(SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME)},
                                                 '/');

    auto excludeStateList          = JoinStrings({"On", "Verify"}, SEMICOLON_DELIMITER);
    auto monitorInstance_1         = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_TestFG1";
    auto monitorInstanceData_1     = JoinStrings({monitorInstance_1, "TestFG", excludeStateList}, COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_CREATE_INSTANCE, monitorInstanceData_1);

}

/// <dt>Description</dt><dd>unregister monitor instance</dd>
/// <dt>Expected result</dt><dd>unegister monitor instance and events in diagmonitor</dd>
TEST_F(CDiagnosticMonitorImpl_UT, unregisterToMonitorInstance_test)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    auto instanceSpecifierPreamble = JoinStrings({bosch::vrte::stm::String(STM_EXECUTABLE_SHORT_NAME),
                                                  bosch::vrte::stm::String(ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME),
                                                  bosch::vrte::stm::String(SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME)},
                                                 '/');
    auto monitorInstance_1         = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_TestFG1";
    auto monitorInstanceData_1     = JoinStrings({monitorInstance_1, "TestFG"}, COMMA_DELIMITER);

    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_CREATE_INSTANCE, monitorInstanceData_1);

    auto eventData_1 = JoinStrings({"TestFG", "Off"}, FUNCTION_GROUP_STATE_ADD_DELIMITER);

    auto eventIdSuccess =
        JoinStrings({monitorInstance_1, "passedEvent",
                     bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_SUCCESS)), eventData_1},
                    COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdSuccess);

    auto eventIdFail = JoinStrings({monitorInstance_1, "failEvent",
                                    bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_FAIL)), eventData_1},
                                   COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFail);

    auto monitorInstance_2     = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_TestFG2";
    auto monitorInstanceData_2 = JoinStrings({monitorInstance_2, "TestFG2"}, COMMA_DELIMITER);

    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_CREATE_INSTANCE, monitorInstanceData_2);

    auto eventData_2 = JoinStrings({"TestFG2", "On"}, FUNCTION_GROUP_STATE_ADD_DELIMITER);

    auto eventIdSuccess_2 =
        JoinStrings({monitorInstance_2, "passedEvent",
                     bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_SUCCESS)), eventData_2},
                    COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdSuccess_2);

    auto eventIdFail_2 = JoinStrings({monitorInstance_2, "failEvent",
                                      bosch::vrte::stm::String(std::to_string(EV_FGM_SET_FG_STATE_FAIL)), eventData_2},
                                     COMMA_DELIMITER);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFail_2);

    // send finish init
    EXPECT_CALL(*bosch::vrte::stm::g_mock_Semaphore, release()).Times(1);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_FINISH_INIT, monitorInstance_2);

    // unegister monitor instance
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, monitorInstance_2);
    m_testObj->acceptEventFromEh(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, "TestFG_Invalid");
}

/// <dt>Description</dt><dd>Receive SH Alive Token event from EH</dd>
/// <dt>Expected result</dt><dd>Send Alive Token Response to EH</dd>
TEST_F(CDiagnosticMonitorImpl_UT, acceptEventFromEh_respondToShAliveToken)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    m_testObj = std::make_shared<CDiagnosticMonitorImpl>(m_eh, m_ecucfg);
    configureEvents();

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, bosch::vrte::stm::String("PLUGIN_DIAGNOSTIC_MONITOR")))
        .Times(1);

    m_testObj->acceptEventFromEh(EV_SH_ALIVE_TOKEN, "");
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
