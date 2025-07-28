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
#include "bosch/vrte/saf/supervision/Alive.hpp"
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
using ::testing::Exactly;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;

namespace tests
{

namespace unittests
{

static uint64_t s_time{0};
uint64_t returnTime()
{
    return s_time;
}

/// @brief Unit Test of class Alive
///
/// @page AliveUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Alive_UT
///     :id: TS_CLASS_SUPERVISION-ALIVE
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION,
///         DD_DATA_LOSS_EVENT,
///         ASWS_HM_00098
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Alive Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a binary test level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for class Alive.
///
///     **Test cases**
///
///         Common configurations:
///
///         | aliveSupervisionCfgs[0]
///         |     Name: "AliveSupervision0"
///         |     Buffer size: 50
///         |     aliveReferenceCycle: 100
///         |     minAliveIndications: 6
///         |     maxAliveIndications: 11
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: false
///         |     failedCyclesTolerance: 0
///         |     refFunctionGroupStates: [10, 42]
///         | aliveSupervisionCfgs[1]
///         |     Name: "AliveSupervision1"
///         |     Buffer size: 50
///         |     aliveReferenceCycle: 100
///         |     minAliveIndications: 6
///         |     maxAliveIndications: 11
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: false
///         |     failedCyclesTolerance: 9
///         |     refFunctionGroupStates: [10, 42]
///         | aliveSupervisionCfgs[2]
///         |     Name: "AliveSupervision2"
///         |     Buffer size: 50
///         |     aliveReferenceCycle: 100
///         |     minAliveIndications: 6
///         |     maxAliveIndications: 11
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: false
///         |     failedCyclesTolerance: 2
///         |     refFunctionGroupStates: [10, 42]
///         | aliveSupervisionCfgs[3]
///         |     Name: "AliveSupervision3"
///         |     Buffer size: 50
///         |     aliveReferenceCycle: 100
///         |     minAliveIndications: 6
///         |     maxAliveIndications: 11
///         |     isMinCheckDisabled: false
///         |     isMaxCheckDisabled: false
///         |     failedCyclesTolerance: 1
///         |     refFunctionGroupStates: [10, 42]
///
///     .. doxygenpage:: AliveUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class Alive_UT : public ::testing::Test
{
public:
    Alive_UT()
    {
        supervision::AliveSupervisionCfg aliveSupervisionCfg0(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds);
        aliveSupervisionCfg0.cfgName_p = "AliveSupervision0";
        aliveSupervisionCfg0.aliveReferenceCycle = 100 * 1000 * 1000;  // 100ms
        aliveSupervisionCfg0.minAliveIndications = 6;
        aliveSupervisionCfg0.maxAliveIndications = 11;
        aliveSupervisionCfg0.isMinCheckDisabled = false;
        aliveSupervisionCfg0.isMaxCheckDisabled = false;
        aliveSupervisionCfg0.failedCyclesTolerance = 0;
        aliveSupervisionCfg0.checkpointBufferSize = 50;

        aliveSupervisionCfgs.push_back(aliveSupervisionCfg0);

        supervision::AliveSupervisionCfg aliveSupervisionCfg1(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds);
        aliveSupervisionCfg1.cfgName_p = "AliveSupervision1";
        aliveSupervisionCfg1.aliveReferenceCycle = 100 * 1000 * 1000;  // 100ms
        aliveSupervisionCfg1.minAliveIndications = 6;
        aliveSupervisionCfg1.maxAliveIndications = 11;
        aliveSupervisionCfg1.isMinCheckDisabled = false;
        aliveSupervisionCfg1.isMaxCheckDisabled = false;
        aliveSupervisionCfg1.failedCyclesTolerance = 9;
        aliveSupervisionCfg1.checkpointBufferSize = 50;

        aliveSupervisionCfgs.push_back(aliveSupervisionCfg1);

        supervision::AliveSupervisionCfg aliveSupervisionCfg2(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds);
        aliveSupervisionCfg2.cfgName_p = "AliveSupervision2";
        aliveSupervisionCfg2.aliveReferenceCycle = 100 * 1000 * 1000;  // 100ms
        aliveSupervisionCfg2.minAliveIndications = 6;
        aliveSupervisionCfg2.maxAliveIndications = 11;
        aliveSupervisionCfg2.isMinCheckDisabled = false;
        aliveSupervisionCfg2.isMaxCheckDisabled = false;
        aliveSupervisionCfg2.failedCyclesTolerance = 2;
        aliveSupervisionCfg2.checkpointBufferSize = 50;

        aliveSupervisionCfgs.push_back(aliveSupervisionCfg2);

        supervision::AliveSupervisionCfg aliveSupervisionCfg3(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds);
        aliveSupervisionCfg3.cfgName_p = "AliveSupervision3";
        aliveSupervisionCfg3.aliveReferenceCycle = 100 * 1000 * 1000;  // 100ms
        aliveSupervisionCfg3.minAliveIndications = 6;
        aliveSupervisionCfg3.maxAliveIndications = 11;
        aliveSupervisionCfg3.isMinCheckDisabled = false;
        aliveSupervisionCfg3.isMaxCheckDisabled = false;
        aliveSupervisionCfg3.failedCyclesTolerance = 1;
        aliveSupervisionCfg3.checkpointBufferSize = 50;

        aliveSupervisionCfgs.push_back(aliveSupervisionCfg3);
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~Alive_UT()
    {
    }

    void expectProcessStateUpdate(supervision::Alive& f_alive_r, ifexm::ProcessState::EProcState f_state,
                                  int16_t f_functionGroupState, timers::NanoSecondType f_timestampNanoSec,
                                  bool f_pushCheckpoint = true)
    {
        timers::mockReturnValueGetMonotonicSystemClock = f_timestampNanoSec;
        EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(f_state));
        if ((ifexm::ProcessState::EProcState::running == f_state) ||
            (ifexm::ProcessState::EProcState::sigterm == f_state))
        {
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState())
                .Times(1)
                .WillOnce(Return(f_functionGroupState));
            if (f_pushCheckpoint)
            {
                EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(1).WillOnce(Return(f_timestampNanoSec));
                EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], pushData(_)).Times(1);
            }
        }
        f_alive_r.updateData(*ifexm::s_mockProcessState_p);
    }

    void expectCheckpointUpdate(supervision::Alive& f_alive_r, uint16_t f_amount, bool f_isDataLoss,
                                uint64_t f_startNanoSec, uint64_t f_delayNanoSec)
    {
        timers::mockReturnValueGetMonotonicSystemClock = f_startNanoSec;
        s_time = f_startNanoSec;
        EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent())
            .Times(f_amount)
            .WillRepeatedly(Return(f_isDataLoss));
        for (uint16_t repeat{0}; repeat < f_amount; repeat++)
        {
            EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).WillRepeatedly(Invoke(returnTime));
            f_alive_r.updateData(ifappl::s_mockCheckpointObserverArray_p[0]);
            s_time += f_delayNanoSec;
        }
    }

    void expectEvaluation(timers::NanoSecondType f_timestampNanoSec, uint16_t f_numPushData, uint16_t f_numUpdateData)
    {
        timers::mockReturnValueGetMonotonicSystemClock = f_timestampNanoSec;
        if (f_numPushData > 0)
        {
            EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], pushData(_)).Times(f_numPushData);
        }
        if (f_numUpdateData > 0)
        {
            EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(f_numUpdateData);
        }
    }

    ara::core::Vector<int16_t> activeFunctionGroupStateIds{10, 42};
    ara::core::Vector<supervision::AliveSupervisionCfg> aliveSupervisionCfgs;
    test::LogCheck logCheck;
};

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Alive indication min max range and Alive reference cycle**
///
/// ========= ===================================================================== =========== =================
/// Test Step         Description                                                   getStatus() getTimestamp()
/// ========= ===================================================================== =========== =================
///   Setup   Alive0, Alive1, Alive2, Alive3 used config aliveSupervisionCfgs[0]
///     1     Alive0: Report too less indications within the reference cycle
///           (first checkpoint:10ms)                                               Expired     refCycleEnd:110ms
///     2     Alive1: Report minimum allowed indications within the reference cycle
///           (first checkpoint:10ms)                                               Ok          refCycleEnd:110ms
///     3     Alive2: Report maximum allowed indications within the reference cycle
///           (first checkpoint:10ms)                                               Ok          refCycleEnd:110ms
///     4     Alive3: Report too many indications within the reference cycle
///           (first checkpoint:10ms)                                               Expired     refCycleEnd:110ms
/// ========= ===================================================================== =========== =================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, ReqBasedTest_ASWS_HM_00074)
{
    auto cfgNr{0};
    supervision::Alive aliveSupervision0(aliveSupervisionCfgs.at(cfgNr));
    supervision::Alive aliveSupervision1(aliveSupervisionCfgs.at(cfgNr));
    supervision::Alive aliveSupervision2(aliveSupervisionCfgs.at(cfgNr));
    supervision::Alive aliveSupervision3(aliveSupervisionCfgs.at(cfgNr));
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision1.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision2.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision3.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{aliveSupervisionCfgs.at(cfgNr).aliveReferenceCycle};

    // Step 1: Report too less indications (5 < minAliveIndications)
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 5, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle + 1), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (110 * 1000 * 1000));

    // Step 2: Report minimum allowed indications (6 = minAliveIndications)
    expectProcessStateUpdate(aliveSupervision1, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision1, 5, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    // Report last checkpoint exactly at alive reference cycle.
    expectCheckpointUpdate(aliveSupervision1, 1, false, (110 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle), 2U, 1U);

    logCheck.capture();
    aliveSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision1.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision1.getTimestamp(), (110 * 1000 * 1000));

    // Step 3: Report maximum allowed indications (11 = maxAliveIndications)
    expectProcessStateUpdate(aliveSupervision2, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision2, 10, false, (10 * 1000 * 1000), (8 * 1000 * 1000));
    // Report last checkpoint exactly at alive reference cycle.
    expectCheckpointUpdate(aliveSupervision2, 1, false, (110 * 1000 * 1000), (8 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle), 2U, 1U);

    logCheck.capture();
    aliveSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision2.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision2.getTimestamp(), (110 * 1000 * 1000));

    // Step 4: Report too many indications (12 > maxAliveIndications)
    expectProcessStateUpdate(aliveSupervision3, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision3, 12, false, (10 * 1000 * 1000), (8 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle), 2U, 2U);

    logCheck.capture();
    aliveSupervision3.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision3.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision3.getTimestamp(), (110 * 1000 * 1000));
}

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: No minimum and maximum alive supervision**
///
/// ========= ===================================================================== =========== =================
/// Test Step         Description                                                   getStatus() getTimestamp()
/// ========= ===================================================================== =========== =================
///     1     | Check for minimum alive indication is disabled.                     Ok          refCycleEnd:110ms
///           | Name: "AliveSupervision1"
///           | aliveReferenceCycle: 100
///           | minAliveIndications: 10, maxAliveIndications: 11
///           | isMinCheckDisabled: true, isMaxCheckDisabled: false
///           | failedCyclesTolerance: 0
///           | refFunctionGroupStates: [0]
///           | NOTE: If minimum check is disabled, minAliveIndications is 0 in the
///           | normal configuration. In order to ensure that minimum alive
///           | supervision is disabled mainly via disabling flag,
///           | minAliveIndications is set to 10.
///           | (first checkpoint:10ms)
///     2     | Check for maximum alive indication is disabled.                      Ok         refCycleEnd:110ms
///           | Name: "AliveSupervision2"
///           | aliveReferenceCycle: 100
///           | minAliveIndications: 3, maxAliveIndications: 10
///           | isMinCheckDisabled: false, isMaxCheckDisabled: true
///           | failedCyclesTolerance: 0
///           | refFunctionGroupStates: [0]
///           | NOTE: TPS_MANI_03576 cannot be completely verified due to
///           | an issue for INF in AUTOSAR specification.
///           | (first checkpoint:10ms)
/// ========= ===================================================================== =========== =================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, ReqBasedTest_TPS_MANI_03575_and_03576)
{
    ara::core::Vector<int16_t> refFunctionGroupStateIds{0};
    supervision::AliveSupervisionCfg aliveSupervisionCfg(ifappl::s_mockCheckpointObserverArray_p[0],
                                                         refFunctionGroupStateIds);

    // Step 1: TPS_MANI_03575: No minimum alive supervision (min alive indications = 10)
    aliveSupervisionCfg.cfgName_p = "AliveSupervision1";
    aliveSupervisionCfg.aliveReferenceCycle = 100 * 1000 * 1000;  // 100ms
    aliveSupervisionCfg.minAliveIndications = 10;
    aliveSupervisionCfg.maxAliveIndications = 11;
    aliveSupervisionCfg.isMinCheckDisabled = true;
    aliveSupervisionCfg.isMaxCheckDisabled = false;
    aliveSupervisionCfg.failedCyclesTolerance = 0;
    aliveSupervisionCfg.checkpointBufferSize = 20;

    supervision::Alive aliveSupervision1(aliveSupervisionCfg);
    aliveSupervision1.attachObserver(*supervision::s_mockLocal_p);

    expectProcessStateUpdate(aliveSupervision1, ifexm::ProcessState::EProcState::running,
                             refFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision1, 5, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + aliveSupervisionCfg.aliveReferenceCycle + 1), 2U, 1U);

    logCheck.capture();
    aliveSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision1.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision1.getTimestamp(), (110 * 1000 * 1000));

    // Step 2: TPS_MANI_03576: No maximum alive supervision (max alive indications = 10)
    aliveSupervisionCfg.cfgName_p = "AliveSupervision2";
    aliveSupervisionCfg.aliveReferenceCycle = 100 * 1000 * 1000;  // 100ms
    aliveSupervisionCfg.minAliveIndications = 3;
    aliveSupervisionCfg.maxAliveIndications = 10;
    aliveSupervisionCfg.isMinCheckDisabled = false;
    aliveSupervisionCfg.isMaxCheckDisabled = true;
    aliveSupervisionCfg.failedCyclesTolerance = 0;
    aliveSupervisionCfg.checkpointBufferSize = 30;

    supervision::Alive aliveSupervision2(aliveSupervisionCfg);
    aliveSupervision2.attachObserver(*supervision::s_mockLocal_p);

    expectProcessStateUpdate(aliveSupervision2, ifexm::ProcessState::EProcState::running,
                             refFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision2, 20, false, (10 * 1000 * 1000), (4 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + aliveSupervisionCfg.aliveReferenceCycle + 1), 2U, 1U);

    logCheck.capture();
    aliveSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision2.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision2.getTimestamp(), (110 * 1000 * 1000));
}

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify De-/Activation based on Process start / termination**
///
/// ========= ================================================= =============== =========== =================
/// Test Step         Description                               Expected        getStatus() getTimestamp()
/// ========= ================================================= =============== =========== =================
///   Setup   Used configuration aliveSupervisionCfgs[0]
///     1     Construct Alive supervision class                                 Deactivated
///     2     Supervised Process activeFG[0] Initializing                       Deactivated construction:0ms
///     3     Supervised Process activeFG[0] kRunning                           Ok          activation:11ms
///     4     Supervised Process activeFG[1] kRunning                           Ok          11ms
///     5     Supervised Process activeFG[0] Terminating                        Deactivated deactivation:15ms
///     6     Sending Checkpoint updates                        Data is ignored Deactivated 15ms
///     7     Supervised Process activeFG[0] Terminated                         Deactivated 15ms
///     8     Supervised Process activeFG[1] kRunning                           Ok          activation:22ms
/// ========= ================================================= =============== =========== =================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, ReqBasedTest_SWS_PHM_00241_00242_00243)
{
    // Step 1: Construct
    supervision::Alive aliveSupervision0(aliveSupervisionCfgs.at(0));
    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);

    // Step 2: Supervised Process activeFG[0] Initializing
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::init,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000), false);
    expectEvaluation((10 * 1000 * 1000), 1U, 0U);

    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), 0);

    // Step 3: Supervised Process activeFG[0] kRunning
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (11 * 1000 * 1000));
    expectEvaluation((12 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (11 * 1000 * 1000));

    // Step 4: Supervised Process activeFG[1] kRunning
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(1), (13 * 1000 * 1000), false);
    expectEvaluation((14 * 1000 * 1000), 1U, 0U);

    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (11 * 1000 * 1000));

    // Step 5: Supervised Process activeFG[0] Terminating
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (15 * 1000 * 1000));
    expectEvaluation((16 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (15 * 1000 * 1000));

    // Step 6: Sending Checkpoint updates
    timers::mockReturnValueGetMonotonicSystemClock = (17 * 1000 * 1000);
    for (uint8_t count{0U}; count < 20U; count++)
    {
        aliveSupervision0.updateData(ifappl::s_mockCheckpointObserverArray_p[0]);
    }
    expectEvaluation((19 * 1000 * 1000), 1U, 0U);

    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (15 * 1000 * 1000));

    // Step 7: Supervised Process activeFG[0] Terminated
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::off, activeFunctionGroupStateIds.at(0),
                             (20 * 1000 * 1000));
    expectEvaluation((21 * 1000 * 1000), 1U, 0U);

    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (15 * 1000 * 1000));

    // Step 8: Supervised Process activeFG[1] kRunning
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(1), (22 * 1000 * 1000));
    expectEvaluation((23 * 1000 * 1000), 1U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (22 * 1000 * 1000));
}

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify activation and deactivation in same cycle and adjacent cycle**
///
/// ========= ================================================================== =========================
/// Test Step         Description                                                Status, Timestamp
/// ========= ================================================================== =========================
///   Setup   Used configuration aliveSupervisionCfgs[2]
///     1     Report less indications: Activation and deactivation in same cycle OK, Deactivated,
///            (reference cycle is not reached)                                  deactivation:70ms
///     2     Report less indications: Activation and deactivation in same cycle OK, Failed, Deactivated,
///            (reference cycle is reached)                                      deactivation:230ms
///     3     Report less indications: Activation in last cycle and deactivation OK, Failed, Deactivated,
///            current cycle (reference cycle is reached)                        deactivation:370ms
///     4     Report less indications: Multiple activation and deactivation in   OK, Failed, Deactivated,
///           same cycle (reference cycle is reached)                            OK, Failed, Deactivated,
///                                                                              deactivation:670ms
/// ========= ================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, ReqBasedTest_SWS_PHM_00241_00242_00243_Extended)
{
    // Construct
    supervision::Alive aliveSupervision0(aliveSupervisionCfgs.at(2));
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{aliveSupervisionCfgs.at(2).aliveReferenceCycle};

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);

    // Step 1: Report less indications: Activation and deactivation in same cycle (without alive assessment)
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 4, false, (20 * 1000 * 1000), (5 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (70 * 1000 * 1000));
    expectEvaluation(((0 * 1000 * 1000) + refCycle + 1), 1U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (70 * 1000 * 1000));

    // Step 2: Report less indications: Activation and deactivation in same cycle (with alive assessment)
    // Consider checkpoints after deactivation event.
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (110 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 2, false, (120 * 1000 * 1000), (10 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (230 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 2, false, (190 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((120 * 1000 * 1000) + refCycle + (20 * 1000 * 1000)), 2U, 3U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "FAILED", "4 reported"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (230 * 1000 * 1000));

    // Step 3: Report less indications: Activation in last cycle and deactivation in current cycle (with alive
    // assessment) Consider checkpoints after deactivation event.
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (240 * 1000 * 1000));
    expectEvaluation((250 * 1000 * 1000), 1U, 1U);
    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    expectCheckpointUpdate(aliveSupervision0, 2, false, (260 * 1000 * 1000), (10 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (370 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 2, false, (300 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((260 * 1000 * 1000) + refCycle + (20 * 1000 * 1000)), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "4 reported"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (370 * 1000 * 1000));

    // Step 4: Report less indications: Multiple Activation and deactivation events in same cycle (with alive
    // assessment)
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (410 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 3, false, (420 * 1000 * 1000), (10 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (530 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (550 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 4, false, (560 * 1000 * 1000), (10 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (670 * 1000 * 1000));
    expectEvaluation((680 * 1000 * 1000), 3U, 6U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"},
                                   {"WARNING", "FAILED", "3 reported"},
                                   {"DEBUG", "DEACTIVATED"},
                                   {"DEBUG", "OK"},
                                   {"WARNING", "FAILED", "4 reported"},
                                   {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (670 * 1000 * 1000));
}

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify debouncing**
///
/// ========= ========================================================= ============ ===============================
/// Test Step         Description                                       getStatus()  getTimestamp()
/// ========= ========================================================= ============ ===============================
///   Setup   Used configuration aliveSupervisionCfgs[1]
///     1     Correct amount of indication (no debouncing)
///           (first checkpoint:10ms)                                   OK           refCycleEnd:110ms
///     2     Debounce up to limit with too less (no) indications.      Failed       refCycleEnd:
///                                                                                  110ms+refcycle,+refcycle,...
///     3     Decrease debouncing down to 1                             Failed       refCycleEnd:
///                                                                                  1010ms+refcycle,+refcycle,...
///     4     Decrease debouncing down to 0 (switch to kOK)             OK           refCycleEnd:1910ms
///     5     Debounce up to limit with too less (no) indications.      Failed       refCycleEnd:
///                                                                                  1910ms+refcycle,+refcycle,...
///     6     Go above debouncing limit with too less (no) indications. Expired      refCycleEnd:2910ms
///     7     Report checkpoint that should theoretically decrease      Expired
///           debouncing down to 0.                                     (No Healing) refCycleEnd:2910ms
/// ========= ========================================================= ============ ===============================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, ReqBasedTest_ASWS_HM_00075_00079)
{
    auto cfgNr{1};
    supervision::Alive aliveSupervision0(aliveSupervisionCfgs.at(cfgNr));
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{aliveSupervisionCfgs.at(cfgNr).aliveReferenceCycle};

    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));

    // Step 1: kOK - Correct amount of indication (no debouncing)
    expectCheckpointUpdate(aliveSupervision0, 8, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle + 1), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (110 * 1000 * 1000));

    // Step 2: kFailed - Debounce up to limit with too less (no) indications.
    expectEvaluation((110 * 1000 * 1000), 0U, 2U);
    logCheck.capture();
    for (uint16_t cycles{0}; cycles < 9; cycles++)
    {
        expectEvaluation(((110 * 1000 * 1000) + ((cycles + 1) * refCycle) + 1), 2U, 0U);
        aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::failed);
        ASSERT_EQ(aliveSupervision0.getTimestamp(), ((110 * 1000 * 1000) + ((cycles + 1) * refCycle)));
    }
    logCheck.expectLog(__LINE__, {"WARNING", "FAILED"}, true /*permissive*/);

    // Step 3: kFailed - Decrease debouncing down to 1
    logCheck.capture();
    for (uint16_t cycles{8}, counter{0U}; cycles > 0; cycles--, counter++)
    {
        expectCheckpointUpdate(aliveSupervision0, 8, false, ((1010 * 1000 * 1000) + (counter * refCycle)),
                               (10 * 1000 * 1000));
        expectEvaluation(((1010 * 1000 * 1000) + ((counter + 1) * refCycle) + 1), 2U, 0U);
        aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::failed);
        ASSERT_EQ(aliveSupervision0.getTimestamp(), ((1010 * 1000 * 1000) + ((counter + 1) * refCycle)));
    }
    logCheck.expectLogs(__LINE__, {});

    // Step 4: kOK - Decrease debouncing down to 0 (switch to kOK)
    expectCheckpointUpdate(aliveSupervision0, 8, false, (1810 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((1810 * 1000 * 1000) + refCycle + 1), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (1910 * 1000 * 1000));

    // Step 5: kFailed - Debounce up to limit with too less (no) indications.
    expectEvaluation((1910 * 1000 * 1000), 0U, 2U);
    logCheck.capture();
    for (uint16_t cycles{0}; cycles < 9; cycles++)
    {
        expectEvaluation(((1910 * 1000 * 1000) + ((cycles + 1) * refCycle) + 1), 2U, 0U);
        aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::failed);
        ASSERT_EQ(aliveSupervision0.getTimestamp(), ((1910 * 1000 * 1000) + ((cycles + 1) * refCycle)));
    }
    logCheck.expectLog(__LINE__, {"WARNING", "FAILED"}, true /*permissive*/);

    // Step 6: kExpired - Go above debouncing limit with too less (no) indications.
    expectEvaluation(((2810U * 1000U * 1000U) + refCycle + 1), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), ((2810U * 1000U * 1000U) + refCycle));

    // Step 7: kExpired - No Healing, only possible via DEACTIVATED
    for (uint16_t cycles{9}, counter{0U}; cycles > 0; cycles--, counter++)
    {
        expectCheckpointUpdate(aliveSupervision0, 8, false, ((2910U * 1000U * 1000U) + (counter * refCycle)),
                               (10U * 1000U * 1000U));
        expectEvaluation(((2910U * 1000U * 1000U) + ((counter + 1) * refCycle) + 1), 1U, 0U);
        aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
        ASSERT_EQ(aliveSupervision0.getTimestamp(), ((2810U * 1000U * 1000U) + refCycle));
    }
}

/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify state machine for multiple alive reference cycle in every evaluation cycle**
///
/// ========= ========================================================== ===================== ==================
/// Test Step         Description                                        getStatus()           getTimestamp()
/// ========= ========================================================== ===================== ==================
///   Setup   Used configuration aliveSupervisionCfgs[2]
///           Reference cycle = 100 ms, Evaluation cycle = 250 ms
///     1     Report indications (8, 8, 4) for 2.5 reference cycle
///           (first checkpoint:10ms)                                    OK,OK                 refCycleEnd:210ms
///     2     Report indications (4, 5, 5) for 2.5 reference cycle       OK,FAILED,FAILED      refCycleEnd:510ms
///     3     Report indications (8, 8, 4) for 2.5 reference cycle       OK,OK                 refCycleEnd:710ms
///     4     Report indications (1, 5, 5) for 2.5 reference cycle       FAILED,FAILED,EXPIRED refCycleEnd:1010ms
///     5     Report only one alive indication for 1 reference cycle     DEACTIVATED,OK,
///           (first checkpoint:1030ms)                                  FAILED,FAILED,EXPIRED refCycleEnd:1430ms
/// ========= ========================================================== ===================== ==================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, ReqBasedTest_ASWS_HM_00098_MultipleReferenceCycle)
{
    auto cfgNr{2};
    supervision::Alive aliveSupervision0(aliveSupervisionCfgs.at(cfgNr));
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{aliveSupervisionCfgs.at(cfgNr).aliveReferenceCycle};

    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));

    // Step 1: Report alive indications for 2.5 reference cycles: OK, OK
    expectCheckpointUpdate(aliveSupervision0, 8, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 8, false, ((10 * 1000 * 1000) + refCycle), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 4, false, ((10 * 1000 * 1000) + (2 * refCycle)), (10 * 1000 * 1000));
    expectEvaluation(((260 * 1000 * 1000) + 1), 3U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), ((10 * 1000 * 1000) + (2 * refCycle)));

    // Step 2: Report alive indications for 2.5 reference cycles: OK, FAILED, FAILED
    expectCheckpointUpdate(aliveSupervision0, 4, false, (260 * 1000 * 1000), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 5, false, (310 * 1000 * 1000), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 5, false, ((310 * 1000 * 1000) + refCycle), (10 * 1000 * 1000));
    expectEvaluation(((510 * 1000 * 1000) + 1), 4U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}, {"WARNING", "FAILED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::failed);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (510 * 1000 * 1000));

    // Step 3: Report alive indications for 2.5 reference cycles: OK, OK
    expectCheckpointUpdate(aliveSupervision0, 8, false, (510 * 1000 * 1000), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 8, false, ((510 * 1000 * 1000) + refCycle), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 4, false, ((510 * 1000 * 1000) + (2 * refCycle)), (10 * 1000 * 1000));
    expectEvaluation(((760 * 1000 * 1000) + 1), 3U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), ((510 * 1000 * 1000) + (2 * refCycle)));

    // Step 4: Report alive indications for 2.5 reference cycles: FAILED, FAILED, EXPIRED
    expectCheckpointUpdate(aliveSupervision0, 1, false, (760 * 1000 * 1000), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 5, false, (810 * 1000 * 1000), (10 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 5, false, ((810 * 1000 * 1000) + refCycle), (10 * 1000 * 1000));
    expectEvaluation(((1010 * 1000 * 1000) + 1), 4U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}, {"WARNING", "FAILED"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (1010 * 1000 * 1000));

    // Step 5: Report only one alive indication for 1 reference cycle
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (1020 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (1020 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 8, false, (1030 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation((1135 * 1000 * 1000), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}});

    expectCheckpointUpdate(aliveSupervision0, 1, false, (1140 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((1450 * 1000 * 1000) + 1), 4U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}, {"WARNING", "FAILED"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), ((1130 * 1000 * 1000) + (3 * refCycle)));
}

/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify state machine for half alive reference cycle in every evaluation cycle**
///
/// ========= ========================================================== ================= =================
/// Test Step         Description                                        getStatus()       getTimestamp()
/// ========= ========================================================== ================= =================
///   Setup   Used configuration aliveSupervisionCfgs[3],
///           Reference cycle = 100 ms, Evaluation cycle = 50 ms
///     1     Report indications (4) for 0.5 reference cycle
///           (first checkpoint:10ms)                                     OK               activation:9ms
///     2     Report indications (4) for 0.5 reference cycle              OK               refCycleEnd:110ms
///     3     Report indications (2) for 0.5 reference cycle              FAILED           refCycleEnd:110ms
///     4     Report indications (2) for 0.5 reference cycle              FAILED           refCycleEnd:210ms
///     5     Report indications (4) for 0.5 reference cycle              OK               refCycleEnd:210ms
///     6     Report indications (4) for 0.5 reference cycle              OK               refCycleEnd:310ms
///     7     Report indications (2) for 0.5 reference cycle              FAILED           refCycleEnd:310ms
///     8     Report indications (2) for 0.5 reference cycle              FAILED           refCycleEnd:410ms
///     9     Report indications (2) for 0.5 reference cycle              EXPIRED          refCycleEnd:410ms
///    10     Report indications (2) for 0.5 reference cycle              EXPIRED          refCycleEnd:510ms
/// ========= ========================================================== ================= =================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, ReqBasedTest_ASWS_HM_00098_HalfReferenceCycle)
{
    auto cfgNr{3};
    supervision::Alive aliveSupervision0(aliveSupervisionCfgs.at(cfgNr));
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);

    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));

    // Step 1: Report alive indications for 0.5 reference cycles: OK
    expectCheckpointUpdate(aliveSupervision0, 4, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((60 * 1000 * 1000) + 1), 1U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (9 * 1000 * 1000));

    // Step 2: Report alive indications for 0.5 reference cycles: OK
    expectCheckpointUpdate(aliveSupervision0, 4, false, (60 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((110 * 1000 * 1000) + 1), 2U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (110 * 1000 * 1000));

    // Step 3: Report alive indications for 0.5 reference cycles: -
    expectCheckpointUpdate(aliveSupervision0, 2, false, (110 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((160 * 1000 * 1000) + 1), 1U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (110 * 1000 * 1000));

    // Step 4: Report alive indications for 0.5 reference cycles: FAILED
    expectCheckpointUpdate(aliveSupervision0, 2, false, (160 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation((210 * 1000 * 1000), 2U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::failed);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (210 * 1000 * 1000));

    // Step 5: Report alive indications for 0.5 reference cycles: -
    expectCheckpointUpdate(aliveSupervision0, 4, false, (210 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((260 * 1000 * 1000) + 1), 1U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::failed);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (210 * 1000 * 1000));

    // Step 6: Report alive indications for 0.5 reference cycles: OK
    expectCheckpointUpdate(aliveSupervision0, 4, false, (260 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((310 * 1000 * 1000) + 1), 2U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (310 * 1000 * 1000));

    // Step 7: Report alive indications for 0.5 reference cycles: -
    expectCheckpointUpdate(aliveSupervision0, 2, false, (310 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((360 * 1000 * 1000) + 1), 1U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (310 * 1000 * 1000));

    // Step 8: Report alive indications for 0.5 reference cycles: FAILED
    expectCheckpointUpdate(aliveSupervision0, 2, false, (360 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((410 * 1000 * 1000) + 1), 2U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::failed);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (410 * 1000 * 1000));

    // Step 9: Report alive indications for 0.5 reference cycles: -
    expectCheckpointUpdate(aliveSupervision0, 2, false, (410 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((460 * 1000 * 1000) + 1), 1U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::failed);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (410 * 1000 * 1000));

    // Step 10: Report alive indications for 0.5 reference cycles: EXPIRED
    expectCheckpointUpdate(aliveSupervision0, 2, false, (460 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation((510 * 1000 * 1000), 2U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (510 * 1000 * 1000));
}

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Data Loss reaction**
///
/// ========= ========================================================== ============== =================
/// Test Step         Description                                        getStatus()    getTimestamp()
/// ========= ========================================================== ============== =================
///   Setup   Alive0, Alive1, Alive2 used config aliveSupervisionCfgs[1]
///     1     Alive0: Correct amount of indication
///           (first checkpoint:10ms)                                    OK             refCycleEnd:110ms
///     2     Alive0: Report Data loss event for checkpoint              Expired        data_loss:120ms
///     3     Alive0: State expired does not ignore new checkpoint data  Expired        data_loss:230ms
///     4     Alive1: Correct amount of indication
///           (first checkpoint:10ms)                                    OK             refCycleEnd:110ms
///     5     Alive1: Simulate of invalid system clock                   Expired        data_loss:110ms
///     6     Alive2: Incorrect amount of indication
///           (first checkpoint:10ms)                                    Failed         refCycleEnd:110ms
///     7     Alive2: Report Data loss event for checkpoint              Expired        data_loss:120ms
/// ========= ========================================================== ============== =================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, VerifyDataLossEvent)
{
    auto cfgNr{1};
    supervision::Alive aliveSupervision0(aliveSupervisionCfgs.at(cfgNr));
    supervision::Alive aliveSupervision1(aliveSupervisionCfgs.at(cfgNr));
    supervision::Alive aliveSupervision2(aliveSupervisionCfgs.at(cfgNr));

    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision1.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision1.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision2.attachObserver(*supervision::s_mockLocal_p);
    aliveSupervision2.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{aliveSupervisionCfgs.at(cfgNr).aliveReferenceCycle};

    // Step 1: kOK - Correct amount of indication
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 8, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle + 1), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (110 * 1000 * 1000));

    // Step 2: Report Data loss event for checkpoint
    expectCheckpointUpdate(aliveSupervision0, 1, true, (120 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((110 * 1000 * 1000) + refCycle + 1), 1U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (120 * 1000 * 1000));

    // Step 3: State expired does not ignore new checkpoint data
    expectCheckpointUpdate(aliveSupervision0, 3, true, (210 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((210 * 1000 * 1000) + refCycle + 1), 1U, 0U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (230 * 1000 * 1000));

    // Step 4: kOK - Correct amount of indication
    expectProcessStateUpdate(aliveSupervision1, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision1, 8, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle), 2U, 2U);

    logCheck.capture();
    aliveSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision1.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision1.getTimestamp(), (110 * 1000 * 1000));

    // Step 5: Simulate invalid monotonic system clock
    expectCheckpointUpdate(aliveSupervision1, 1, true, (0), (0));
    expectEvaluation(((110 * 1000 * 1000) + refCycle + 1), 1U, 2U);

    logCheck.capture();
    aliveSupervision1.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision1.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision1.getTimestamp(), ((10 * 1000 * 1000) + refCycle));

    // Step 6: Incorrect amount of indication
    expectProcessStateUpdate(aliveSupervision2, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision2, 1, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle + 1), 2U, 4U);

    logCheck.capture();
    aliveSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "FAILED"}});

    ASSERT_EQ(aliveSupervision2.getStatus(), supervision::Alive::EStatus::failed);
    ASSERT_EQ(aliveSupervision2.getTimestamp(), (110 * 1000 * 1000));

    // Step 7: Report Data loss event for checkpoint
    expectCheckpointUpdate(aliveSupervision2, 1, true, (120 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((110 * 1000 * 1000) + refCycle + 1), 1U, 2U);

    logCheck.capture();
    aliveSupervision2.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision2.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision2.getTimestamp(), (120 * 1000 * 1000));
}

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Data Loss reaction for history buffer overflow**
///
/// ========= =========================================================== ============== =================
/// Test Step         Description                                         getStatus()    getTimestamp()
/// ========= =========================================================== ============== =================
///   Setup   Alive0 used config aliveSupervisionCfgs[1]
///     1     Report correct amount of indication.
///           (first checkpoint:10ms)                                     OK             refCycleEnd:110ms
///     2     Report history buffer overflow via alive checkpoint.
///           Sync event also fails.                                      Expired        data_loss:110ms
///     3     Restart process. Report correct amount of indication.
///           (first checkpoint:230ms)                                    DEACTIVATED,OK refCycleEnd:330ms
///     4     Report history buffer overflow via activation checkpoint.
///           Sync event also fails.                                      Expired        data_loss:330ms
///     5     Restart process. Report correct amount of indication.
///           (first checkpoint:430ms)                                    DEACTIVATED,OK refCycleEnd:530ms
///     6     Report history buffer overflow via deactivation checkpoint.
///           Sync event also fails.                                      Expired        data_loss:530ms
///     7     Restart process. Report correct amount of indication.
///           (first checkpoint:640ms)                                    DEACTIVATED,OK refCycleEnd:740ms
///     8     Report history buffer overflow via sync checkpoint.         Expired        data_loss:740ms
/// ========= =========================================================== ============== =================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, VerifyDataLossEventHistoryBufferOverflow)
{
    auto cfgNr{1};
    supervision::Alive aliveSupervision0(aliveSupervisionCfgs.at(cfgNr));

    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{aliveSupervisionCfgs.at(cfgNr).aliveReferenceCycle};

    // Step 1: kOK - Correct amount of indication
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 8, false, (10 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((10 * 1000 * 1000) + refCycle), 2U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (110 * 1000 * 1000));

    // Step 2: Report history buffer overflow
    expectCheckpointUpdate(aliveSupervision0, 51, false, (110 * 1000 * 1000), (1 * 1000 * 1000));
    expectEvaluation(((110 * 1000 * 1000) + refCycle), 1U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "data loss"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), ((10 * 1000 * 1000) + refCycle));

    // Step 3: kOK - Correct amount of indication
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (215 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (220 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 8, false, (230 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((230 * 1000 * 1000) + refCycle), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (330 * 1000 * 1000));

    // Step 4: Report history buffer overflow (activation failed)
    expectCheckpointUpdate(aliveSupervision0, 49, false, (330 * 1000 * 1000), (1 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (385 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (390 * 1000 * 1000));
    expectEvaluation((400 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "data loss"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), ((230 * 1000 * 1000) + refCycle));

    // Step 5: kOK - Correct amount of indication
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (410 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (420 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 8, false, (430 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((430 * 1000 * 1000) + refCycle), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (530 * 1000 * 1000));

    // Step 6: Report history buffer overflow (deactivation failed)
    expectCheckpointUpdate(aliveSupervision0, 50, false, (540 * 1000 * 1000), (1 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (600 * 1000 * 1000));
    expectEvaluation((610 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "data loss"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), ((430 * 1000 * 1000) + refCycle));

    // Step 7: kOK - Correct amount of indication
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm, 99, (620 * 1000 * 1000),
                             false);
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (620 * 1000 * 1000));
    expectProcessStateUpdate(aliveSupervision0, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (630 * 1000 * 1000));
    expectCheckpointUpdate(aliveSupervision0, 8, false, (640 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((640 * 1000 * 1000) + refCycle), 2U, 2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (740 * 1000 * 1000));

    // Step 8: Report history buffer overflow (sync event failed)
    expectCheckpointUpdate(aliveSupervision0, 50, false, (750 * 1000 * 1000), (1 * 1000 * 1000));
    expectEvaluation((810 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "data loss"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), ((640 * 1000 * 1000) + refCycle));
}

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify transitions not covered by requirement based testing**
///
/// ========= ================================================== =========== ===================
/// Test Step Description                                        getStatus() getTimestamp()
/// ========= ================================================== =========== ===================
///   Setup   Used configuration aliveSupervisionCfgs[1]
///     1     Verify initial state                               Deactivated
///     2     Supervised Process activeFG[0] kRunning            Ok          activation:9ms
///     3     Report 1 checkpoint per Reference Cycle - 1 cycle
///           (first checkpoint:11ms)                            Failed      refCycleEnd:111ms
///     4     Supervised Process activeFG[0] terminating         Deactivated deactivation:111ms
///     5     Supervised Process activeFG[0] kRunning            Ok          activation:211ms
///     6     Report 1 checkpoint for Reference Cycle - 10 cycle
///           (first checkpoint:311ms)                           Expired     refCycleEnd:1311ms
///     7     Supervised Process activeFG[0] terminating         Deactivated deactivation:1315ms
/// ========= ================================================== =========== ===================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, VerifyTransitions)
{
    auto cfgNr{1};
    supervision::Alive aliveSupervision(aliveSupervisionCfgs.at(cfgNr));
    aliveSupervision.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{aliveSupervisionCfgs.at(cfgNr).aliveReferenceCycle};

    timers::mockReturnValueGetMonotonicSystemClock = (10 * 1000 * 1000);  // absolute time 10ms

    // Step 1: Verify initial state
    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::deactivated);

    // Step 2: Supervised Process activeFG[0] kRunning
    expectProcessStateUpdate(aliveSupervision, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectEvaluation((10 * 1000 * 1000), 1U, 1U);

    logCheck.capture();
    aliveSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision.getTimestamp(), (9 * 1000 * 1000));

    // Step 3: Report 1 checkpoint per Reference Cycle - 1 cycle
    expectCheckpointUpdate(aliveSupervision, 1, false, (11 * 1000 * 1000), (10 * 1000 * 1000));
    expectEvaluation(((11 * 1000 * 1000) + refCycle + 1), 2U, 1U);

    logCheck.capture();
    aliveSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::failed);
    ASSERT_EQ(aliveSupervision.getTimestamp(), ((11 * 1000 * 1000) + refCycle));

    // Step 4: Supervised Process activeFG[0] terminating
    expectProcessStateUpdate(aliveSupervision, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (111 * 1000 * 1000));
    expectEvaluation(((111 * 1000 * 1000) + refCycle + 1), 1U, 1U);

    logCheck.capture();
    aliveSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision.getTimestamp(), (111 * 1000 * 1000));

    // Step 5: Supervised Process activeFG[0] kRunning
    expectProcessStateUpdate(aliveSupervision, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (211 * 1000 * 1000));
    expectEvaluation(((211 * 1000 * 1000) + refCycle + 1), 1U, 1U);

    logCheck.capture();
    aliveSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision.getTimestamp(), (211 * 1000 * 1000));

    // Step 6: Report 1 checkpoint for Reference Cycle - 10 cycle
    expectEvaluation((311 * 1000 * 1000), 2U * 10U, 2U);
    logCheck.capture();
    for (uint8_t cycle{0U}; cycle < 10U; cycle++)
    {
        expectCheckpointUpdate(aliveSupervision, 1, false, ((311 * 1000 * 1000) + (cycle * refCycle)),
                               (10 * 1000 * 1000));
        expectEvaluation(((311 * 1000 * 1000) + ((cycle + 1) * refCycle) + 1), 0U, 0U);
        aliveSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    }
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"},
                                   {"cycle FAILED"},
                                   {"cycle FAILED"},
                                   {"cycle FAILED"},
                                   {"cycle FAILED"},
                                   {"cycle FAILED"},
                                   {"cycle FAILED"},
                                   {"cycle FAILED"},
                                   {"cycle FAILED"},
                                   {"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision.getTimestamp(), (1311 * 1000 * 1000));

    // Step 7: Supervised Process activeFG[0] terminating
    expectProcessStateUpdate(aliveSupervision, ifexm::ProcessState::EProcState::sigterm,
                             activeFunctionGroupStateIds.at(0), (1315 * 1000 * 1000));
    expectEvaluation(((1311 * 1000 * 1000) + refCycle + 1), 1U, 1U);

    logCheck.capture();
    aliveSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision.getTimestamp(), (1315 * 1000 * 1000));
}

class AliveCorruptData : public supervision::Alive
{
public:
    AliveCorruptData(supervision::AliveSupervisionCfg& f_config) : Alive(f_config)
    {
    }

    void forceStatus(uint32_t f_state)
    {
        aliveStatus = static_cast<EStatus>(f_state);
    }
};

/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data corruption of aliveStatus (Default Switch case)**
///
/// ========= =================================================== =========== ===================
/// Test Step Description                                         getStatus() getTimestamp()
/// ========= =================================================== =========== ===================
///   Setup   Used configuration aliveSupervisionCfgs[0]
///     1     Activate Alive Supervision                          Ok          activation:9ms
///     2     Force data corruption of aliveStatus                Expired     data_loss:109ms
/// ========= =================================================== =========== ===================
///
/// @endverbatim
/// @}
TEST_F(Alive_UT, VerifyDataCorruption)
{
    AliveCorruptData aliveSupervision(aliveSupervisionCfgs.at(0));
    auto refCycle{aliveSupervisionCfgs.at(0).aliveReferenceCycle};

    // 1
    expectProcessStateUpdate(aliveSupervision, ifexm::ProcessState::EProcState::running,
                             activeFunctionGroupStateIds.at(0), (9 * 1000 * 1000));
    expectEvaluation(((9 * 1000 * 1000) + refCycle), 1U, 0U);
    logCheck.capture();
    aliveSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision.getTimestamp(), (9 * 1000 * 1000));

    // 2
    expectEvaluation(((109 * 1000 * 1000) + refCycle), 1U, 0U);
    aliveSupervision.forceStatus(42);  // Force Data Corruption
    logCheck.capture();
    aliveSupervision.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(aliveSupervision.getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision.getTimestamp(), ((9 * 1000 * 1000) + refCycle));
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
