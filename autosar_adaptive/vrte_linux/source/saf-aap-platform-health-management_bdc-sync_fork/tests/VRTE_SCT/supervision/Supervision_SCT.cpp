//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <unistd.h>

#include <csignal>
#include <iostream>
#include <vector>

#include "LoggingMock.h"
#include "MockNotification.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLogger.hpp"
#include "MockProcessState.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/supervision/Alive.hpp"
#include "bosch/vrte/saf/supervision/Deadline.hpp"
#include "bosch/vrte/saf/supervision/Global.hpp"
#include "bosch/vrte/saf/supervision/Local.hpp"
#include "bosch/vrte/saf/supervision/Logical.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;

namespace tests
{
namespace componenttests
{
/// @brief Supervision Component Test
///
/// @page SupervisionCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Supervision_SCT
///      :id: TS_COMPONENT_SUPERVISION
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_SUPERVISION,
///          DD_DATA_LOSS_EVENT,
///          DD_HEAL_CP_SUPERVISION,
///          DD_SUPERVISION_EVALUATION,
///          SWS_PHM_00204
///
///      **Test Scope**
///
///          This component test is focusing on Supervision component.
///          The evaluation of Supervisions is tested
///
///          - :ref:`seq-icheckpointsupervision-inform`. (Direct control of CheckpointObserver)
///          - :ref:`seq-icheckpointsupervision-evaluate`.
///          - :ref:`seq-local-evaluate`.
///          - :ref:`seq-global-evaluate`.
///
///      **Test Step**
///          1. To execute the test, run the following command::
///
///                 ./Supervision_SCT
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - Interface Application (ifappl)
///          - Supervision
///
///          The following software components are mocked:
///
///          - Interface Execution Management (ifexm)
///          - Timers
///          - Recovery Notification
///          - Logging
///
///      **Test cases**
///
///      Common configuration setup:
///
///          | Alive Supervision
///          |   Name: "Alive_Supervision"
///          |   Buffer size: 50
///          |   Reference cycle: 15ms
///          |   Tolerance cycle: 0
///          |   minAliveIndications: 1
///          |   maxAliveIndications: 3
///          |   isMinCheckDisabled: false
///          |   isMaxCheckDisabled: false
///          |   reFunctionGroupStates: [0, 5, 42]
///          | Alive Supervision
///          |   Name: "Alive_Supervision_Degraded"
///          |   Buffer size: 50
///          |   Reference cycle: 15ms
///          |   Tolerance cycle: 0
///          |   minAliveIndications: 1
///          |   maxAliveIndications: 2
///          |   isMinCheckDisabled: false
///          |   isMaxCheckDisabled: false
///          |   reFunctionGroupStates: [70]
///          | Deadline Supervision
///          |   Name: "Deadline_Supervision"
///          |   Buffer size: 20
///          |   maxDeadline: 10ms
///          |   minDeadline:  4ms
///          |   isMinCheckDisabled: false
///          |   isMaxCheckDisabled: false
///          |   reFunctionGroupStates: [0, 5, 42]
///          | Deadline Supervision
///          |   Name: "Deadline_Supervision_Degraded"
///          |   Buffer size: 20
///          |   maxDeadline: 8ms
///          |   minDeadline:  4ms
///          |   isMinCheckDisabled: false
///          |   isMaxCheckDisabled: false
///          |   reFunctionGroupStates: [70]
///          | Logical Supervision
///          |   Name: "Logical_Supervision"
///          |   Buffer size: 20
///          |   reFunctionGroupStates: [0, 5, 42]
///          |   Graph:
///
///           .. uml::
///
///              object Initial_0 {
///                  ID 0
///              }
///              object Checkpoint_1 {
///                  ID 1
///              }
///              object Final_2 {
///                  ID 2
///              }
///              Initial_0 --> Checkpoint_1
///              Checkpoint_1 --> Final_2
///
///          | Local Supervision
///          |   Name: "Local_Supervision"
///          |   Buffer size: 50
///          |   Alive: "Alive_Supervision", "Alive_Supervision_Degraded"
///          |   Deadline: "Deadline_Supervision", "Deadline_Supervision_Degraded"
///          |   Logical: "Logical_Supervision"
///          | Global_Supervision
///          |   Name: "Global_Supervision"
///          |   Buffer size: 50
///          |   Local: "Local_Supervision"
///          |   Supervision cycle: 15ms
///          |   Supervision cycle tolerance: [100ms, 100ms, 100ms, 0ms]
///
///      .. doxygenpage:: SupervisionCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class Supervision_SCT : public ::testing::Test
{
public:
    Supervision_SCT()
    {
    }
    void SetUp()
    {
        expectLogDebug();

        // Setup Supervisions
        ifexm::ProcessCfg processCfg1;
        processCfg1.processShortName = "Process1";
        processCfg1.processId = 1;
        processState1_p = std::make_unique<ifexm::MockProcessState>(processCfg1);
        refProcesses.push_back(processState1_p.get());

        aliveCheckpoint_p = std::make_unique<ifappl::CheckpointObserver>("aliveCheckpoint", 0);
        deadlineSource_p = std::make_unique<ifappl::CheckpointObserver>("deadlineSource", 1);
        deadlineTarget_p = std::make_unique<ifappl::CheckpointObserver>("deadlineTarget", 2);
        logicalInitial_p = std::make_unique<ifappl::CheckpointObserver>("Initial_0", 0);
        logicalCheckpoint_p = std::make_unique<ifappl::CheckpointObserver>("Checkpoint_1", 1);
        logicalFinal_p = std::make_unique<ifappl::CheckpointObserver>("Final_2", 2);

        supervision::AliveSupervisionCfg aliveConfig(*aliveCheckpoint_p, refFunctionGroupStateIds);
        aliveConfig.aliveReferenceCycle = 15U * 1000U * 1000U;  // 15ms
        aliveConfig.cfgName_p = "Alive_Supervsion";
        aliveConfig.failedCyclesTolerance = 0;
        aliveConfig.minAliveIndications = 1;
        aliveConfig.maxAliveIndications = 3;
        aliveConfig.isMinCheckDisabled = false;
        aliveConfig.isMaxCheckDisabled = false;
        aliveConfig.checkpointBufferSize = 50;
        aliveSupervision_p = std::make_unique<supervision::Alive>(aliveConfig);

        supervision::AliveSupervisionCfg aliveConfigDegraded(*aliveCheckpoint_p, refFunctionGroupStateIdsDegraded);
        aliveConfigDegraded.aliveReferenceCycle = 15U * 1000U * 1000U;  // 15ms
        aliveConfigDegraded.cfgName_p = "Alive_Supervsion_Degraded";
        aliveConfigDegraded.failedCyclesTolerance = 0;
        aliveConfigDegraded.minAliveIndications = 1;
        aliveConfigDegraded.maxAliveIndications = 2;
        aliveConfigDegraded.isMinCheckDisabled = false;
        aliveConfigDegraded.isMaxCheckDisabled = false;
        aliveConfigDegraded.checkpointBufferSize = 50;
        aliveSupervision_degraded_p = std::make_unique<supervision::Alive>(aliveConfigDegraded);

        supervision::DeadlineSupervisionCfg deadlineConfig(*deadlineSource_p, *deadlineTarget_p,
                                                           refFunctionGroupStateIds, refProcesses);
        deadlineConfig.cfgName_p = "Deadline_Supervision";
        deadlineConfig.checkpointBufferSize = 20;
        deadlineConfig.maxDeadline = 10 * 1000U * 1000U;  // 10ms
        deadlineConfig.minDeadline = 4 * 1000U * 1000U;   // 4ms
        deadlineConfig.isMinCheckDisabled = false;
        deadlineConfig.isMaxCheckDisabled = false;
        deadlineConfig.checkpointBufferSize = 20;
        deadlineSupervision_p = std::make_unique<supervision::Deadline>(deadlineConfig);

        supervision::DeadlineSupervisionCfg deadlineConfigDegraded(*deadlineSource_p, *deadlineTarget_p,
                                                                   refFunctionGroupStateIdsDegraded, refProcesses);
        deadlineConfigDegraded.cfgName_p = "Deadline_Supervision_Degraded";
        deadlineConfigDegraded.checkpointBufferSize = 20;
        deadlineConfigDegraded.maxDeadline = 8 * 1000U * 1000U;  // 8ms
        deadlineConfigDegraded.minDeadline = 4 * 1000U * 1000U;  // 4ms
        deadlineConfigDegraded.isMinCheckDisabled = false;
        deadlineConfigDegraded.isMaxCheckDisabled = false;
        deadlineConfigDegraded.checkpointBufferSize = 20;
        deadlineSupervision_degraded_p = std::make_unique<supervision::Deadline>(deadlineConfigDegraded);

        // Logical
        ara::core::Vector<supervision::Logical::GraphElement> graph;
        ara::core::Vector<supervision::Logical::GraphElement*> entries;
        graph.emplace_back(*logicalInitial_p, false);
        graph.emplace_back(*logicalCheckpoint_p, false);
        graph.emplace_back(*logicalFinal_p, true);
        graph.at(0).addValidNextGraphElement(graph.at(1));
        graph.at(1).addValidNextGraphElement(graph.at(2));
        entries.push_back(&graph.at(0));
        supervision::LogicalSupervisionCfg logicalCfg(refFunctionGroupStateIds, refProcesses);
        logicalCfg.cfgName_p = "Logical_Supervision";
        logicalCfg.checkpointBufferSize = 20;
        logicalSupervision_p = std::make_unique<supervision::Logical>(logicalCfg);
        logicalSupervision_p->addGraph(entries, graph);

        // Local
        supervision::LocalSupervisionCfg localConfig;
        localConfig.cfgName_p = "Local_Supervision";
        localConfig.checkpointEventBufferSize = 50;
        localSupervision_p = std::make_unique<supervision::Local>(localConfig);

        aliveSupervision_p->attachObserver(*localSupervision_p);
        aliveSupervision_degraded_p->attachObserver(*localSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*aliveSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*aliveSupervision_degraded_p);

        deadlineSupervision_p->attachObserver(*localSupervision_p);
        deadlineSupervision_degraded_p->attachObserver(*localSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*deadlineSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*deadlineSupervision_degraded_p);

        ara::core::Vector<timers::NanoSecondType> tolerances{100 * 1000 * 1000 /*FGS 0*/, 100 * 1000 * 1000 /*FGS 5*/,
                                                             100 * 1000 * 1000 /*FGS 42*/, 0 /*FGS 70*/};

        auto mergedFgStates = refFunctionGroupStateIds;
        mergedFgStates.insert(mergedFgStates.end(), refFunctionGroupStateIdsDegraded.begin(),
                              refFunctionGroupStateIdsDegraded.end());

        supervision::GlobalSupervisionCfg globalConfig(mergedFgStates, tolerances);
        globalConfig.cfgName_p = "Global_Supervision";
        globalConfig.localEventBufferSize = 50;
        globalSupervision_p = std::make_unique<supervision::Global>(globalConfig);
        localSupervision_p->attachObserver(*globalSupervision_p);
        globalSupervision_p->registerLocalSupervision(*localSupervision_p);

        // Logger mocks
        loggingMock_ptr = ara_logging_mock;  // defined in #include "LoggingMock.h"
        loggerMock_ptr = ara_logger_mock;    // defined in #include "LoggingMock.h"
    }
    void TearDown()
    {
        loggingMock_ptr.reset();
        loggerMock_ptr.reset();
    }
    ~Supervision_SCT()
    {
        ara_logging_mock.reset();
        ara_logger_mock.reset();
    }

    timers::NanoSecondType& monotonicClock{timers::mockReturnValueGetMonotonicSystemClock};

    std::unique_ptr<ifappl::CheckpointObserver> aliveCheckpoint_p;
    std::unique_ptr<ifappl::CheckpointObserver> deadlineSource_p;
    std::unique_ptr<ifappl::CheckpointObserver> deadlineTarget_p;
    std::unique_ptr<ifappl::CheckpointObserver> logicalInitial_p;
    std::unique_ptr<ifappl::CheckpointObserver> logicalCheckpoint_p;
    std::unique_ptr<ifappl::CheckpointObserver> logicalFinal_p;

    ara::core::Vector<int16_t> refFunctionGroupStateIds{0, 5, 42}, refFunctionGroupStateIdsDegraded{70};

    std::unique_ptr<ifexm::MockProcessState> processState1_p;
    ara::core::Vector<ifexm::ProcessState*> refProcesses;

    std::unique_ptr<supervision::Alive> aliveSupervision_p;
    std::unique_ptr<supervision::Alive> aliveSupervision_degraded_p;
    std::unique_ptr<supervision::Deadline> deadlineSupervision_p;
    std::unique_ptr<supervision::Deadline> deadlineSupervision_degraded_p;
    std::unique_ptr<supervision::Logical> logicalSupervision_p;
    std::unique_ptr<supervision::Local> localSupervision_p;
    std::unique_ptr<supervision::Global> globalSupervision_p;

    // logger mocks
    std::shared_ptr<ara::log::LoggingMock> ara_logging_mock{std::make_shared<ara::log::LoggingMock>()};
    std::shared_ptr<ara::log::LoggerMock> ara_logger_mock{std::make_shared<ara::log::LoggerMock>()};

    inline void expectLogDebug()
    {
        // We do not need to track the number of debug messages, this would break all the time
        // and there is no added value
        EXPECT_CALL(*ara_logger_mock, LogDebug()).Times(::testing::AnyNumber()).WillRepeatedly([]() {
            ara::log::LogLevel logLevelDebug = ara::log::LogLevel::kDebug;
            ara::log::Logger ctxt("ctxId", "ctxDescription", logLevelDebug);
            return ara::log::LogStream(logLevelDebug, ctxt);
        });
    }

    inline void expectLogWarnTimes(int warnCallCount)
    {
        EXPECT_CALL(*ara_logger_mock, LogWarn()).Times(warnCallCount).WillRepeatedly([]() {
            ara::log::LogLevel logLevelWarn = ara::log::LogLevel::kWarn;
            ara::log::Logger ctxt("ctxId", "ctxDescription", logLevelWarn);
            return ara::log::LogStream(logLevelWarn, ctxt);
        });
    }
};

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: De-/Activate Supervision via Process Function Group States**
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///     1     | Check Supervision status after construction                     | Alive Status: Deactivated
///           |                                                                 | Deadline Status: Deactivated
///           |                                                                 | Logical Status: Deactivated
///           |                                                                 | Local Status: Deactivated
///           |                                                                 | Global Status: Deactivated
///     2     | Activate Supervisions for FunctionGroupState 42                 | Alive Status: OK
///           | Report running for process(es)                                  | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     3     | Deactivate Supervisions for FunctionGroupState 42               | Alive Status: Deactivated
///           | Report SigTerm for process(es)                                  | Deadline Status: Deactivated
///           |                                                                 | Logical Status: Deactivated
///           |                                                                 | Local Status: Deactivated
///           |                                                                 | Global Status: Deactivated
///     4     | Deactivate Supervisions for FunctionGroupState 99               | Alive Status: Deactivated
///           | Report running for process(es)                                  | Deadline Status: Deactivated
///           |                                                                 | Logical Status: Deactivated
///           |                                                                 | Local Status: Deactivated
///           |                                                                 | Global Status: Deactivated
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, ActivationViaFunctionGroup)
{
    // 1
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(3)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(3).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    logicalSupervision_p->updateData(*refProcesses.at(0));

    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 3
    monotonicClock = (20 * 1000 * 1000);  // 20ms
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(3)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::sigterm));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(3).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    logicalSupervision_p->updateData(*refProcesses.at(0));

    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 4
    monotonicClock = (30 * 1000 * 1000);  // 10ms
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(3)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(99));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(0);
    aliveSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    logicalSupervision_p->updateData(*refProcesses.at(0));

    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simulate data loss event caused by Buffer**
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///     1     | Activate Supervisions                                           | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     2     | Report valid checkpoint data for checkpoint based Supervisions  | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     3     | Report data loss to checkpoint based Supervisions               | Alive Status: Expired
///           |                                                                 | Deadline Status: Expired
///           |                                                                 | Logical Status: Expired
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Stopped
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, DataLossEventBuffer)
{
    // 1
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(3)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(0));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(3).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    logicalSupervision_p->updateData(*refProcesses.at(0));

    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    // Alive
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (12 * 1000 * 1000);  // 12ms
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (15 * 1000 * 1000);  // 15ms

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (19 * 1000 * 1000);  // 19ms
    deadlineTarget_p->pushData(monotonicClock);
    monotonicClock = (20 * 1000 * 1000);  // 20ms

    // Logical
    logicalInitial_p->pushData(monotonicClock);
    monotonicClock = (21 * 1000 * 1000);  // 21ms
    logicalCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (22 * 1000 * 1000);  // 22ms
    logicalFinal_p->pushData(monotonicClock);

    monotonicClock = (29 * 1000 * 1000);  // 29ms
    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 3
    // Alive
    aliveCheckpoint_p->setDataLossEvent(true);
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (31 * 1000 * 1000);  // 31ms
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (34 * 1000 * 1000);  // 34ms

    // Deadline
    deadlineSource_p->setDataLossEvent(true);
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (38 * 1000 * 1000);  // 38ms
    deadlineTarget_p->setDataLossEvent(true);
    deadlineTarget_p->pushData(monotonicClock);
    monotonicClock = (39 * 1000 * 1000);  // 39ms

    // Logical
    logicalInitial_p->setDataLossEvent(true);
    logicalInitial_p->pushData(monotonicClock);

    monotonicClock = (48 * 1000 * 1000);  // 48ms

    expectLogWarnTimes(5);
    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simulate data loss event caused by Clock**
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///     1     | Activate Supervisions                                           | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical (no dependency to clock)
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     2     | Report clock error to checkpoint based Supervisions             | Alive Status: Expired
///           |                                                                 | Deadline Status: Expired
///           |                                                                 | Logical (no dependency to clock)
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Stopped
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, DataLossEventClock)
{
    // 1
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(2)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(2).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));

    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2.
    // Alive
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (12 * 1000 * 1000);  // 12ms
    aliveCheckpoint_p->pushData(0);       // error = 0ms
    monotonicClock = (15 * 1000 * 1000);  // 15ms

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    deadlineTarget_p->pushData(0);  // error = 0ms

    monotonicClock = (20 * 1000 * 1000);  // 20ms
    expectLogWarnTimes(4);
    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);

    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Healing of checkpoint based Supervisions**
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///     1     | Activate Supervisions                                           | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     2     | Report valid checkpoint data for checkpoint based Supervisions  | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     3     | Report checkpiont data that cause checkpoint based Supervision  | Alive Status: Expired
///           | to fail                                                         | Deadline Status: Expired
///           |                                                                 | Logical Status: Expired
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Stopped
///     4     | Report valid checkpoint data for checkpoint based Supervisions  | Alive Status: Expired
///           |                                                                 | Deadline Status: Expired
///           |                                                                 | Logical Status: Expired
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Stopped
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, HealingCheckpointSupervisions)
{
    // 1. Activate supervisions
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(3)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(0));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(3).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    logicalSupervision_p->updateData(*refProcesses.at(0));

    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2. Report valid checkpoint data for checkpoint based Supervisions
    // Alive (Started at 10ms cycles are: 10ms, 25ms, 40ms, 55ms)
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (12 * 1000 * 1000);  // 12ms
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (15 * 1000 * 1000);  // 15ms

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (19 * 1000 * 1000);  // 19ms
    deadlineTarget_p->pushData(monotonicClock);
    monotonicClock = (20 * 1000 * 1000);  // 20ms

    // Logical
    logicalInitial_p->pushData(monotonicClock);
    monotonicClock = (21 * 1000 * 1000);  // 21ms
    logicalCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (22 * 1000 * 1000);  // 22ms
    logicalFinal_p->pushData(monotonicClock);

    monotonicClock = (29 * 1000 * 1000);  // 29ms
    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 3. Report checkpiont data that cause checkpoint based Supervision to fail
    // Alive (Started at 10ms cycles are: 10ms, 25ms, 40ms, 55ms)
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (30 * 1000 * 1000);  // 30ms
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (31 * 1000 * 1000);  // 31ms
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (32 * 1000 * 1000);  // 32ms
    aliveCheckpoint_p->pushData(monotonicClock);

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (43 * 1000 * 1000);  // 43ms
    deadlineTarget_p->pushData(monotonicClock);
    monotonicClock = (44 * 1000 * 1000);  // 44ms

    // Logical
    logicalCheckpoint_p->pushData(monotonicClock);
    logicalFinal_p->pushData(monotonicClock);
    monotonicClock = (45 * 1000 * 1000);  // 45ms

    expectLogWarnTimes(5);
    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 4. Report valid checkpoint data to checkpoint based Supervisions
    // Alive (Started at 10ms cycles are: 10ms, 25ms, 40ms, 55ms)
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (46 * 1000 * 1000);  // 46ms
    aliveCheckpoint_p->pushData(monotonicClock);

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (50 * 1000 * 1000);  // 50ms
    deadlineTarget_p->pushData(monotonicClock);
    monotonicClock = (51 * 1000 * 1000);  // 51ms

    // Logical
    logicalInitial_p->pushData(monotonicClock);
    monotonicClock = (52 * 1000 * 1000);  // 52ms
    logicalCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (53 * 1000 * 1000);  // 53ms
    logicalFinal_p->pushData(monotonicClock);

    monotonicClock = (55 * 1000 * 1000);  // 55ms
    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that checkpoint-based supervisions failed status are reflected only after evaluation trigger**
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///     1     | Activate Supervisions                                           | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     2     | Report valid checkpoint data for checkpoint based Supervisions  | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     3     | Report checkpoint data that cause checkpoint based Supervision  | No change in status
///           | to fail without trigger of evaluation                           |
///     4     | Trigger evaluation                                              | Alive Status: Expired
///           |                                                                 | Deadline Status: Expired
///           |                                                                 | Logical Status: Expired
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Stopped
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, EvaluationTrigger)
{
    // 1. Activate supervisions
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(3)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(0));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(3).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    logicalSupervision_p->updateData(*refProcesses.at(0));

    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2. Report valid checkpoint data for checkpoint based Supervisions
    // Alive (Started at 10ms cycles are: 10ms, 25ms, 40ms, 55ms)
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (12 * 1000 * 1000);  // 12ms
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (15 * 1000 * 1000);  // 15ms

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (19 * 1000 * 1000);  // 19ms
    deadlineTarget_p->pushData(monotonicClock);
    monotonicClock = (20 * 1000 * 1000);  // 20ms

    // Logical
    logicalInitial_p->pushData(monotonicClock);
    monotonicClock = (21 * 1000 * 1000);  // 21ms
    logicalCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (22 * 1000 * 1000);  // 22ms
    logicalFinal_p->pushData(monotonicClock);

    monotonicClock = (29 * 1000 * 1000);  // 29ms
    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 3. Report checkpoint data that cause checkpoint based Supervision to fail without trigger of evaluation
    // Alive (Started at 10ms cycles are: 10ms, 25ms, 40ms, 55ms)
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (30 * 1000 * 1000);  // 30ms
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (31 * 1000 * 1000);  // 31ms
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (32 * 1000 * 1000);  // 32ms
    aliveCheckpoint_p->pushData(monotonicClock);

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (43 * 1000 * 1000);  // 43ms
    deadlineTarget_p->pushData(monotonicClock);
    monotonicClock = (44 * 1000 * 1000);  // 44ms

    // Logical
    logicalCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (45 * 1000 * 1000);  // 45ms
    logicalFinal_p->pushData(monotonicClock);

    monotonicClock = (47 * 1000 * 1000);  // 47ms
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 4. Trigger evaluation
    expectLogWarnTimes(5);
    aliveSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    logicalSupervision_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that checkpoint supervision events are updated chronologically in local and global
