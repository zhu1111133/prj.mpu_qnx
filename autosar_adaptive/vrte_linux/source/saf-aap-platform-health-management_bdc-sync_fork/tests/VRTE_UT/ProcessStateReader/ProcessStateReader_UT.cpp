//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/core_error_domain.h>

#include "MockIProcessStateClient.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "MockTimeConversion.hpp"
#include "ara/core/error_domain.h"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "xaap/exm/psc/ProcessStateClientErrorCodes.hpp"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::Sequence;

namespace tests
{

namespace unittests
{
/// @brief Unit Test of class ProcessStateReader
///
/// @page ProcessStateReaderUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProcessStateReader_UT
///     :id: TS_CLASS_IFEXM-READER-PROCESS-STATE
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_IFEXM
///
///     **Test Scope**
///
///         Verify the functional behavior of ProcessStateReader on a class level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for class ProcessStateReader.
///
///     **Test cases**
///
///     .. doxygenpage:: ProcessStateReaderUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class ProcessStateReader_UT : public ::testing::Test
{
public:
    ProcessStateReader_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~ProcessStateReader_UT()
    {
    }

    void expectChangedPosixProcessCalls(ara::core::Vector<xaap::exm::psc::PosixProcess> f_posixProcesses,
                                        bool f_flagQueueOverflow, uint16_t f_numberProcesses)
    {
        // 1. f_numberProcesses == size of all PosixProcess:
        // Expect full reading of all changed processes (till kNoPosixProcess)
        // 2. f_numberProcesses < size of all PosixProcess:
        // Read only specified changed process from given PosixProcess vector. This case is applicable for
        // partial reading of changed processes due to queue overflow, daemon cycle synchronization.
        if (f_numberProcesses > 0)
        {
            ara::core::Vector<ara::core::Result<xaap::exm::psc::PosixProcess>> resultsChangedProcess;
            uint16_t counter{0};

            for (auto& posixProcess : f_posixProcesses)
            {
                resultsChangedProcess.emplace_back(posixProcess);
                counter++;
                if (counter == f_numberProcesses)
                {
                    // partial reading
                    break;
                }
            }
            // full reading
            if (f_numberProcesses == f_posixProcesses.size())
            {
                resultsChangedProcess.emplace_back(xaap::exm::psc::ProcessStateClientErrc::kNoPosixProcess);
            }

            if (f_flagQueueOverflow)
            {
                EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, GetNextChangedPosixProcess())
                    .Times(1)
                    .WillOnce(Return(resultsChangedProcess.at(0)));
            }
            else
            {
                Sequence seq;
                for (auto& resultChangedProcess : resultsChangedProcess)
                {
                    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, GetNextChangedPosixProcess())
                        .Times(1)
                        .InSequence(seq)
                        .WillOnce(Return(resultChangedProcess));
                }
            }
        }
    }

    timers::NanoSecondType syncTimestamp{0U};
    test::LogCheck logCheck;
};

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify initialization for ProcessStateReader**
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      | Initialize reader process state with error-free result       init() = true
///           | Trigger successful initialization for State Client
///    2      | Initialize reader process state with error result            init() = false
///           | Trigger failed initialization for State Client
///           | (kCommunicationError)
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}

TEST_F(ProcessStateReader_UT, VerifyInitialization)
{
    ifexm::ProcessStateReader processStateReader;
    ara::core::Result<void> resultSuccess;
    ara::core::Result<void> resultError(xaap::exm::psc::ProcessStateClientErrc::kCommunicationError);
    bool flagInit{false};

    // 1
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, Init()).Times(1).WillOnce(Return(resultSuccess));
    ASSERT_EQ(processStateReader.init(), true);

    // 2
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, Init()).Times(1).WillOnce(Return(resultError));
    logCheck.capture();
    flagInit = processStateReader.init();
    logCheck.expectLogs(__LINE__, {{"ERROR", "Reader", "failed", "initialization", "State Client"}});
    ASSERT_EQ(flagInit, false);
}

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Register/deregister operation of ProcessStateReader**
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ==========================================
///    1      Initialize reader process state with error-free result
///    2      Construct processState1 using ProcessCfg1 and register         flagRegister = true, no DLT log
///           ProcessCfg1: Name: "TestProcess1", Id: 1
///    3      Construct processState2 using ProcessCfg2 and register         flagRegister = true, no DLT log
///           ProcessCfg2: Name: "TestProcess2", Id: 2
///    4      Construct processState3 using ProcessCfg3 and register         flagRegister = true, no DLT log
///           ProcessCfg3: Name: "TestProcess3", Id: 3
///    5      Register processState3 again                                   flagRegister = false, DLT log
///    6      Deregister processState3
///    7      Deregister processState3 again
///    8      Register processState3                                         flagRegister = true, no DLT log
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}

