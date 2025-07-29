//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#define private protected
#include "bosch/vrte/saf/supervision/Deadline.hpp"
#undef private

#include "MockCheckpointObserver.hpp"
#include "MockLocal.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "ara/core/vector.h"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::An;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of class Deadline
///
/// @page DeadlineUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Deadline_UT
///     :id: TS_CLASS_SUPERVISION-DEADLINE
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION,
///         DD_DATA_LOSS_EVENT
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Deadline Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a qualification test level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for Deadline class.
///
///     **Test cases**
///
///         Common configurations:
///
///         | deadlineSupervisionCfgs[0]
///         |     Name: "DeadlineSupervision0"
///         |     Buffer size: 20
///         |     maxDeadline: 10 ms
///         |     minDeadline:  4 ms
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: false
///         |     refFunctionGroupStates: [10, 42]
///         |     refProcesses: ["Process1"]
///         | deadlineSupervisionCfgs[1]
///         |     Name: "DeadlineSupervision1"
///         |     Buffer size: 20
///         |     maxDeadline: 12 ms
///         |     minDeadline:  6 ms
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: false
///         |     refFunctionGroupStates: [10, 42]
///         |     refProcesses: ["Process1"]
///         | deadlineSupervisionCfgs[2]
///         |     Name: "DeadlineSupervision2"
///         |     Buffer size: 20
///         |     maxDeadline: 12 ms
///         |     minDeadline:  1 ns
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: false
///         |     refFunctionGroupStates: [10, 42]
///         |     refProcesses: ["Process1"]
///         | deadlineSupervisionCfgs[3]
///         |     Name: "DeadlineSupervision3"
///         |     Buffer size: 20
///         |     maxDeadline: 12 ms
///         |     minDeadline:  0 ms
///         |     isMinCheckDisabled: true
///         |     isMaxCheckDisabled: false
///         |     refFunctionGroupStates: [10, 42]
///         |     refProcesses: ["Process1"]
///         | deadlineSupervisionCfgs[4]
///         |     Name: "DeadlineSupervision4"
///         |     Buffer size: 20
///         |     maxDeadline: UINT64_MAX ms
///         |     minDeadline:  6 ms
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: true
///         |     refFunctionGroupStates: [10, 42]
///         |     refProcesses: ["Process1"]
///         | deadlineSupervisionCfgs[5]
///         |     Name: "DeadlineSupervision5"
///         |     Buffer size: 20
///         |     maxDeadline: UINT64_MAX ms
///         |     minDeadline:  6 ms
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: true
///         |     refFunctionGroupStates: [10, 42]
///         |     refProcesses: ["Process1","Process2"]
///
///     .. doxygenpage:: DeadlineUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class Deadline_UT : public ::testing::Test
{
public:
    Deadline_UT()
    {
        ifexm::ProcessCfg processCfg1, processCfg2;
        processCfg1.processShortName = "Process1";
        processCfg1.processId = 1;
        processCfg2.processShortName = "Process2";
        processCfg2.processId = 2;
        processState1_p = std::make_unique<ifexm::MockProcessState>(processCfg1);
        processState2_p = std::make_unique<ifexm::MockProcessState>(processCfg2);
        refProcesses1.push_back(processState1_p.get());
        refProcesses2.push_back(processState1_p.get());
        refProcesses2.push_back(processState2_p.get());

        supervision::DeadlineSupervisionCfg deadlineSupervisionCfg0(ifappl::s_mockCheckpointObserverArray_p[0],
                                                                    ifappl::s_mockCheckpointObserverArray_p[1],
                                                                    activeFunctionGroupStateIds, refProcesses1);
        deadlineSupervisionCfg0.cfgName_p = "DeadlineSupervision0";
        deadlineSupervisionCfg0.checkpointBufferSize = 20;
        deadlineSupervisionCfg0.maxDeadline = 10 * 1000U * 1000U;  // 10 ms
        deadlineSupervisionCfg0.minDeadline = 4 * 1000U * 1000U;   //  4 ms
        deadlineSupervisionCfg0.isMinCheckDisabled = false;
        deadlineSupervisionCfg0.isMaxCheckDisabled = false;

        deadlineSupervisionCfgs.push_back(deadlineSupervisionCfg0);

        supervision::DeadlineSupervisionCfg deadlineSupervisionCfg1(ifappl::s_mockCheckpointObserverArray_p[0],
                                                                    ifappl::s_mockCheckpointObserverArray_p[1],
                                                                    activeFunctionGroupStateIds, refProcesses1);
        deadlineSupervisionCfg1.cfgName_p = "DeadlineSupervision1";
        deadlineSupervisionCfg1.checkpointBufferSize = 20;
        deadlineSupervisionCfg1.maxDeadline = 12 * 1000U * 1000U;  // 12 ms
        deadlineSupervisionCfg1.minDeadline = 6 * 1000U * 1000U;   //  6 ms
        deadlineSupervisionCfg1.isMinCheckDisabled = false;
        deadlineSupervisionCfg1.isMaxCheckDisabled = false;

        deadlineSupervisionCfgs.push_back(deadlineSupervisionCfg1);

        supervision::DeadlineSupervisionCfg deadlineSupervisionCfg2(ifappl::s_mockCheckpointObserverArray_p[0],
                                                                    ifappl::s_mockCheckpointObserverArray_p[1],
                                                                    activeFunctionGroupStateIds, refProcesses1);
        deadlineSupervisionCfg2.cfgName_p = "DeadlineSupervision2";
        deadlineSupervisionCfg2.checkpointBufferSize = 20;
        deadlineSupervisionCfg2.maxDeadline = 12 * 1000U * 1000U;  // 12 ms
        deadlineSupervisionCfg2.minDeadline = 1U;                  //  1 ns
        deadlineSupervisionCfg2.isMinCheckDisabled = false;
        deadlineSupervisionCfg2.isMaxCheckDisabled = false;

        deadlineSupervisionCfgs.push_back(deadlineSupervisionCfg2);

        supervision::DeadlineSupervisionCfg deadlineSupervisionCfg3(ifappl::s_mockCheckpointObserverArray_p[0],
                                                                    ifappl::s_mockCheckpointObserverArray_p[1],
                                                                    activeFunctionGroupStateIds, refProcesses1);
        deadlineSupervisionCfg3.cfgName_p = "DeadlineSupervision3";
        deadlineSupervisionCfg3.checkpointBufferSize = 20;
        deadlineSupervisionCfg3.maxDeadline = 12 * 1000U * 1000U;  // 12 ms
        deadlineSupervisionCfg3.minDeadline = 0;                   //  0 ns
        deadlineSupervisionCfg3.isMinCheckDisabled = true;
        deadlineSupervisionCfg3.isMaxCheckDisabled = false;

        deadlineSupervisionCfgs.push_back(deadlineSupervisionCfg3);

        supervision::DeadlineSupervisionCfg deadlineSupervisionCfg4(ifappl::s_mockCheckpointObserverArray_p[0],
                                                                    ifappl::s_mockCheckpointObserverArray_p[1],
                                                                    activeFunctionGroupStateIds, refProcesses1);
        deadlineSupervisionCfg4.cfgName_p = "DeadlineSupervision4";
        deadlineSupervisionCfg4.checkpointBufferSize = 20;
        deadlineSupervisionCfg4.maxDeadline = UINT64_MAX;
        deadlineSupervisionCfg4.minDeadline = 4 * 1000U * 1000U;  //  4 ms
        deadlineSupervisionCfg4.isMinCheckDisabled = false;
        deadlineSupervisionCfg4.isMaxCheckDisabled = true;

        deadlineSupervisionCfgs.push_back(deadlineSupervisionCfg4);

        supervision::DeadlineSupervisionCfg deadlineSupervisionCfg5(ifappl::s_mockCheckpointObserverArray_p[0],
                                                                    ifappl::s_mockCheckpointObserverArray_p[1],
                                                                    activeFunctionGroupStateIds, refProcesses2);
        deadlineSupervisionCfg5.cfgName_p = "DeadlineSupervision5";
        deadlineSupervisionCfg5.checkpointBufferSize = 20;
        deadlineSupervisionCfg5.maxDeadline = 10 * 1000U * 1000U;  // 10 ms
        deadlineSupervisionCfg5.minDeadline = 4 * 1000U * 1000U;   //  4 ms
        deadlineSupervisionCfg5.isMinCheckDisabled = false;
        deadlineSupervisionCfg5.isMaxCheckDisabled = false;

        deadlineSupervisionCfgs.push_back(deadlineSupervisionCfg5);
    }
    void SetUp()
    {
        // Do nothing
    }
    void TearDown()
    {
        // Do nothing
    }
    ~Deadline_UT()
    {
        // Do nothing
    }

    void expectProcessUpdate(supervision::Deadline& f_deadline_r, ifexm::ProcessState* f_process_p,
                             int16_t f_funGroupId, ifexm::ProcessState::EProcState f_state,
                             timers::NanoSecondType f_timestampNanoSec, bool f_push = true)
    {
        timers::mockReturnValueGetMonotonicSystemClock = f_timestampNanoSec;
        EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).Times(1).WillRepeatedly(Return(f_state));
        EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState())
            .Times(1)
            .WillRepeatedly(Return(f_funGroupId));
        if (f_push)
        {
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
                .Times(1)
                .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock));
            ifappl::s_mockCheckpointObserverArrayIndex = 5;
            EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[5], pushData(_)).Times(1);
        }
        f_deadline_r.updateData(*f_process_p);
    }

    void expectReportCheckpoint(supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec,
                                uint16_t f_checkpointIndex, bool f_isDataIgnored, bool f_isDataLoss = false)
    {
        timers::mockReturnValueGetMonotonicSystemClock = f_timestampNanoSec;
        ifappl::s_mockCheckpointObserverArrayIndex = f_checkpointIndex;
        if (!f_isDataIgnored)
        {
            EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[f_checkpointIndex], getDataLossEvent())
                .WillOnce(Return(f_isDataLoss));
            EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[f_checkpointIndex], getTimestamp())
                .Times(Exactly(1))
                .WillRepeatedly(Return(timers::mockReturnValueGetMonotonicSystemClock));
        }
        f_deadline_r.updateData(ifappl::s_mockCheckpointObserverArray_p[f_checkpointIndex]);
    }

    void expectEvaluation(timers::NanoSecondType f_timestampNanoSec, uint16_t f_numPushData, uint16_t f_numUpdateData)
    {
        timers::mockReturnValueGetMonotonicSystemClock = f_timestampNanoSec;
        ifappl::s_mockCheckpointObserverArrayIndex = 5;
        EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[5], pushData(_)).Times(f_numPushData);
        EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(f_numUpdateData);
    }

    ara::core::Vector<int16_t> activeFunctionGroupStateIds{10, 42};
    std::unique_ptr<ifexm::MockProcessState> processState1_p, processState2_p;
    ara::core::Vector<ifexm::ProcessState*> refProcesses1, refProcesses2;

    ara::core::Vector<supervision::DeadlineSupervisionCfg> deadlineSupervisionCfgs;
    test::LogCheck logCheck;
    const uint16_t kSourceCheckpoint{0U}, kTargetCheckpoint{1U}, kUnknownCheckpoint1{2U}, kUnknownCheckpoint2{3U};
};

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Target checkpoint exceeds time limits**
///
/// ========= ============================================================ ============ =================
/// Test Step         Description                                          getStatus()  getTimestamp()
/// ========= ============================================================ ============ =================
///   Setup   Deadline(0,1,2,3,4,5) used config deadlineSupervisionCfgs[0]
///     1     Deadline0: Report target 1 ns too early                      Expired      target:14ms-1ns
///     2     Deadline1: Report target 2 ms too early                      Expired      target:12ms
///     3     Deadline2: Report target at minDeadline                      Ok           target:14ms
///     4     Deadline3: Report target 1 ns too late                       Expired      target:20ms+1ns
///     5     Deadline4: Report target 2 ms too late                       Expired      target:20ms+1ns
///     6     Deadline5: Report target at maxDeadline                      Ok           target:20ms
/// ========= ============================================================ ============ =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00294_ExceedLimits)
{
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(0));
    supervision::Deadline deadlineSupervision1(deadlineSupervisionCfgs.at(0));
    supervision::Deadline deadlineSupervision2(deadlineSupervisionCfgs.at(0));
    supervision::Deadline deadlineSupervision3(deadlineSupervisionCfgs.at(0));
    supervision::Deadline deadlineSupervision4(deadlineSupervisionCfgs.at(0));
    supervision::Deadline deadlineSupervision5(deadlineSupervisionCfgs.at(0));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);
    deadlineSupervision1.attachObserver(*supervision::s_mockLocal_p);
    deadlineSupervision2.attachObserver(*supervision::s_mockLocal_p);
    deadlineSupervision3.attachObserver(*supervision::s_mockLocal_p);
    deadlineSupervision4.attachObserver(*supervision::s_mockLocal_p);
    deadlineSupervision5.attachObserver(*supervision::s_mockLocal_p);

    // 1. Report target 1 ns too early
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, ((14 * 1000 * 1000) - 1), kTargetCheckpoint, false);  //+(4 ms - 1 ns)
    expectEvaluation((15 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});
    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), ((14 * 1000 * 1000) - 1));

    // 2. Report target 2 ms too early
    expectProcessUpdate(deadlineSupervision1, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision1, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision1, (12 * 1000 * 1000), kTargetCheckpoint, false);  //+(4 ms - 2 ms)
    expectEvaluation((13 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision1.getTimestamp(), (12 * 1000 * 1000));

    // 3. Report target at minDeadline
    expectProcessUpdate(deadlineSupervision2, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision2, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision2, (14 * 1000 * 1000), kTargetCheckpoint, false);  //+4 ms
    expectEvaluation((15 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (14 * 1000 * 1000));

    // 4. Report target 1 ns too late
    expectProcessUpdate(deadlineSupervision3, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision3, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision3, ((20 * 1000 * 1000) + 1), kTargetCheckpoint, false);  //+(10 ms + 1 ns)
    expectEvaluation((21 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision3.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision3.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision3.getTimestamp(), ((20 * 1000 * 1000) + 1));

    // 5. Report target 2 ms too late
    expectProcessUpdate(deadlineSupervision4, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision4, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision4, (22 * 1000 * 1000), kTargetCheckpoint, false);  //+(10 ms + 2 ms)
    expectEvaluation((23 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision4.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision4.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision4.getTimestamp(), ((20 * 1000 * 1000) + 1));

    // 6. Report target at maxDeadline
    expectProcessUpdate(deadlineSupervision5, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision5, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision5, (20 * 1000 * 1000), kTargetCheckpoint, false);  //+10 ms
    expectEvaluation((21 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision5.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision5.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision5.getTimestamp(), (20 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify De-/Activation based on Process start / termination**
///
/// ========= ================================================= =========== =================
/// Test Step         Description                               getStatus() getTimestamp()
/// ========= ================================================= =========== =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Construct Deadline supervision class              Deactivated
///     2     Supervised Process activeFG[0] Initializing       Ok          activation:1ms
///     3     Supervised Process activeFG[0] kRunning           Ok          1ms
///     4     Supervised Process activeFG[1] kRunning           Ok          1ms
///     5     Supervised Process activeFG[0] Terminated         Deactivated deactivation:7ms
///     6     Supervised Process activeFG[1] Terminated         Deactivated 7ms
///     7     Supervised Process activeFG[1] kRunning           Ok          activation:11ms
/// ========= ================================================= =========== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243)
{
    // Step 1: Construct
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(0));

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);

    // Step 2: Supervised Process activeFG[0] Initializing
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::init, (1 * 1000 * 1000));
    expectEvaluation((2 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (1 * 1000 * 1000));

    // Step 3: Supervised Process activeFG[0] kRunning
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (3 * 1000 * 1000), false);
    expectEvaluation((4 * 1000 * 1000), 1U, 0U);

    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (1 * 1000 * 1000));

    // Step 4: Supervised Process activeFG[1] kRunning
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(1U),
                        ifexm::ProcessState::EProcState::running, (5 * 1000 * 1000), false);
    expectEvaluation((6 * 1000 * 1000), 1U, 0U);

    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (1 * 1000 * 1000));

    // Step 5: Supervised Process activeFG[0] Terminated
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (7 * 1000 * 1000));
    expectEvaluation((8 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (7 * 1000 * 1000));

    // Step 6: Supervised Process activeFG[1] Terminated
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(1U),
                        ifexm::ProcessState::EProcState::sigterm, (9 * 1000 * 1000), false);
    expectEvaluation((10 * 1000 * 1000), 1U, 0U);

    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (7 * 1000 * 1000));

    // Step 7: Supervised Process activeFG[1] kRunning
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(1U),
                        ifexm::ProcessState::EProcState::running, (11 * 1000 * 1000));
    expectEvaluation((12 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (11 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify activation and deactivation in same cycle and adjacent cycle**
///
/// ========= ================================================================== =========================
/// Test Step         Description                                                getStatus, getTimestamp
/// ========= ================================================================== =========================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Report min error: Activation and deactivation in same cycle        OK, Expired, Deactivated,
///                                                                              deactivation:16ms
///     2     Report max error: Activation and deactivation in same cycle        OK, Expired, Deactivated,
///                                                                              deactivation:56ms
///     3     Report max error: Activation in last cycle and deactivation        OK, Expired, Deactivated,
///           current cycle                                                      deactivation:96ms
///     4     Report max error: Multiple activation and deactivation in same     OK, Expired, Deactivated,
///           cycle                                                              OK, Expired, Deactivated,
///                                                                              deactivation:140ms
/// ========= ================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243_Extended)
{
    // Construct
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(0));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);

    // Step 1: Report min error: Activation and deactivation in same cycle
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (12 * 1000 * 1000), kTargetCheckpoint, false);
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (16 * 1000 * 1000));
    expectEvaluation((20 * 1000 * 1000), 1U, 3U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (16 * 1000 * 1000));

    // Step 2: Report max error: Activation and deactivation in same cycle
    // Consider checkpoints after deactivation event.
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (30 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (40 * 1000 * 1000), kSourceCheckpoint, false);
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (56 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (52 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((60 * 1000 * 1000), 1U, 3U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED", "2 ms after"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (56 * 1000 * 1000));

    // Step 3: Report max error: Activation in last cycle and deactivation in current cycle.
    // Consider checkpoints after deactivation event.
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (70 * 1000 * 1000));
    expectEvaluation((71 * 1000 * 1000), 1U, 1U);
    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    expectReportCheckpoint(deadlineSupervision0, (80 * 1000 * 1000), kSourceCheckpoint, false);
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (96 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (92 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((100 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "2 ms after"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (96 * 1000 * 1000));

    // Step 4: Report max error: Multiple activation and deactivation in same cycle
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (101 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (102 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (114 * 1000 * 1000), kTargetCheckpoint, false);
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (116 * 1000 * 1000));
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (120 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (122 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (136 * 1000 * 1000), kTargetCheckpoint, false);
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (140 * 1000 * 1000));
    expectEvaluation((145 * 1000 * 1000), 1U, 6U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"},
                                   {"WARNING", "EXPIRED", "2 ms after"},
                                   {"DEBUG", "DEACTIVATED"},
                                   {"DEBUG", "OK"},
                                   {"WARNING", "EXPIRED", "4 ms after"},
                                   {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (140 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify target checkpoint in next cycle**
///
/// ========= ================================================ ============== =================
/// Test Step Description                                      getStatus()    getTimestamp()
/// ========= ================================================ ============== =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Report source in cycle 1                          OK            activation:1ms
///     2     Report target within max deadline in cycle 2,
///           Report another source in cycle 2                  OK            target:20ms
///     3     Report target beyond max deadline in cycle 3      Expired       target:37ms
/// ========= ================================================ ============== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00294_TargetInNextCycle)
{
    supervision::Deadline deadlineSupervision(deadlineSupervisionCfgs.at(0));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report source in cycle 1
    expectProcessUpdate(deadlineSupervision, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectEvaluation((15 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (1 * 1000 * 1000));

    // *** Step2: Report target and source in cycle 2
    expectReportCheckpoint(deadlineSupervision, (20 * 1000 * 1000), kTargetCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (25 * 1000 * 1000), kSourceCheckpoint, false);
    expectEvaluation((30 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (20 * 1000 * 1000));

    // *** Step3: Report target in cycle 3
    expectReportCheckpoint(deadlineSupervision, (37 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((40 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), ((35 * 1000 * 1000) + 1));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Target checkpoint not reached**
///
/// ========= ============================================== ============== =================
/// Test Step Description                                     getStatus()   getTimestamp()
/// ========= ============================================== ============== =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Don't report target within maxDeadline          Expired       target:20ms+1ns
/// ========= ============================================== ============== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00228_TargetNotReached)
{
    supervision::Deadline deadlineSupervision(deadlineSupervisionCfgs.at(0));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Don't report target in maxDeadline
    expectProcessUpdate(deadlineSupervision, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectEvaluation((25 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), ((20 * 1000 * 1000) + 1));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Source reported two or more times**
///
/// ========= =============================================== ================= =================
/// Test Step Description                                      getStatus()      getTimestamp()
/// ========= =============================================== ================= =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Report source twice before target                Expired          source:11ms
///     2     Report source 4 times before target              Expired          11ms
/// ========= =============================================== ================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00229_SourceTwoOrMoreTimes)
{
    supervision::Deadline deadlineSupervision(deadlineSupervisionCfgs.at(0));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report source twice before target
    expectProcessUpdate(deadlineSupervision, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (11 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (20 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((21 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (11 * 1000 * 1000));

    // *** Step2: Report source 4 times before target
    expectReportCheckpoint(deadlineSupervision, (31 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (32 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (33 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (34 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (43 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((44 * 1000 * 1000), 1U, 0U);

    // Note: No warning is logged since the deadline supervision is still in EXPIRED state.
    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (11 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report target before source**
///
/// ========= =============================================== ================= =================
/// Test Step Description                                      getStatus()      getTimestamp()
/// ========= =============================================== ================= =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Report target twice before source                Ok               target:11ms,24ms
/// ========= =============================================== ================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00354_TargetbeforeSource)
{
    supervision::Deadline deadlineSupervision(deadlineSupervisionCfgs.at(0));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report target twice before source
    expectProcessUpdate(deadlineSupervision, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision, (10 * 1000 * 1000), kTargetCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (11 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((12 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (11 * 1000 * 1000));

    expectReportCheckpoint(deadlineSupervision, (17 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (24 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((25 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (24 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report checkpoint which is neither target or source**
///
/// ========= ======================================================= ================= =================
/// Test Step Description                                             getStatus()       getTimestamp()
/// ========= ======================================================= ================= =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Report 2 checkpoints that are neither target nor source  Ok               activation:1ms
/// ========= ======================================================= ================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00299_NeitherTargetNorSource)
{
    supervision::Deadline deadlineSupervision(deadlineSupervisionCfgs.at(0));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report 2 checkpoints that are neither target nor source
    expectProcessUpdate(deadlineSupervision, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision, (10 * 1000 * 1000), kUnknownCheckpoint1, false);
    expectReportCheckpoint(deadlineSupervision, (17 * 1000 * 1000), kUnknownCheckpoint2, false);
    expectEvaluation((18 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (1 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Min Deadline disabled**
///
/// ========= ================================================================================= =================
/// Test Step Description                                                                        status,timestamp
/// ========= ================================================================================= =================
///   Setup   Used configuration deadlineSupervisionCfgs[2]
///     1     MinDeadline Enabled: Report source and target within the same absolute timestamp   Expired,
///                                                                                              target:10ms
///   Setup   Used configuration deadlineSupervisionCfgs[3]
///     2     MinDeadline Disabled: Report source and target within the same absolute timestamp  Ok,
///                                                                                              target:10ms
/// ========= ================================================================================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_TPS_MANI_03573_MinDeadlineDisabled)
{
    // *** Step1: MinDeadline Enabled - Report source and target within the same absolute timestamp
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(2));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (10 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((11 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (10 * 1000 * 1000));

    // *** Step2: MinDeadline Disabled - Report source and target within the same absolute timestamp
    supervision::Deadline deadlineSupervision1(deadlineSupervisionCfgs.at(3));
    deadlineSupervision1.attachObserver(*supervision::s_mockLocal_p);

    expectProcessUpdate(deadlineSupervision1, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision1, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision1, (10 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((11 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision1.getTimestamp(), (10 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Max Deadline disabled**
///
/// ========= ================================================================== ===================
/// Test Step Description                                                        status,timestamp
/// ========= ================================================================== ===================
///   Setup   Used configuration deadlineSupervisionCfgs[4]
///     1     Report source only and evaluate after maximum possible time value  Ok,
///                                                                              target:UINT64_MAX-1
/// ========= ================================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_TPS_MANI_03574_MaxDeadlineDisabled)
{
    // *** Step1: Report source only and evaluate after maximum possible time value
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(4));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (UINT64_MAX - 1), kTargetCheckpoint, false);
    expectEvaluation(UINT64_MAX, 1U, 1U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (UINT64_MAX - 1));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Construction**
///
/// ========= ================================================ ==============
/// Test Step Description                                       getStatus()
/// ========= ================================================ ==============
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Verify normal initialization                      deactivated
/// ========= ================================================ ==============
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyConstruction)
{
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(0));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // *** Step 1: Verify normal initialization
    EXPECT_STREQ(deadlineSupervision0.getConfigName(), "DeadlineSupervision0");
    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Data Loss event**
///
/// ========= ============================================================================= ====================
/// Test Step Description                                                                    status, timestamp
/// ========= ============================================================================= ====================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Deadline0: Report data loss event via checkpoint                               Expired,
///                                                                                          data_loss:10ms
///     2     Deadline0: Report data loss event via checkpoint a 2nd time (no message log)   Expired,
///                                                                                          data_loss:21ms
///     3     Deadline0: Report checkpoints without data loss (retain old state)             Expired,
///                                                                                          data_loss:21ms
///     4     Deadline1: Report too many checkpoints (History buffer overflow)               Expired,
///           Note: Sync event also fails.                                                   data_loss:1ms
///     5     Deadline1: Report checkpoints without data loss (retain old state)             Expired,
///                                                                                          data_loss:1ms
///     6     Deadline2: Simulate invalid system clock                                       Expired,
///                                                                                          data_loss:0.5ms,2ms
/// ========= ============================================================================= ====================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyDataLossEvent)
{
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(0));
    supervision::Deadline deadlineSupervision1(deadlineSupervisionCfgs.at(0));
    supervision::Deadline deadlineSupervision2(deadlineSupervisionCfgs.at(0));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);
    deadlineSupervision1.attachObserver(*supervision::s_mockLocal_p);
    deadlineSupervision2.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report data loss event via checkpoint
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (10 * 1000 * 1000), kSourceCheckpoint, false, true);
    expectEvaluation((11 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (10 * 1000 * 1000));

    // *** Step2: Report data loss event via checkpoint a 2nd time (no message log)
    expectReportCheckpoint(deadlineSupervision0, (21 * 1000 * 1000), kSourceCheckpoint, false, true);
    expectEvaluation((22 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (21 * 1000 * 1000));

    // *** Step3: Report checkpoints without data loss
    expectReportCheckpoint(deadlineSupervision0, (32 * 1000 * 1000), kSourceCheckpoint, false, false);
    expectReportCheckpoint(deadlineSupervision0, (40 * 1000 * 1000), kTargetCheckpoint, false, false);
    expectEvaluation((41 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (21 * 1000 * 1000));

    // *** Step4: Report too many checkpoints (History buffer overflow)
    expectEvaluation((1 * 1000 * 1000), 1U, 0U);
    logCheck.capture();
    deadlineSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    // Try to fill history buffer with 21 checkpoints: activation + 20 checkpoints (maximum 20)
    expectProcessUpdate(deadlineSupervision1, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    for (uint8_t report{0}; report < 10; report++)
    {
        expectReportCheckpoint(deadlineSupervision1, ((10 * 1000 * 1000) + ((report + 1) * 10 * 1000 * 1000)),
                               kSourceCheckpoint, false);
        expectReportCheckpoint(deadlineSupervision1, ((18 * 1000 * 1000) + ((report + 1) * 10 * 1000 * 1000)),
                               kTargetCheckpoint, false);
    }
    expectEvaluation((120 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision1.getTimestamp(), (1 * 1000 * 1000));

    // *** Step5: Report checkpoints without data loss
    expectReportCheckpoint(deadlineSupervision1, (130 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision1, (138 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((139 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision1.getTimestamp(), (1 * 1000 * 1000));

    // *** Step6: Simulate invalid monotonic system clock
    // 6.1 Trigger first clock error. Error is logged for first error.
    expectEvaluation((5000 * 1000), 1U, 0U);
    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    expectProcessUpdate(deadlineSupervision2, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    // Trigger clock error
    expectReportCheckpoint(deadlineSupervision2, (0 * 1000 * 1000), kSourceCheckpoint, false, true);
    expectEvaluation((2 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (5000 * 1000));

    // 6.2 Trigger second clock error. Error is not logged for second error.
    // Trigger second clock error
    expectReportCheckpoint(deadlineSupervision2, (0 * 1000 * 1000), kSourceCheckpoint, false, true);
    expectEvaluation((3 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (2 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss event from history buffer overflow**
///
/// ========= ============================================================ ==================== =================
/// Test Step Description                                                   getStatus()         getTimestamp()
/// ========= ============================================================ ==================== =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Report correct deadline.                                      OK                  target:15ms
///     2     Report history buffer overflow via activation checkpoint.     Expired             data_loss:18ms
///     3     Restart process. Report correct deadline.                     DEACTIVATED,OK      target:55ms
///     4     Report history buffer overflow via deactivation checkpoint.   Expired             data_loss:60ms
///     5     Restart process. Report correct deadline.                     DEACTIVATED,OK      target:110ms
///     6     Report history buffer overflow via sync checkpoint.           Expired             data_loss:115ms
/// ========= ============================================================ ==================== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyDataLossEventHistoryBufferOverflow)
{
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(0));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report correct deadline
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (15 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((18 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (15 * 1000 * 1000));

    // *** Step2: Report data loss event via activation checkpoint
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (19 * 1000 * 1000));
    for (uint8_t cycle{0}; cycle < 19; cycle++)
    {
        expectReportCheckpoint(deadlineSupervision0, ((20 + cycle) * 1000 * 1000), kUnknownCheckpoint1, false);
    }
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (41 * 1000 * 1000));
    expectEvaluation((42 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "History Buffer Overflow"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (18 * 1000 * 1000));

    // *** Step3: Report correct deadline
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), 99, ifexm::ProcessState::EProcState::sigterm,
                        (45 * 1000 * 1000), false);
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (46 * 1000 * 1000));
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (47 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (50 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (55 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((60 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (55 * 1000 * 1000));

    // *** Step4: Report data loss event via deactivation checkpoint
    for (uint8_t cycle{0}; cycle < 20; cycle++)
    {
        expectReportCheckpoint(deadlineSupervision0, ((65 + cycle) * 1000 * 1000), kUnknownCheckpoint1, false);
    }
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (90 * 1000 * 1000));
    expectEvaluation((95 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "History Buffer Overflow"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (60 * 1000 * 1000));

    // *** Step5: Report correct deadline
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (100 * 1000 * 1000));
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (101 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision0, (105 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (110 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((115 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (110 * 1000 * 1000));

    // *** Step6: Report data loss event via sync checkpoint
    for (uint8_t cycle{0}; cycle < 20; cycle++)
    {
        expectReportCheckpoint(deadlineSupervision0, ((120 + cycle) * 1000 * 1000), kUnknownCheckpoint1, false);
    }
    expectEvaluation((145 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "History Buffer Overflow"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (115 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify time sorting buffer**
///
/// ========= ========================================================================= ==================
/// Test Step Description                                                                status,timestamp
/// ========= ========================================================================= ==================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Simulate reporting of checkpoints from different SupervisedEntities        Ok, target:48ms
/// ========= ========================================================================= ==================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyTimeSortingBuffer)
{
    supervision::Deadline deadlineSupervision0(deadlineSupervisionCfgs.at(0));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Simulate reporting of checkpoints from different SupervisedEntities
    expectProcessUpdate(deadlineSupervision0, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    // Report target twice (SupervisedEntity B)
    expectReportCheckpoint(deadlineSupervision0, (18 * 1000 * 1000), kTargetCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (48 * 1000 * 1000), kTargetCheckpoint, false);
    // Report source twice (SupervisedEntity A)
    // Go back in history and report source before target
    expectReportCheckpoint(deadlineSupervision0, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision0, (40 * 1000 * 1000), kSourceCheckpoint, false);
    expectEvaluation((50 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (48 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify transitions not covered by requirement based testing**
///
/// ========= ================================================== =========== =================
/// Test Step Description                                        getStatus() getTimestamp()
/// ========= ================================================== =========== =================
///   Setup   Used configuration deadlineSupervisionCfgs[1]
///     1     Verify initial state                               Deactivated
///     2     Supervised Process activeFG[0] kRunning            Ok          target:18ms
///     3     Report target 3 ms too early                       Expired     target:23ms
///     4     Supervised Process activeFG[0] terminated          Deactivated deactivation:28ms
/// ========= ================================================== =========== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_SWS_PHM_00240)
{
    supervision::Deadline deadlineSupervision(deadlineSupervisionCfgs.at(1));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // 1. Verify initial state
    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::deactivated);

    // 2. Supervised Process activeFG[0] kRunning
    expectProcessUpdate(deadlineSupervision, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (18 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((19 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (18 * 1000 * 1000));

    // 3. Report target 3 ms too early
    expectReportCheckpoint(deadlineSupervision, (20 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (23 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((24 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (23 * 1000 * 1000));

    // 4. Supervised Process activeFG[0] terminated
    expectProcessUpdate(deadlineSupervision, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (28 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision, (30 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision, (38 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((39 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (28 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the consistency of deadline supervision for process terminations **
///
/// ========= =================================================================== ============== =================
/// Test Step Description                                                         Expect         status,timestamp
/// ========= =================================================================== ============== =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Verify initial state                                                               Deactivated
///     2     "Process1" is kRunning and activeFG[0]                                             Ok,
///                                                                                              activation:1ms
///     3     Report source, "Process1" is terminated, report target (max error)                 Deactivated,
///                                                                                              deactivation:11ms
///   Setup   Used configuration deadlineSupervisionCfgs[5]
///     4     Verify initial state                                                               Deactivated
///     5     "Process1" and "Process2" are kRunning and activeFG[0]                             Ok,
///                                                                                              activation:2ms
///     6     Report source, "Process1" terminated, report target (max error)                    Deactivated,
///                                                                                              deactivation:11ms
///     7     Report source, "Process2" terminated, report target (max error)     Checkp.ignored Deactivated,
///                                                                                              deactivation:11ms
///     8     Report source, "Process1" running, report target (max error)        Source ignored Deactivated,
///                                                                                              deactivation:11ms
///     9     Report source, "Process2" running, report target (max error)                       Ok,
///                                                                                              target:46ms
///    10     Report source, report target (no error), "Process2" is terminated                  Deactivated,
///                                                                                              target:56ms
///    11     "Process2" is running, Report source, report target (no error),                    Ok,
///                                                                                              target:66ms,
///           Report source, report target (max error), "Process2" is terminated                 Expired,
///                                                                                              Deactivated,
///                                                                                              deactivation:86ms
/// ========= =================================================================== ============== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyTermination)
{
    // 1
    supervision::Deadline deadlineSupervision1(deadlineSupervisionCfgs.at(0));
    deadlineSupervision1.attachObserver(*supervision::s_mockLocal_p);

    ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::deactivated);

    // 2
    expectProcessUpdate(deadlineSupervision1, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectEvaluation((2 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision1.getTimestamp(), (1 * 1000 * 1000));

    // 3
    expectReportCheckpoint(deadlineSupervision1, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectProcessUpdate(deadlineSupervision1, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (11 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision1, (16 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((17 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision1.getTimestamp(), (11 * 1000 * 1000));

    // 4
    supervision::Deadline deadlineSupervision2(deadlineSupervisionCfgs.at(5));
    deadlineSupervision2.attachObserver(*supervision::s_mockLocal_p);

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);

    // 5
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000), false);
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(1U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (2 * 1000 * 1000), true);
    expectEvaluation((3 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (2 * 1000 * 1000));

    // 6
    expectReportCheckpoint(deadlineSupervision2, (10 * 1000 * 1000), kSourceCheckpoint, false);
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (11 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision2, (16 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((17 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (11 * 1000 * 1000));

    // 7
    expectReportCheckpoint(deadlineSupervision2, (20 * 1000 * 1000), kSourceCheckpoint, true);
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(1U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (21 * 1000 * 1000), false);
    expectReportCheckpoint(deadlineSupervision2, (26 * 1000 * 1000), kTargetCheckpoint, true);
    expectEvaluation((27 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (11 * 1000 * 1000));

    // 8
    expectReportCheckpoint(deadlineSupervision2, (30 * 1000 * 1000), kSourceCheckpoint, true);
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (31 * 1000 * 1000), false);
    expectReportCheckpoint(deadlineSupervision2, (36 * 1000 * 1000), kTargetCheckpoint, true);
    expectEvaluation((37 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (11 * 1000 * 1000));

    // 9
    expectReportCheckpoint(deadlineSupervision2, (40 * 1000 * 1000), kSourceCheckpoint, true);
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(1U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (41 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision2, (46 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((47 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (46 * 1000 * 1000));

    // 10
    expectReportCheckpoint(deadlineSupervision2, (50 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision2, (55 * 1000 * 1000), kTargetCheckpoint, false);
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(1U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (56 * 1000 * 1000));
    expectEvaluation((57 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (56 * 1000 * 1000));

    // 11
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(1U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (60 * 1000 * 1000));
    expectReportCheckpoint(deadlineSupervision2, (61 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision2, (66 * 1000 * 1000), kTargetCheckpoint, false);
    expectEvaluation((67 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (66 * 1000 * 1000));

    expectReportCheckpoint(deadlineSupervision2, (70 * 1000 * 1000), kSourceCheckpoint, false);
    expectReportCheckpoint(deadlineSupervision2, (85 * 1000 * 1000), kTargetCheckpoint, false);
    expectProcessUpdate(deadlineSupervision2, refProcesses2.at(1U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::sigterm, (86 * 1000 * 1000));
    expectEvaluation((87 * 1000 * 1000), 1U, 2U);

    logCheck.capture();
    deadlineSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision2.getTimestamp(), (86 * 1000 * 1000));
}

class DeadlineCorruptData : public supervision::Deadline
{
public:
    DeadlineCorruptData(supervision::DeadlineSupervisionCfg& f_config) : Deadline(f_config)
    {
    }

    void forceStatus(uint32_t f_state)
    {
        deadlineStatus = static_cast<EStatus>(f_state);
    }
};

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data corruption of deadlineStatus (Default Switch case)**
///
/// ========= ================================================== =========== =================
/// Test Step Description                                        getStatus() getTimestamp()
/// ========= ================================================== =========== =================
///   Setup   Used configuration deadlineSupervisionCfgs[0]
///     1     Activate Deadline Supervision                      Ok          activation:1ms
///     2     Force data corruption of deadlineStatus            Expired     data_loss:2ms
/// ========= ================================================== =========== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyDataCorruption)
{
    DeadlineCorruptData deadlineSupervision(deadlineSupervisionCfgs.at(0));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // 1
    expectProcessUpdate(deadlineSupervision, refProcesses1.at(0U), activeFunctionGroupStateIds.at(0U),
                        ifexm::ProcessState::EProcState::running, (1 * 1000 * 1000));
    expectEvaluation((2 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (1 * 1000 * 1000));

    // 2
    expectEvaluation((10 * 1000 * 1000), 1U, 1U);

    deadlineSupervision.forceStatus(1234);  // Force Data Corruption
    logCheck.capture();
    deadlineSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (2 * 1000 * 1000));
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();

    delete[] ifappl::s_mockCheckpointObserverArray_p;
    delete ifexm::s_mockProcessState_p;
    delete supervision::s_mockLocal_p;

    return testResult;
}