/// supervisions**
///
/// ========= ================================================================== ====================================
/// Test Step Description                                                        Expected Result
/// ========= ================================================================== ====================================
///   Setup   | Checkpoints: alive, deadline                                     |
///           | Supervisions: alive, alive_degraded, deadline, deadline_degraded |
///           | Function Group 1 (42): alive, deadline                           |
///           | Function Group 2 (70): alive_degraded, deadline_degraded         |
///           | All supervisions are configured for same process.                |
///           | All supervisions are configured for same local supervision.      |
///     1     | Initial state                                                    | All supervisions are deactivated.
///     2     | Process is running. Function group 1 (42) is activated.          | alive: ok
///           |                                                                  | alive_degraded: deactivated
///           |                                                                  | deadline: ok
///           |                                                                  | deadline_degraded: deactivated
///           |                                                                  | local: ok
///           |                                                                  | global: ok
///     3     | Report incorrect alive and deadline supervision.                 | alive: expired
///           |                                                                  | alive_degraded: deactivated
///           |                                                                  | deadline: expired
///           |                                                                  | deadline_degraded: deactivated
///           |                                                                  | local: expired
///           |                                                                  | global: expired
///     4     | Process is running. Function group 1 (42) is deactivated.        | alive: deactivated
///           | Function group 2 (70) is activated.                              | alive_degraded: ok
///           |                                                                  | deadline: deactivated
///           |                                                                  | deadline_degraded: ok
///           |                                                                  | local: deactivated, ok
///           |                                                                  | global: deactivated, ok
/// ========= ================================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, TimeSortedEvents)
{
    // 1. Initial state
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision_degraded_p->getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2. Activate function group 1 (42)
    monotonicClock = (10 * 1000 * 1000);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(4)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(5).WillRepeatedly(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(3).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    aliveSupervision_degraded_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_degraded_p->updateData(*refProcesses.at(0));
    globalSupervision_p->updateData(*refProcesses.at(0));

    monotonicClock = (12 * 1000 * 1000);
    expectLogDebug();  // alive(1),deadline(1),local(1),global(1)
    aliveSupervision_p->evaluate(monotonicClock + 1);
    aliveSupervision_degraded_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_degraded_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(aliveSupervision_degraded_p->getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 3. Report incorrect alive and deadline supervision
    // Alive
    monotonicClock = (20 * 1000 * 1000);
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (22 * 1000 * 1000);
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (24 * 1000 * 1000);
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (26 * 1000 * 1000);
    aliveCheckpoint_p->pushData(monotonicClock);

    // Deadline
    monotonicClock = (21 * 1000 * 1000);
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (33 * 1000 * 1000);
    deadlineTarget_p->pushData(monotonicClock);

    monotonicClock = (36 * 1000 * 1000);
    expectLogWarnTimes(4);  // alive(1),deadline(1),local(1),global(1)
    aliveSupervision_p->evaluate(monotonicClock + 1);
    aliveSupervision_degraded_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_degraded_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::expired);
    ASSERT_EQ(aliveSupervision_degraded_p->getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 4. Deactivate function group 1 (42) and activate function group 2 (70)
    monotonicClock = (40 * 1000 * 1000);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(4)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::sigterm));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(5).WillRepeatedly(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(3).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    aliveSupervision_degraded_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_degraded_p->updateData(*refProcesses.at(0));
    globalSupervision_p->updateData(*refProcesses.at(0));

    monotonicClock = (42 * 1000 * 1000);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(4)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(5).WillRepeatedly(Return(70));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(3).WillRepeatedly(Return(monotonicClock));
    aliveSupervision_p->updateData(*refProcesses.at(0));
    aliveSupervision_degraded_p->updateData(*refProcesses.at(0));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_degraded_p->updateData(*refProcesses.at(0));
    globalSupervision_p->updateData(*refProcesses.at(0));

    monotonicClock = (44 * 1000 * 1000);
    expectLogDebug();  // alive(2),deadline(2),local(2),global(2)
    aliveSupervision_p->evaluate(monotonicClock + 1);
    aliveSupervision_degraded_p->evaluate(monotonicClock + 1);
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_degraded_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::Alive::EStatus::deactivated);
    ASSERT_EQ(aliveSupervision_degraded_p->getStatus(), supervision::Alive::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that expiration time is updated correctly in global supervision when function group state
/// changes**
///
/// ========= ================================================================== ====================================
/// Test Step Description                                                        Expected Result
/// ========= ================================================================== ====================================
///   Setup   | Checkpoints: deadline                                            |
///           | Supervisions: deadline, deadline_degraded                        |
///           | Function Group 1 (42): deadline                                  |
///           | Function Group 2 (70): deadline_degraded                         |
///           | All supervisions are configured for same process.                |
///           | All supervisions are configured for same local supervision.      |
///     1     | Initial state                                                    | All supervisions are deactivated.
///     2     | Process is running. Function group 1 (42, 100ms expiration time) | deadline: ok
///           | is activated.                                                    | deadline_degraded: deactivated
///           |                                                                  | local: ok
///           |                                                                  | global: ok
///     3     | Report incorrect deadline supervision.                           | deadline: expired
///           |                                                                  | deadline_degraded: deactivated
///           |                                                                  | local: expired
///           |                                                                  | global: expired
///     4     | Process is running. Function group 1 (42) is deactivated before  | deadline: deactivated
///           | expiration timeout. Function group 2 (70, 0ms expiration time)   | deadline_degraded: ok
///           | is activated.                                                    | local: deactivated, ok
///           |                                                                  | global: deactivated, ok
///     5     | Report incorrect deadline supervision.                           | deadline: expired
///           |                                                                  | deadline_degraded: deactivated
///           |                                                                  | local: expired
///           |                                                                  | global: stopped
/// ========= ================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(Supervision_SCT, GlobalSupervisionUpdatesExpirationTime)
{
    // 1. Initial state
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2. Activate function group 1 (42, 100ms expiration time)
    monotonicClock = (10 * 1000 * 1000);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(2)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(2).WillRepeatedly(Return(monotonicClock));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_degraded_p->updateData(*refProcesses.at(0));
    globalSupervision_p->updateData(*refProcesses.at(0));

    monotonicClock = (12 * 1000 * 1000);
    expectLogDebug();
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_degraded_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 3. Report incorrect deadline supervision
    monotonicClock = (21 * 1000 * 1000);
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (33 * 1000 * 1000);
    deadlineTarget_p->pushData(monotonicClock);

    monotonicClock = (36 * 1000 * 1000);
    expectLogWarnTimes(3);  // deadline(1),local(1),global(1)
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_degraded_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 4. Deactivate function group 1 (42) and activate function group 2 (70, 0ms expiration time)
    monotonicClock = (40 * 1000 * 1000);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(2)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::sigterm));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(2).WillRepeatedly(Return(monotonicClock));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_degraded_p->updateData(*refProcesses.at(0));
    globalSupervision_p->updateData(*refProcesses.at(0));

    monotonicClock = (42 * 1000 * 1000);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(2)
        .WillRepeatedly(Return(ifexm::ProcessState::EProcState::running));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(3).WillRepeatedly(Return(70));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(2).WillRepeatedly(Return(monotonicClock));
    deadlineSupervision_p->updateData(*refProcesses.at(0));
    deadlineSupervision_degraded_p->updateData(*refProcesses.at(0));
    globalSupervision_p->updateData(*refProcesses.at(0));

    monotonicClock = (44 * 1000 * 1000);
    expectLogDebug();
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_degraded_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 5. Report incorrect deadline supervision
    monotonicClock = (45 * 1000 * 1000);
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (55 * 1000 * 1000);
    deadlineTarget_p->pushData(monotonicClock);

    expectLogWarnTimes(3);  // deadline(1),local(1),global(1)
    deadlineSupervision_p->evaluate(monotonicClock + 1);
    deadlineSupervision_degraded_p->evaluate(monotonicClock + 1);
    localSupervision_p->evaluate(monotonicClock + 1);
    globalSupervision_p->evaluate(monotonicClock + 1);
    ASSERT_EQ(deadlineSupervision_p->getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision_degraded_p->getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    delete ifexm::s_mockProcessState_p;

    return result;
}