TEST_F(ProcessStateReader_UT, VerifyRegisterDeregister)
{
    // 1
    ifexm::ProcessStateReader processStateReader;
    ara::core::Result<void> result1;
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, Init()).Times(1).WillOnce(Return(result1));
    ASSERT_EQ(processStateReader.init(), true);

    // 2
    ifexm::ProcessCfg processCfg1;
    processCfg1.processShortName = "TestProcess1";
    processCfg1.processId = 1;
    ifexm::ProcessState processState1(processCfg1);

    logCheck.capture();
    auto flagRegister = processStateReader.registerProcessState(processState1, processCfg1.processId);
    logCheck.expectLogs(__LINE__, {});
    ASSERT_EQ(flagRegister, true);

    // 3
    ifexm::ProcessCfg processCfg2;
    processCfg2.processShortName = "TestProcess2";
    processCfg2.processId = 2;
    ifexm::ProcessState processState2(processCfg2);

    logCheck.capture();
    flagRegister = processStateReader.registerProcessState(processState2, processCfg2.processId);
    logCheck.expectLogs(__LINE__, {});
    ASSERT_EQ(flagRegister, true);

    // 4
    ifexm::ProcessCfg processCfg3;
    processCfg3.processShortName = "TestProcess3";
    processCfg3.processId = 3;
    ifexm::ProcessState processState3(processCfg3);

    logCheck.capture();
    flagRegister = processStateReader.registerProcessState(processState3, processCfg3.processId);
    logCheck.expectLogs(__LINE__, {});
    ASSERT_EQ(flagRegister, true);

    // 5
    ara::core::StringView configName("Process1");
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getConfigName()).Times(1).WillOnce(Return(configName));
    logCheck.capture();
    flagRegister = processStateReader.registerProcessState(processState3, processCfg3.processId);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Reader", "not register"}});
    ASSERT_EQ(flagRegister, false);

    // 6
    processStateReader.deregisterProcessState(processState3, processCfg3.processId);

    // 7
    processStateReader.deregisterProcessState(processState3, processCfg3.processId);

    // 8
    logCheck.capture();
    flagRegister = processStateReader.registerProcessState(processState3, processCfg3.processId);
    logCheck.expectLogs(__LINE__, {});
    ASSERT_EQ(flagRegister, true);
}

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Distribution of Process State changes by ProcessStateReader**
///
/// ========= ================================================================ ========================================
/// Test Step         Description                                                         Expected Result
/// ========= ================================================================ ========================================
///   Setup   | Initialize reader process state with error-free result
///           | Construct processState1,2,3,4 using ProcessCfg1,2,3,4
///           | ProcessCfg1: Name: "TestProcess1", Id: 1
///           | ProcessCfg2: Name: "TestProcess2", Id: 2
///           | ProcessCfg3: Name: "TestProcess3", Id: 3
///           | ProcessCfg4: Name: "TestProcess4", Id: 4
///           | Register processState1,2,3,4 and deregister only 4
///    1      | Simulate changed Processes in EXM-client:                      | Distribution is successful.
///           | Process1: Id: 1, State: IDLE, FunGrp: 10,                      | State, function group, timestamps are
///           | timestamp: 1000010 ns                                          | set for TestProcess1, TestProcess2
///           | Process2: Id: 2, State: INITIALIZING, FunGrp: 20               | and TestProcess3 sequentially.
///           | timestamp: 1000020 ns                                          | TestProcess4 is not set as it is not
///           | Process3: Id: 3, State: RUNNING, FunGrp: 30                    | registered.
///           | timestamp: 1000030 ns
///           | Process4: Id: 10, State: TERMINATED, FunGrp: 100
///           | timestamp: 1000040 ns
///           | Process5: kNoPosixProcess
///           | SyncTimestamp: 1000050 ns
///    2      | Simulate no change in Process States in EXM-client              Distribution is successful.
/// ========= ================================================================ ========================================
///
/// @endverbatim
/// @}

