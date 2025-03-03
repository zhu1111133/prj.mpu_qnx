//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <memory>

#define private protected
#include "bosch/vrte/saf/supervision/Logical.hpp"
#undef private

#include "MockCheckpointObserver.hpp"
#include "MockLocal.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::An;
using ::testing::AnyNumber;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::StrictMock;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of class Logical
///
/// @page LogicalUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Logical_UT
///     :id: TS_CLASS_SUPERVISION-LOGICAL
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION,
///         DD_DATA_LOSS_EVENT
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Logical Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a binary test level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for Logical class.
///
///     **Test cases**
///
///     .. doxygenpage:: LogicalUnitTestCases
///        :project: Platform_Health_Management
///
///     Common configurations
///        | Logical Supervision 0
///        |   Graph configuration:
///
///           .. uml::
///
///              object Initial_0 {
///                  ID 0
///              }
///              object Initial_1 {
///                  ID 1
///              }
///              object Checkpoint_2 {
///                  ID 2
///              }
///              object Checkpoint_3 {
///                  ID 3
///              }
///              object Checkpoint_4 {
///                  ID 4
///              }
///              object Checkpoint_5 {
///                  ID 5
///              }
///              object Checkpoint_6 {
///                  ID 6
///              }
///              object Final_7 {
///                  ID 7
///              }
///              object Final_8 {
///                  ID 8
///              }
///              Initial_0 --> Checkpoint_2
///              Initial_1 --> Checkpoint_2
///              Checkpoint_2 --> Checkpoint_3
///              Checkpoint_3 --> Checkpoint_5
///              Checkpoint_5 -> Checkpoint_2
///              Checkpoint_3 --> Checkpoint_4
///              Checkpoint_4 --> Checkpoint_6
///              Checkpoint_6 --> Final_7
///              Checkpoint_6 --> Final_8
///
/// @endverbatim
/// @}
class Logical_UT : public ::testing::Test
{
public:
    Logical_UT()
    {
    }
    void SetUp()
    {
        resetLogical();
    }
    void TearDown()
    {
        // Do nothing
    }
    ~Logical_UT()
    {
        // Do nothing
    }

    void resetLogical(void)
    {
        ifexm::ProcessCfg processCfg1, processCfg2;
        processCfg1.processShortName = "Process1";
        processCfg1.processId = 1;
        processCfg2.processShortName = "Process2";
        processCfg2.processId = 2;
        process1_p = std::make_unique<ifexm::MockProcessState>(processCfg1);
        process2_p = std::make_unique<ifexm::MockProcessState>(processCfg2);
        refProcesses.clear();
        refProcesses.push_back(process1_p.get());
        refProcesses.push_back(process2_p.get());

        // Logical Supervision 0
        supervision::LogicalSupervisionCfg logicalCfg(activeFunctionGroupStateIds, refProcesses);
        logicalCfg.cfgName_p = "LogicalSupervision0";
        logicalCfg.checkpointBufferSize = 20;
        logicalSupervision0_p = std::make_unique<supervision::Logical>(logicalCfg);

        // Setup Graph
        ara::core::Vector<supervision::Logical::GraphElement> graph;
        ara::core::Vector<supervision::Logical::GraphElement*> entries;
        graph.emplace_back(checkpointInitial_0, false);
        graph.emplace_back(checkpointInitial_1, false);
        graph.emplace_back(checkpoint_2, false);
        graph.emplace_back(checkpoint_3, false);
        graph.emplace_back(checkpoint_4, false);
        graph.emplace_back(checkpoint_5, false);
        graph.emplace_back(checkpoint_6, false);
        graph.emplace_back(checkpointFinal_7, true);
        graph.emplace_back(checkpointFinal_8, true);
        graph.at(0).addValidNextGraphElement(graph.at(2));
        graph.at(1).addValidNextGraphElement(graph.at(2));
        graph.at(2).addValidNextGraphElement(graph.at(3));
        graph.at(3).addValidNextGraphElement(graph.at(4));
        graph.at(3).addValidNextGraphElement(graph.at(5));
        graph.at(4).addValidNextGraphElement(graph.at(6));
        graph.at(5).addValidNextGraphElement(graph.at(2));
        graph.at(6).addValidNextGraphElement(graph.at(7));
        graph.at(6).addValidNextGraphElement(graph.at(8));

        entries.emplace_back(&graph.at(0));
        entries.emplace_back(&graph.at(1));

        logicalSupervision0_p->addGraph(entries, graph);
        logicalSupervision0_p->attachObserver(*supervision::s_mockLocal_p);
    }