TEST_F(ProcessStateReader_UT, VerifyDistributeChanges)
{
    // Initialize
    ifexm::ProcessStateReader processStateReader;
    ara::core::Result<void> result1;
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, Init()).Times(1).WillOnce(Return(result1));
    ASSERT_EQ(processStateReader.init(), true);

    // Register Process States
    ifexm::ProcessCfg processCfg1;
    processCfg1.processShortName = "TestProcess1";
    processCfg1.processId = 1;
    ifexm::ProcessState processState1(processCfg1);
    ASSERT_EQ(processStateReader.registerProcessState(processState1, processCfg1.processId), true);

    ifexm::ProcessCfg processCfg2;
    processCfg2.processShortName = "TestProcess2";
    processCfg2.processId = 2;
    ifexm::ProcessState processState2(processCfg2);
    ASSERT_EQ(processStateReader.registerProcessState(processState2, processCfg2.processId), true);

    ifexm::ProcessCfg processCfg3;
    processCfg3.processShortName = "TestProcess3";
    processCfg3.processId = 3;
    ifexm::ProcessState processState3(processCfg3);
    ASSERT_EQ(processStateReader.registerProcessState(processState3, processCfg3.processId), true);

    ifexm::ProcessCfg processCfg4;
    processCfg4.processShortName = "TestProcess4";
    processCfg4.processId = 4;
    ifexm::ProcessState processState4(processCfg4);
    ASSERT_EQ(processStateReader.registerProcessState(processState4, processCfg4.processId), true);

    // Deregister Process State 4
    processStateReader.deregisterProcessState(processState4, processCfg4.processId);

    // 1
    syncTimestamp = 1000050U;
    expectChangedPosixProcessCalls(
        ara::core::Vector<xaap::exm::psc::PosixProcess>{
            (xaap::exm::psc::PosixProcess){1, xaap::exm::apl::ApplicationInstance::State::IDLE, 10, 1000010U, false},
            (xaap::exm::psc::PosixProcess){2, xaap::exm::apl::ApplicationInstance::State::INITIALIZING, 20, 1000020U,
                                           false},
            (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::RUNNING, 30, 1000030U, false},
            (xaap::exm::psc::PosixProcess){10, xaap::exm::apl::ApplicationInstance::State::TERMINATED, 100, 1000040U,
                                           false}},
        false, 4U);
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, AnyProcessStateChanged()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, QueuedPosixProcessesOverflow())
        .Times(5)
        .WillRepeatedly(Return(false));

    Sequence seq;
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(ifexm::ProcessState::EProcState::idle)).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(10)).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(1000010U)).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(ifexm::ProcessState::EProcState::init)).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(20)).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(1000020U)).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(ifexm::ProcessState::EProcState::running))
        .Times(1)
        .InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(30)).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(1000030U)).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(1).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(ifexm::ProcessState::EProcState::off)).Times(0).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(100)).Times(0).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(1000040U)).Times(0).InSequence(seq);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(0).InSequence(seq);

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);

    // 2
    syncTimestamp = 1000060U;
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, AnyProcessStateChanged())
        .Times(1)
        .WillOnce(Return(false));

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);
}

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Distribution of Process State changes (with cycle synchronization) by ProcessStateReader**
///
/// ========= ================================================================ ========================================
/// Test Step         Description                                                         Expected Result
/// ========= ================================================================ ========================================
///   Setup   | Initialize reader process state with error-free result
///           | Construct processState1,2 using ProcessCfg1,2
///           | ProcessCfg1: Name: "TestProcess1", Id: 1
///           | ProcessCfg2: Name: "TestProcess2", Id: 2
///           | Register processState1,2,3,4 and deregister only 4
///    1      | Simulate changed Processes in EXM-client:                      | Distribution is successful. Process
///           | Process1: Id: 1, State: IDLE, FunGrp: 10,                      | state 1 is updated by PHM.
///           | timestamp: 1000010 ns                                          | Push data for Process 1 is pending
///           | Process2: Id: 2, State: INITIALIZING, FunGrp: 20               | due to earlier syncTimestamp.
///           | timestamp: 1000020 ns
///           | Process3: Id: 3, State: RUNNING, FunGrp: 30
///           | timestamp: 1000030 ns
///           | SyncTimestamp: 1000009 ns
///    2      | Simulate changed Processes in EXM-client:                      | Distribution is successful. Push
///           | Process2: Id: 2, State: INITIALIZING, FunGrp: 20               | data for Process 1 from previous
///           | timestamp: 1000020 ns                                          | cycle is done. Process state 2 is
///           | Process3: Id: 3, State: RUNNING, FunGrp: 30                    | updated by PHM. Push data for
///           | timestamp: 1000030 ns                                          | Process 2 is pending due to earlier
///           | SyncTimestamp: 1000019 ns                                      | syncTimestamp.
///    3      | Simulate changed Processes in EXM-client:                      | Distribution is successful. Push
///           | Process3: Id: 3, State: RUNNING, FunGrp: 30                    | data for Process 2 from previous
///           | timestamp: 1000030 ns                                          | cycle is done. Process state 3 is not
///           | SyncTimestamp: 1000031 ns                                      | updated by PHM because it is not
///           |                                                                | registered.
/// ========= ================================================================ ========================================
///
/// @endverbatim
/// @}

TEST_F(ProcessStateReader_UT, VerifyDistributeChangesCycleSynchronization)
{
    // Initialize
    ifexm::ProcessStateReader processStateReader;
    ara::core::Result<void> result1;
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, Init()).Times(1).WillOnce(Return(result1));
    ASSERT_EQ(processStateReader.init(), true);

    // Register Process States
    ifexm::ProcessCfg processCfg1;
    processCfg1.processShortName = "TestProcess1";
    processCfg1.processId = 1;
    ifexm::ProcessState processState1(processCfg1);
    ASSERT_EQ(processStateReader.registerProcessState(processState1, processCfg1.processId), true);

    ifexm::ProcessCfg processCfg2;
    processCfg2.processShortName = "TestProcess2";
    processCfg2.processId = 2;
    ifexm::ProcessState processState2(processCfg2);
    ASSERT_EQ(processStateReader.registerProcessState(processState2, processCfg2.processId), true);

    // 1
    syncTimestamp = 1000009U;
    expectChangedPosixProcessCalls(
        ara::core::Vector<xaap::exm::psc::PosixProcess>{
            (xaap::exm::psc::PosixProcess){1, xaap::exm::apl::ApplicationInstance::State::IDLE, 10, 1000010U, false},
            (xaap::exm::psc::PosixProcess){2, xaap::exm::apl::ApplicationInstance::State::INITIALIZING, 20, 1000020U,
                                           false},
            (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::RUNNING, 30, 1000030U,
                                           false}},
        false, 1U);
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, AnyProcessStateChanged()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, QueuedPosixProcessesOverflow())
        .Times(1)
        .WillRepeatedly(Return(false));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(_)).Times(1);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(_)).Times(1);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(_)).Times(1);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(0);

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);

    // 2
    syncTimestamp = 1000019U;
    expectChangedPosixProcessCalls(
        ara::core::Vector<xaap::exm::psc::PosixProcess>{
            (xaap::exm::psc::PosixProcess){2, xaap::exm::apl::ApplicationInstance::State::INITIALIZING, 20, 1000020U,
                                           false},
            (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::RUNNING, 30, 1000030U,
                                           false}},
        false, 1U);
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, AnyProcessStateChanged()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, QueuedPosixProcessesOverflow())
        .Times(1)
        .WillRepeatedly(Return(false));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(_)).Times(1);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(_)).Times(1);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(_)).Times(1);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(1);

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);

    // 3
    syncTimestamp = 1000031U;
    expectChangedPosixProcessCalls(ara::core::Vector<xaap::exm::psc::PosixProcess>{(xaap::exm::psc::PosixProcess){
                                       3, xaap::exm::apl::ApplicationInstance::State::RUNNING, 30, 1000030U, false}},
                                   false, 1U);
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, AnyProcessStateChanged()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, QueuedPosixProcessesOverflow())
        .Times(2)
        .WillRepeatedly(Return(false));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(_)).Times(0);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(_)).Times(0);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(_)).Times(0);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(1);

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);
}

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Data Loss in ProcessStateReader**
///
/// ========= ================================================================ ========================================
/// Test Step         Description                                                         Expected Result
/// ========= ================================================================ ========================================
///   Setup   | Initialize reader process state with error-free result
///           | Construct processState1 using ProcessCfg1
///           | ProcessCfg1: Name: "TestProcess1", Id: 1
///           | Register processState1
///    1      | Simulate changed Processes in EXM-client with Queue overflow:   Distribution failed.
///           | Process1: Id: 1, State: IDLE, FunGrp: 10, timestamp:1           DLT error is logged.
///           | Process2: kNoPosixProcess
/// ========= ================================================================ ========================================
///
/// @endverbatim
/// @}

TEST_F(ProcessStateReader_UT, VerifyDataLoss)
{
    // Initialize
    ifexm::ProcessStateReader processStateReader;
    ara::core::Result<void> result1;
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, Init()).Times(1).WillOnce(Return(result1));
    ASSERT_EQ(processStateReader.init(), true);

    // Register Process States
    ifexm::ProcessCfg processCfg1;
    processCfg1.processShortName = "TestProcess1";
    processCfg1.processId = 1;
    ifexm::ProcessState processState1(processCfg1);
    ASSERT_EQ(processStateReader.registerProcessState(processState1, processCfg1.processId), true);

    // 1
    syncTimestamp = 1100000U;
    expectChangedPosixProcessCalls(ara::core::Vector<xaap::exm::psc::PosixProcess>{(xaap::exm::psc::PosixProcess){
                                       1, xaap::exm::apl::ApplicationInstance::State::IDLE, 10, 1000000U, false}},
                                   true, 1U);
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, AnyProcessStateChanged()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*xaap::exm::psc::s_mockIProcessStateClient_p, QueuedPosixProcessesOverflow())
        .Times(1)
        .WillRepeatedly(Return(true));

    logCheck.capture();
    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), false);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Reader", "failed", "queue overflow"}});
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();

    delete xaap::exm::psc::s_mockIProcessStateClient_p;
    delete ifexm::s_mockProcessState_p;
    delete timers::s_mockTimeConversion_p;

    return testResult;
}