    void expectProcessStateUpdateCalls(uint8_t times, ifexm::ProcessState::EProcState f_state,
                                       int16_t f_functionGroupState, bool f_isActivation,
                                       timers::NanoSecondType f_timestamp = UINT64_MAX)
    {
        EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).Times(times).WillRepeatedly(Return(f_state));
        if ((ifexm::ProcessState::EProcState::init == f_state) ||
            (ifexm::ProcessState::EProcState::running == f_state) ||
            (ifexm::ProcessState::EProcState::sigterm == f_state))
        {
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState())
                .Times(times)
                .WillRepeatedly(Return(f_functionGroupState));
        }

        if (f_isActivation || (ifexm::ProcessState::EProcState::sigterm == f_state))
        {
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillRepeatedly(Return(f_timestamp));
            EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], pushData(_)).Times(1);
        }
    }

    enum ELogMsg
    {
        ok,
        expired,
        deactivated
    };

    void evaluateAndExpectLogCalls(ELogMsg f_logMsg, timers::NanoSecondType f_timestamp,
                                   const std::string& f_additionSubstr_r = "")
    {
        ara::core::Vector<ara::core::Vector<std::string>> expectedSubstr;
        switch (f_logMsg)
        {
            case ELogMsg::ok:
                expectedSubstr = {{"DEBUG", "OK"}};
                break;
            case ELogMsg::expired:
                expectedSubstr = {{"WARNING", "EXPIRED"}};
                break;
            case ELogMsg::deactivated:
                expectedSubstr = {{"DEBUG", "DEACTIVATED"}};
                break;
        }
        if (!f_additionSubstr_r.empty() && !expectedSubstr.empty())
        {
            expectedSubstr.front().push_back(f_additionSubstr_r);
        }

        EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(1);
        logCheck.capture();
        logicalSupervision0_p->evaluate(f_timestamp);
        logCheck.expectLogs(__LINE__, expectedSubstr);
    }

    std::unique_ptr<ifexm::MockProcessState> process1_p;
    std::unique_ptr<ifexm::MockProcessState> process2_p;
    ara::core::Vector<ifexm::ProcessState*> refProcesses;
    ara::core::Vector<int16_t> activeFunctionGroupStateIds{10, 42};

    ifappl::MockCheckpointObserver checkpointInitial_0{"Initial_0", 0};
    ifappl::MockCheckpointObserver checkpointInitial_1{"Initial_1", 1};
    ifappl::MockCheckpointObserver checkpoint_2{"Checkpoint_2", 2};
    ifappl::MockCheckpointObserver checkpoint_3{"Checkpoint_3", 3};
    ifappl::MockCheckpointObserver checkpoint_4{"Checkpoint_4", 4};
    ifappl::MockCheckpointObserver checkpoint_5{"Checkpoint_5", 5};
    ifappl::MockCheckpointObserver checkpoint_6{"Checkpoint_6", 6};
    ifappl::CheckpointObserver checkpointFinal_7{"Final_7", 7};
    ifappl::CheckpointObserver checkpointFinal_8{"Final_8", 8};

    std::unique_ptr<supervision::Logical> logicalSupervision0_p;
    test::LogCheck logCheck;
};

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Initialize Graph as inactive and activate Graph via Initial Checkpoint validation**
///
/// ========= ============================== =================== =================
/// Test Step Description                    getStatus()         getTimestamp()
/// ========= ============================== =================== =================
/// for each  Activate Logical Supervision 0 Ok
///     1     Report Initial_0               Ok                  activation:10ms,
///                                                              checkpoint:12ms
///     2     Report Initial_1               Ok                  activation:14ms,
///                                                              checkpoint:16ms
///     3     Report Checkpoint_5            Expired             activation:18ms,
///                                                              checkpoint:20ms
/// ========= ============================== =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, ReqBasedTest_ASWS_HM_00296_00273_Activate_Graph_via_Initial)
{
    // 1
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (10 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (11 * 1000 * 1000));
    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (10 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).Times(1).WillOnce(Return(12 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->evaluate(13 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (12 * 1000 * 1000));

    // 2
    resetLogical();
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (14 * 1000 * 1000));

    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (15 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (14 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).Times(1).WillOnce(Return(16 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpointInitial_1);
    logicalSupervision0_p->evaluate(17 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (16 * 1000 * 1000));

    // 3
    resetLogical();
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (18 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (19 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (18 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).Times(1).WillOnce(Return(20 * 1000 * 1000));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(1).WillOnce(Return(5));

    logicalSupervision0_p->updateData(checkpoint_5);
    evaluateAndExpectLogCalls(ELogMsg::expired, (21 * 1000 * 1000), "no initial checkpoint");

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (20 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Graph transition validation**
///
/// ========= ======================================== =================== =================
/// Test Step Description                              getStatus()         getTimestamp()
/// ========= ======================================== =================== =================
/// for each  | Activate Logical Supervision 0         | Ok
///     1     | Report Checkpoints in sequence 1:      |
///           |   Initial_0                            |
///           |   Checkpoint_2                         |
///           |   Checkpoint_3                         |
///           |   Checkpoint_5                         |
///           |   Checkpoint_2                         |
///           |   Checkpoint_3                         |
///           |   Checkpoint_4                         |
///           |   Checkpoint_6                         |                   activation:5ms,
///           |   Final_7                              | Ok                checkpoint:18ms
///     2     | Report Checkpoints in sequence 2:      |
///           |   Initial_0                            |
///           |   Checkpoint_2                         |                   activation:5ms,
///           |   Checkpoint_6 (Error)                 | Expired           checkpoint:12ms,
///           |   Checkpoint_3                         | Expired           12ms
/// ========= ======================================== =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, ReqBasedTest_ASWS_HM_00252_GraphTransitionCheck)
{
    // 1
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(9).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(9)
        .WillOnce(Return(10 * 1000 * 1000))
        .WillOnce(Return(11 * 1000 * 1000))
        .WillOnce(Return(12 * 1000 * 1000))
        .WillOnce(Return(13 * 1000 * 1000))
        .WillOnce(Return(14 * 1000 * 1000))
        .WillOnce(Return(15 * 1000 * 1000))
        .WillOnce(Return(16 * 1000 * 1000))
        .WillOnce(Return(17 * 1000 * 1000))
        .WillOnce(Return(18 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_4);
    logicalSupervision0_p->updateData(checkpoint_6);
    logicalSupervision0_p->updateData(checkpointFinal_7);
    logicalSupervision0_p->evaluate(19 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (18 * 1000 * 1000));

    // 2
    resetLogical();
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(3)
        .WillOnce(Return(10 * 1000 * 1000))
        .WillOnce(Return(11 * 1000 * 1000))
        .WillOnce(Return(12 * 1000 * 1000));
    // no transition from 2->6
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(2).WillOnce(Return(2)).WillOnce(Return(6));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_6);
    evaluateAndExpectLogCalls(ELogMsg::expired, (13 * 1000 * 1000), "no transition from checkpoint 2 to 6");

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (12 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).Times(1).WillOnce(Return(14 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->evaluate(15 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (12 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Graph deactivated after Final Checkpoint**
///
/// ========= ======================================== =================== =================
/// Test Step Description                              getStatus()         getTimestamp()
/// ========= ======================================== =================== =================
///   Setup   | Activate Logical Supervision 0         | Ok
///     1     | Report Checkpoints:                    |
///           |   Initial_0                            |
///           |   Checkpoint_2                         |
///           |   Checkpoint_3                         |
///           |   Checkpoint_5                         |
///           |   Checkpoint_2                         |
///           |   Checkpoint_3                         |
///           |   Checkpoint_4                         |
///           |   Checkpoint_6                         |                   activation:5ms,
///           |   Final_7                              | Ok                checkpoint:18ms
///     2     | Report Checkpoints:                    |
///           |   Initial_0                            | Ok                checkpoint:19.2ms
///     3     | Report Checkpoints:                    |
///           |   Checkpoint_2                         |
///           |   Checkpoint_3                         |
///           |   Checkpoint_5                         |
///           |   Checkpoint_2                         |
///           |   Checkpoint_3                         |
///           |   Checkpoint_4                         |
///           |   Checkpoint_6                         |
///           |   Final_7                              | Ok                checkpoint:27ms
///     4     | Report Checkpoints:                    |
///           |   Checkpoint_2                         | Expired           checkpoint:29ms
/// ========= ======================================== =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, ReqBasedTest_ASWS_HM_00331_GraphDeactivatedAfterFinal)
{
    // 1
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(9).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(9)
        .WillOnce(Return(10 * 1000 * 1000))
        .WillOnce(Return(11 * 1000 * 1000))
        .WillOnce(Return(12 * 1000 * 1000))
        .WillOnce(Return(13 * 1000 * 1000))
        .WillOnce(Return(14 * 1000 * 1000))
        .WillOnce(Return(15 * 1000 * 1000))
        .WillOnce(Return(16 * 1000 * 1000))
        .WillOnce(Return(17 * 1000 * 1000))
        .WillOnce(Return(18 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_4);
    logicalSupervision0_p->updateData(checkpoint_6);
    logicalSupervision0_p->updateData(checkpointFinal_7);
    logicalSupervision0_p->evaluate(19 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (18 * 1000 * 1000));

    // 2
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(1)
        .WillOnce(Return((19 * 1000 * 1000) + (1000 * 1000)));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->evaluate((19 * 1000 * 1000) + (2000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), ((19 * 1000 * 1000) + (1000 * 1000)));

    // 3
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(8).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(8)
        .WillOnce(Return(20 * 1000 * 1000))
        .WillOnce(Return(21 * 1000 * 1000))
        .WillOnce(Return(22 * 1000 * 1000))
        .WillOnce(Return(23 * 1000 * 1000))
        .WillOnce(Return(24 * 1000 * 1000))
        .WillOnce(Return(25 * 1000 * 1000))
        .WillOnce(Return(26 * 1000 * 1000))
        .WillOnce(Return(27 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_4);
    logicalSupervision0_p->updateData(checkpoint_6);
    logicalSupervision0_p->updateData(checkpointFinal_7);
    logicalSupervision0_p->evaluate(28 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (27 * 1000 * 1000));

    // 4
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).Times(1).WillOnce(Return(29 * 1000 * 1000));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(1).WillOnce(Return(2));
    logicalSupervision0_p->updateData(checkpoint_2);
    evaluateAndExpectLogCalls(ELogMsg::expired, (30 * 1000 * 1000), "no initial checkpoint");

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (29 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify De-/Activation based on Process start / termination**
///
/// ========= ================================================= ================= =========== ===================
/// Test Step         Description                               Expected          getStatus() getTimestamp()
/// ========= ================================================= ================= =========== ===================
///           Use Logical Supervision 0
///     1     Construct Logical Supervision class                                 Deactivated
///     2     Supervised Process[1]   activeFG[0] Initializing                    Deactivated construction:0ms
///     3     Supervised Process[1&2] activeFG[0] Initializing                    Ok          activation:5ms
///     4     Supervised Process[1&2] activeFG[0] kRunning                        Ok          5ms
///     5     Supervised Process[1&2] activeFG[1] Initializing                    Ok          5ms
///     6     Supervised Process[1&2] activeFG[0] Terminating                     Deactivated deactivation:1000ms
///     7     Supervised Process[1&2] activeFG[0] Terminated                      Deactivated 1000ms
///     8     Supervised Process[1&2] activeFG[1] kRunning                        Ok          activation:1005ms
///     9     Supervised Process[1]   activeFG[1] Terminating                     Deactivated deactivation:1010ms
///    10     Sending Checkpoints                               Data not queried  Deactivated 1010ms
/// ========= ================================================= ================= =========== ===================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, ReqBasedTest_SWS_PHM_00241_00242_00243_Activate_Deactivate_via_Process_start_termination)
{
    // 1
    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);

    // 2
    expectProcessStateUpdateCalls(1, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), false);
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->evaluate(1 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (0 * 1000 * 1000));

    // 3
    expectProcessStateUpdateCalls(1, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    // 4
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::running, activeFunctionGroupStateIds.at(0),
                                  false);
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    logicalSupervision0_p->evaluate(7 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    // 5
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(1), false);
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    logicalSupervision0_p->evaluate(8 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    // 6
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(0), false,
                                  (1000 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::deactivated, (1001 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (1000 * 1000 * 1000));

    // 7
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::off, activeFunctionGroupStateIds.at(0), false);
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    logicalSupervision0_p->evaluate(1002 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (1000 * 1000 * 1000));

    // 8
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::running, activeFunctionGroupStateIds.at(1), true,
                                  (1005 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (1006 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (1005 * 1000 * 1000));

    // 9
    expectProcessStateUpdateCalls(1, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(1), false,
                                  1010 * 1000 * 1000);
    logicalSupervision0_p->updateData(*process1_p.get());
    evaluateAndExpectLogCalls(ELogMsg::deactivated, (1011 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (1010 * 1000 * 1000));

    // 10
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_6);
    logicalSupervision0_p->updateData(checkpoint_3);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (1010 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify disabling of Graph check after SigTerm event**
///
/// ========= ======================================== ============================== ===================
/// Test Step Description                              getStatus()                    getTimestamp()
/// ========= ======================================== ============================== ===================
/// for each  | Activate Logical Supervision 0         | Ok
///     1     | Report:                                |
///           |  Process update data triggers          |
///           |   SigTerm       (12ms)                 |
///           |  Checkpoint update data triggers       |
///           |   Initial_0     (10ms)                 |
///           |   Checkpoint_2  (11ms)                 |
///           |   Checkpoint_6  (12ms)(Error)          |
///           |   Checkpoint_3  (12ms)                 |                              activation:5ms,
///           | Evaluation                             | Deactivated                  checkpoint:12ms
///     2     | Report:                                |
///           |  Process update data triggers          |
///           |   SigTerm       (13ms)                 |
///           |  Checkpoint update data triggers       |
///           |   Initial_0     (10ms)                 |
///           |   Checkpoint_2  (11ms)                 |
///           |   Checkpoint_6  (12ms)(Error)          |
///           |   Checkpoint_3  (12ms)                 |
///           | Evaluation                             | 2 state changes
///           |                                        |  - Expired (verify indirect) activation:5ms,
///           |                                        |  - Deactivated               checkpoint:13ms
/// ========= ======================================== ============================== ===================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, StopGraphCheck_Sigterm)
{
    // 1
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    expectProcessStateUpdateCalls(1, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(0), false,
                                  (12 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(4).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(4)
        .WillOnce(Return(10 * 1000 * 1000))   // 0
        .WillOnce(Return(11 * 1000 * 1000))   // 2
        .WillOnce(Return(12 * 1000 * 1000))   // 6
        .WillOnce(Return(12 * 1000 * 1000));  // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(1);
    // checkpoints 6 and 3 ignored as they come after sigterm
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(2).WillOnce(Return(6)).WillOnce(Return(3));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_6);
    logicalSupervision0_p->updateData(checkpoint_3);
    logCheck.capture();
    logicalSupervision0_p->evaluate(13 * 1000 * 1000);
    logCheck.expectLogs(
        __LINE__, {{"DEBUG", "DEACTIVATED"}, {"ignoring reported checkpoint 6"}, {"ignoring reported checkpoint 3"}});

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (12 * 1000 * 1000));

    // 2
    resetLogical();
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(2);
    expectProcessStateUpdateCalls(1, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(0), false,
                                  (13 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(4).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(4)
        .WillOnce(Return(10 * 1000 * 1000))   // 0
        .WillOnce(Return(11 * 1000 * 1000))   // 2
        .WillOnce(Return(12 * 1000 * 1000))   // 6
        .WillOnce(Return(12 * 1000 * 1000));  // 3
    // no transition from 2->6
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(2).WillOnce(Return(2)).WillOnce(Return(6));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_6);
    logicalSupervision0_p->updateData(checkpoint_3);
    logCheck.capture();
    logicalSupervision0_p->evaluate(13 * 1000 * 1000);
    logCheck.expectLogs(__LINE__,
                        {{"WARNING", "EXPIRED", "no transition from checkpoint 2 to 6"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (13 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify transitions not covered by requirement based testing**
///
/// ========= ================================================== =========== ===================
/// Test Step Description                                        getStatus() getTimestamp()
/// ========= ================================================== =========== ===================
///           Activate Logical Supervision 0                     Ok          activation:5ms
///     1     Report Checkpoint_6 (Error not initial)            Expired     checkpoint:10ms
///     2     Supervised Process activeFG[0] terminating         Deactivated deactivation:1000ms
/// ========= ================================================== =========== ===================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyTransitions)
{
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    // 1
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).Times(1).WillOnce(Return(10 * 1000 * 1000));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(1).WillOnce(Return(6));
    logicalSupervision0_p->updateData(checkpoint_6);
    evaluateAndExpectLogCalls(ELogMsg::expired, (11 * 1000 * 1000), "no initial checkpoint");

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (10 * 1000 * 1000));

    // 3
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(0), false,
                                  (1000 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::deactivated, (1001 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (1000 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Data Loss behavior**
///
/// ========= ================================ =================== =================
/// Test Step Description                      getStatus()         getTimestamp()
/// ========= ================================ =================== =================
///  for each | Activate Logical Supervision 0 | Ok                activation:5ms,
///     1     | Report data loss               | Expired           data_loss:6ms,
///           | Report 2nd data loss           | (Remains Expired) checkpoint:7.5ms
///     2     | Report 21 checkpoints          |                   activation:5ms,
///           | data loss due to buffer        | Expired           data_loss:6ms
///     3     | Report 20 checkpoints          |
///           | Report sigterm                 |                   activation:5ms,
///           | data loss due to buffer        | Expired           data_loss:6ms
///     4     | Report 19 checkpoints          |
///           | Report sigterm                 |
///           | Report initialization          |                   activation:5ms,
///           | data loss due to buffer        | Expired           data_loss:6ms
/// ========= ================================ =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyDataLossEvent)
{
    // 1
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).Times(1).WillOnce(Return(0));
    logicalSupervision0_p->updateData(checkpointInitial_1);
    evaluateAndExpectLogCalls(ELogMsg::expired, (7 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (6 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(1)
        .WillOnce(Return((7 * 1000 * 1000) + (5000 * 1000)));
    logicalSupervision0_p->updateData(checkpointInitial_1);
    logicalSupervision0_p->evaluate(8 * 1000 * 1000);

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), ((7 * 1000 * 1000) + (5000 * 1000)));

    // 2
    resetLogical();
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(21).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(21)
        .WillRepeatedly(Return(10 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    evaluateAndExpectLogCalls(ELogMsg::expired, (11 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (6 * 1000 * 1000));

    // 3
    resetLogical();
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(20).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(20)
        .WillRepeatedly(Return(10 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    // Process update after Checkpoint update to gain coverage for error case
    expectProcessStateUpdateCalls(1, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(0), false,
                                  (11 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    evaluateAndExpectLogCalls(ELogMsg::expired, (12 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (6 * 1000 * 1000));

    // 4
    resetLogical();
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(19).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(19)
        .WillRepeatedly(Return(10 * 1000 * 1000));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    // Process update after Checkpoint update to gain coverage for error case
    expectProcessStateUpdateCalls(1, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(0), false,
                                  (11 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    expectProcessStateUpdateCalls(1, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (11 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    evaluateAndExpectLogCalls(ELogMsg::expired, (12 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (6 * 1000 * 1000));
}

class LogicalCorruptData : public supervision::Logical
{
public:
    LogicalCorruptData(supervision::LogicalSupervisionCfg& f_config) : Logical(f_config)
    {
    }

    void forceStatus(uint32_t f_state)
    {
        logicalStatus = static_cast<EStatus>(f_state);
    }

    void forceStatusExpired(uint8_t reason)
    {
        switchToExpired(static_cast<EReason>(reason));
    }
};

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data corruption of logicalStatus (Default Switch case)**
///
/// ========= ================================================== ============ =================
/// Test Step Description                                        getStatus()  getTimestamp()
/// ========= ================================================== ============ =================
///   Setup   Corrupt Logical Supervision
///     1     Activate Logical Supervision                       Ok           activation:5ms
///     2     Force data corruption of logicalStatus             Expired      data_loss:6ms
/// ========= ================================================== ============ =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyDataCorruption)
{
    // Logical Supervision 0
    supervision::LogicalSupervisionCfg logicalCfg(activeFunctionGroupStateIds, refProcesses);
    logicalCfg.cfgName_p = "Corrupt Logical Supervision";
    logicalCfg.checkpointBufferSize = 20;
    LogicalCorruptData corruptLogicalSupervision(logicalCfg);

    // Setup Graph
    ara::core::Vector<supervision::Logical::GraphElement> graph;
    ara::core::Vector<supervision::Logical::GraphElement*> entries;
    graph.emplace_back(checkpointInitial_0, false);
    graph.emplace_back(checkpointInitial_1, false);
    graph.emplace_back(checkpoint_2, false);
    graph.emplace_back(checkpoint_3, false);
    graph.emplace_back(checkpoint_4, false);
    graph.emplace_back(checkpoint_5, false);
    graph.emplace_back(checkpoint_6, false);
    graph.emplace_back(checkpointFinal_7, true);
    graph.emplace_back(checkpointFinal_8, true);
    graph.at(0).addValidNextGraphElement(graph.at(2));
    graph.at(1).addValidNextGraphElement(graph.at(2));
    graph.at(2).addValidNextGraphElement(graph.at(3));
    graph.at(3).addValidNextGraphElement(graph.at(4));
    graph.at(3).addValidNextGraphElement(graph.at(5));
    graph.at(4).addValidNextGraphElement(graph.at(6));
    graph.at(5).addValidNextGraphElement(graph.at(2));
    graph.at(6).addValidNextGraphElement(graph.at(7));
    graph.at(6).addValidNextGraphElement(graph.at(8));

    entries.emplace_back(&graph.at(0));
    entries.emplace_back(&graph.at(1));

    corruptLogicalSupervision.addGraph(entries, graph);
    corruptLogicalSupervision.attachObserver(*supervision::s_mockLocal_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(1);
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    corruptLogicalSupervision.updateData(*process1_p.get());
    corruptLogicalSupervision.updateData(*process2_p.get());
    logCheck.capture();
    corruptLogicalSupervision.evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(corruptLogicalSupervision.getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(corruptLogicalSupervision.getTimestamp(), (5 * 1000 * 1000));

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(1);
    corruptLogicalSupervision.forceStatus(42);
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp()).Times(1).WillOnce(Return(12 * 1000 * 1000));
    corruptLogicalSupervision.updateData(checkpointInitial_0);
    logCheck.capture();
    corruptLogicalSupervision.evaluate(14 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(corruptLogicalSupervision.getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(corruptLogicalSupervision.getTimestamp(), (6 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify evaluate without graph configuration**
///
/// ========= ================================================== =========== =================
/// Test Step Description                                        getStatus() getTimestamp()
/// ========= ================================================== =========== =================
///   Setup   Construct Logical Supervision without graph
///     1     Activate Logical Supervision                       Ok          activation:5ms
///     2     Report Checkpoint                                  Expired     checkpoint:10ms
/// ========= ================================================== =========== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyEvaluateWithoutGraph)
{
    // Setup
    supervision::LogicalSupervisionCfg config(activeFunctionGroupStateIds, refProcesses);
    config.cfgName_p = "LogicalSupervisionWithoutGraph";
    config.checkpointBufferSize = 5;
    supervision::Logical logicalSupervisionWithoutGraph(config);
    logicalSupervisionWithoutGraph.attachObserver(*supervision::s_mockLocal_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(1);
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervisionWithoutGraph.updateData(*process1_p.get());
    logicalSupervisionWithoutGraph.updateData(*process2_p.get());
    logCheck.capture();
    logicalSupervisionWithoutGraph.evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(logicalSupervisionWithoutGraph.getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervisionWithoutGraph.getTimestamp(), (5 * 1000 * 1000));

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(1);
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(1).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(1)
        .WillRepeatedly(Return(10 * 1000 * 1000));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(1).WillOnce(Return(0));
    logicalSupervisionWithoutGraph.updateData(checkpointInitial_0);
    logCheck.capture();
    logicalSupervisionWithoutGraph.evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "no initial checkpoint"}});

    ASSERT_EQ(logicalSupervisionWithoutGraph.getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervisionWithoutGraph.getTimestamp(), (10 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn and Terminate process within evaluation cycle**
///
/// ========= ==================================================== ====================== =================
/// Test Step Description                                          getStatus()            getTimestamp()
/// ========= ==================================================== ====================== =================
///   Setup   | Logical Supervision 0                              |
///     1     | Process update data triggers                       |
///           |   Supervised Process[1&2] activeFG[0] Initializing |
///           |     timestamp: 5 ms                                |
///           |   Supervised Process[1&2] activeFG[0] Running      |
///           |     timestamp: 11 ms                               |
///           |   Supervised Process[1&2] activeFG[0] SigTerm      |
///           |     timestamp: 19 ms                               |
///           |   Supervised Process[1&2] activeFG[0] Terminated   |
///           |     timestamp: 20 ms                               |
///           | Checkpoint update data triggers                    |
///           |   Initial_0       10ms                             |
///           |   Checkpoint_2    11ms                             |
///           |   Checkpoint_3    12ms                             |
///           |   Checkpoint_5    13ms                             |
///           |   Checkpoint_2    14ms                             |
///           |   Checkpoint_3    15ms                             |
///           |   Checkpoint_4    16ms                             |
///           |   Checkpoint_6    17ms                             |
///           |   Checkpoint_6    18ms (Error)                     |
///           | Evaluation                                         | 3 state changes:
///           |                                                    | - Ok (indirect)
///           |                                                    | - Expired (indirect) activation:5ms,
///           |                                                    | - Deactivated        deactivation:19ms
/// ========= ==================================================== ====================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, EvaluationCycle_Spawn_and_Terminate)
{
    // 1
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());

    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::running, activeFunctionGroupStateIds.at(0), false,
                                  (11 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());

    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(0), false,
                                  (19 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());

    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::off, activeFunctionGroupStateIds.at(0), false,
                                  (20 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(9).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(9)
        .WillOnce(Return(10 * 1000 * 1000))
        .WillOnce(Return(11 * 1000 * 1000))
        .WillOnce(Return(12 * 1000 * 1000))
        .WillOnce(Return(13 * 1000 * 1000))
        .WillOnce(Return(14 * 1000 * 1000))
        .WillOnce(Return(15 * 1000 * 1000))
        .WillOnce(Return(16 * 1000 * 1000))
        .WillOnce(Return(17 * 1000 * 1000))
        .WillOnce(Return(18 * 1000 * 1000));
    // no transition from 6->6
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(2).WillOnce(Return(6)).WillOnce(Return(6));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_4);
    logicalSupervision0_p->updateData(checkpoint_6);
    logicalSupervision0_p->updateData(checkpoint_6);

    EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(3);
    logCheck.capture();
    logicalSupervision0_p->evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(
        __LINE__,
        {{"DEBUG", "OK"}, {"WARNING", "EXPIRED", "no transition from checkpoint 6 to 6"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (19 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate and Spawn process within evaluation cycle**
///
/// ========= ==================================================== ====================== =================
/// Test Step Description                                          getStatus()            getTimestamp()
/// ========= ==================================================== ====================== =================
///   Setup   | Activate Logical Supervision 0                     | Ok
///     1     | Process update data triggers                       |
///           |   Supervised Process[1&2] activeFG[0] SigTerm      |
///           |     timestamp: 5 ms                                |
///           |   Supervised Process[1&2] activeFG[0] Terminated   |
///           |     timestamp: 6  ms                               |
///           |   Supervised Process[1&2] activeFG[0] Initializing |
///           |     timestamp: 8  ms                               |
///           |   Supervised Process[1&2] activeFG[0] Running      |
///           |     timestamp: 9  ms                               |
///           | Checkpoint update data triggers                    |
///           |   Initial_0       10ms                             |
///           |   Checkpoint_2    11ms                             |
///           |   Checkpoint_3    12ms                             |
///           |   Checkpoint_5    13ms                             |
///           |   Checkpoint_2    14ms                             |
///           |   Checkpoint_3    15ms                             |
///           |   Checkpoint_4    16ms                             |
///           |   Checkpoint_6    17ms                             |
///           |   Checkpoint_6    18ms (Error)                     |
///           | Evaluation                                         | 3 state changes:
///           |                                                    | - Deactivate
///           |                                                    |    (indirect)
///           |                                                    | - Ok (indirect)      activation:5ms,
///           |                                                    | - Expired            checkpoint:18ms
/// ========= ==================================================== ====================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, EvaluationCycle_Terminate_and_Spawn)
{
    // Setup
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());
    evaluateAndExpectLogCalls(ELogMsg::ok, (6 * 1000 * 1000));

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (5 * 1000 * 1000));

    // 1
    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::sigterm, activeFunctionGroupStateIds.at(0), true,
                                  (5 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());

    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::off, activeFunctionGroupStateIds.at(0), false,
                                  (6 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());

    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::init, activeFunctionGroupStateIds.at(0), true,
                                  (8 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());

    expectProcessStateUpdateCalls(2, ifexm::ProcessState::EProcState::running, activeFunctionGroupStateIds.at(0), false,
                                  (9 * 1000 * 1000));
    logicalSupervision0_p->updateData(*process1_p.get());
    logicalSupervision0_p->updateData(*process2_p.get());

    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent()).Times(9).WillRepeatedly(Return(false));
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
        .Times(9)
        .WillOnce(Return(10 * 1000 * 1000))
        .WillOnce(Return(11 * 1000 * 1000))
        .WillOnce(Return(12 * 1000 * 1000))
        .WillOnce(Return(13 * 1000 * 1000))
        .WillOnce(Return(14 * 1000 * 1000))
        .WillOnce(Return(15 * 1000 * 1000))
        .WillOnce(Return(16 * 1000 * 1000))
        .WillOnce(Return(17 * 1000 * 1000))
        .WillOnce(Return(18 * 1000 * 1000));
    // no transition from 6->6
    EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getId()).Times(2).WillOnce(Return(6)).WillOnce(Return(6));
    logicalSupervision0_p->updateData(checkpointInitial_0);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_5);
    logicalSupervision0_p->updateData(checkpoint_2);
    logicalSupervision0_p->updateData(checkpoint_3);
    logicalSupervision0_p->updateData(checkpoint_4);
    logicalSupervision0_p->updateData(checkpoint_6);
    logicalSupervision0_p->updateData(checkpoint_6);

    EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(3);
    logCheck.capture();
    logicalSupervision0_p->evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(
        __LINE__,
        {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}, {"WARNING", "EXPIRED", "no transition from checkpoint 6 to 6"}});

    ASSERT_EQ(logicalSupervision0_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervision0_p->getTimestamp(), (18 * 1000 * 1000));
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
