//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
// Copyright (c) 2021 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================

#define private protected
#include "bosch/vrte/saf/supervision/Deadline.hpp"
#undef private

#include <algorithm>
#include <utility>

#include "MockLocal.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessStateTracker.hpp"
#include "ara/core/vector.h"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::An;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::Sequence;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of class Deadline
///
/// @page DeadlineUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Deadline_UT
///     :id: TS_UT_SUPERVISION-DEADLINE
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION,
///         DD_DATA_LOSS_EVENT
///     :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_ASWS_HM_00294,
///         test_SWS_PHM_00241,
///         test_SWS_PHM_00242,
///         test_SWS_PHM_00243,
///         test_ASWS_HM_00228,
///         test_ASWS_HM_00229,
///         test_ASWS_HM_00354,
///         test_TPS_MANI_03573,
///         test_SWS_PHM_00240,
///         test_ASWS_HM_00299,
///         test_TPS_MANI_03574,
///         test_TPS_MANI_03509,
///         test_TPS_MANI_03511,
///         test_SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028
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
///         Test design consists of:
///
///             * Equivalence classes for configuration parameters with boundary analysis
///             * Requirements-based tests
///             * State Transition Testing, covering each transition including the boundaries of transition conditions
///             * Interface has been tested by covering input arguments with equivalence classes and boundary analysis
///
///     A Deadline supervision is configured by the following struct :cpp:class:`bosch::vrte::saf::supervision::DeadlineSupervisionCfg`.
///     For the configuration, the following equivalence classes exist:
///
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | Parameter           | Type         | Class                            | Configuration                                                                  |
///        +=====================+==============+==================================+================================================================================+
///        | cfgName_p           | Valid        | [any string]                     | | multi-char string: `CfgCommon`_                                              |
///        |                     |              |                                  | | empty string: `CfgEmptyName`_                                                |
///        |                     +--------------+----------------------------------+--------------------------------------------------------------------------------+
///        |                     | Invalid      | [nullptr]                        | Case covered by tooling, mandatory DSL value                                   |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | activeFGStates      | Valid        | [>= 1 FG State]                  | | 1: `CfgCommon`_                                                              |
///        |                     |              |                                  | | 2: All other configurations                                                  |
///        |                     +--------------+----------------------------------+--------------------------------------------------------------------------------+
///        |                     | Invalid      | [no FG State configured]         | Case covered by tooling, mandatory DSL value                                   |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | checkpointBufferSize| Valid        | [0 <= UINT16_MAX]                | | 0: `CfgLowerBoundaryBufferSize`_ ,                                           |
///        |                     |              |                                  | | 20: `CfgCommon`_,                                                            |
///        |                     |              |                                  | | UINT16_MAX: `CfgUpperBoundaryBufferSize`_                                    |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | processes           | Valid        | [1 Process],                     | | 1: All other configurations,                                                 |
///        |                     |              | [>=2 Processes]                  | | 2: `CfgTwoProcesses`_                                                        |
///        |                     +--------------+----------------------------------+--------------------------------------------------------------------------------+
///        |                     | Invalid      | [0 Processes]                    | Case covered by tooling VRTE_AS_161                                            |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | startupconfig.      | Valid        | [min],                           | | execErrorMin:0: `VerifyProcessExecutionError`_                               |
///        | processExecError    |              | [mid],                           | | execErrorMid1:100, execErrorMid2:420: `VerifyProcessExecutionError`_         |
///        |                     |              | [max]                            | | execErrorMax:UINT32_MAX: `VerifyProcessExecutionError`_                      |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | minDeadline         | Valid        | [0 (no min deadline)],           | | 0: `CfgDisabledMinDeadline`_ ,                                               |
///        |                     |              | [0 < minDeadline < maxDeadline], | | 1: `CfgLowerBoundaryMinDeadline`_                                            |
///        |                     |              | [minDeadline <= 10min]           | | 10 min -1 ns: `CfgUpperBoundaryMinMaxDeadline`_                              |
///        |                     +--------------+----------------------------------+--------------------------------------------------------------------------------+
///        |                     | Invalid      | [minDeadline >=  maxDeadline],   | | Case covered by tooling VRTE_AS_046                                          |
///        |                     |              | [minDeadline > 10min]            | | Case covered by tooling :need:`CONSTR_SAF_DEADLINE_SUPERVISION_MIN_DEADLINE` |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | maxDeadline         | Valid        | [UINT64_MAX (maxDisabled)],      | | `CfgDisabledMaxDeadline`_ ,                                                  |
///        |                     |              | [minDeadline < maxDeadline       | | minDeadline+1: `CfgLowerBoundaryMaxDeadline`_ ,                              |
///        |                     |              | <= 10min]                        | | 10 min: `CfgUpperBoundaryMinMaxDeadline`_                                    |
///        |                     +--------------+----------------------------------+--------------------------------------------------------------------------------+
///        |                     | Invalid      | [maxDeadline <= minDeadline],    | | Case covered by tooling VRTE_AS_046                                          |
///        |                     |              | [maxDeadline > 10min]            | | Case covered by tooling :need:`CONSTR_SAF_DEADLINE_SUPERVISION_MAX_DEADLINE` |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | minDisabled         | Valid        | [true (minDeadline=0), false]    | | true: `CfgDisabledMinDeadline`_ ,                                            |
///        |                     |              |                                  | | false: `CfgCommon`_                                                          |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///        | maxDisabled         | Valid        | [true (maxDeadline=UINT64_MAX),  | | true: `CfgDisabledMaxDeadline`_ ,                                            |
///        |                     |              | false]                           | | false: `CfgCommon`_                                                          |
///        +---------------------+--------------+----------------------------------+--------------------------------------------------------------------------------+
///
///     Each configuration is covered with at least one test case:
///
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | Cfg Id                           |  Parameters                                   |  Test Case                                                                             |
///       +==================================+===============================================+========================================================================================+
///       | _`CfgCommon`                     | | cfgName_p: "CfgCommon"                      | | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                      |
///       |                                  | | checkpointBufferSize: 20                    | | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`_                            |
///       |                                  | | maxDeadline: 10 ms                          | | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243_Extended`_                   |
///       |                                  | | minDeadline:  4 ms                          | | `ReqBasedTest_ASWS_HM_00294_TargetInNextCycle`_                                      |
///       |                                  | | isMinCheckDisabled: false                   | | `ReqBasedTest_ASWS_HM_00228_TargetNotReached_ProcessActivated`_                      |
///       |                                  | | isMaxCheckDisabled: false                   | | `ReqBasedTest_ASWS_HM_00228_TargetNotReached_ProcessActivatedDeactivated`_           |
///       |                                  | | refFuntionGroupStates_r: [10]               | | `ReqBasedTest_ASWS_HM_00229_SourceTwoOrMoreTimes`_                                   |
///       |                                  | | refProcesses_r: ["Process1"]                | | `ReqBasedTest_ASWS_HM_00354_TargetbeforeSource`_                                     |
///       |                                  |                                               | | `ReqBasedTest_ASWS_HM_00299_NeitherTargetNorSource`_                                 |
///       |                                  |                                               | | `Deadline_Process_restart_after_crash_leads_from_ok_to_ok_status`_                   |
///       |                                  |                                               | |                                                                                      |
///       |                                  |                                               | | [...]                                                                                |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgDisabledMinDeadline`        | | cfgName_p: "CfgDisabledMinDeadline"         | `ReqBasedTest_TPS_MANI_03573_MinDeadlineDisabled`_                                     |
///       |                                  | | checkpointBufferSize: 20                    |                                                                                        |
///       |                                  | | maxDeadline: 12 ms                          |                                                                                        |
///       |                                  | | minDeadline:  0                             |                                                                                        |
///       |                                  | | isMinCheckDisabled: true                    |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r: ["Process1"]                |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgDisabledMaxDeadline`        | | cfgName_p: "CfgDisabledMaxDeadline"         | `ReqBasedTest_TPS_MANI_03574_MaxDeadlineDisabled`_                                     |
///       |                                  | | checkpointBufferSize: 20                    |                                                                                        |
///       |                                  | | maxDeadline: UINT64_MAX ns                  |                                                                                        |
///       |                                  | | minDeadline:  4 ms                          |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: true                    |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r: ["Process1"]                |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgTwoProcesses`               | | cfgName_p: "CfgTwoProcesses"                | `VerifyTermination`_                                                                   |
///       |                                  | | checkpointBufferSize: 20                    |                                                                                        |
///       |                                  | | maxDeadline: 10 ms                          |                                                                                        |
///       |                                  | | minDeadline:  4 ms                          |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r:  ["Process1","Process2"]    |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgLowerBoundaryBufferSize`    | | cfgName_p: "CfgLowerBoundaryBufferSize"     | `VerifyHistoryBufferOverflow_WithMinimalBufferSize`_                                   |
///       |                                  | | maxDeadline: 10 ms                          |                                                                                        |
///       |                                  | | checkpointBufferSize: 0                     |                                                                                        |
///       |                                  | | minDeadline:  4 ms                          |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r:  ["Process1"]               |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgUpperBoundaryBufferSize`    | | cfgName_p: "CfgUpperBoundaryBufferSize"     | `VerifyHistoryBufferOverflow_WithMaximalBufferSizes`_                                  |
///       |                                  | | checkpointBufferSize: UINT16_MAX            |                                                                                        |
///       |                                  | | maxDeadline: 10 ms                          |                                                                                        |
///       |                                  | | minDeadline:  4 ms                          |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r:  ["Process1"]               |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgLowerBoundaryMinDeadline`   | | cfgName_p: "CfgLowerBoundaryMinDeadline"    | `ReqBasedTest_CheckpointReport_WithMinimalAndMaximalMinDeadline`_                      |
///       |                                  | | checkpointBufferSize: 20                    |                                                                                        |
///       |                                  | | maxDeadline: 10 ms                          |                                                                                        |
///       |                                  | | minDeadline:  1 ns                          |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r:  ["Process1"]               |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgUpperBoundaryMinMaxDeadline`| | cfgName_p: "CfgUpperBoundaryMinMaxDeadline" | `CheckpointReport_WithMaximalMaxDeadline`_                                             |
///       |                                  | | checkpointBufferSize: 20                    | `ReqBasedTest_CheckpointReport_WithMinimalAndMaximalMinDeadline`_                      |
///       |                                  | | maxDeadline: 10 min                         |                                                                                        |
///       |                                  | | minDeadline:  10 min -1 ns                  |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r:  ["Process1"]               |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgLowerBoundaryMaxDeadline`   | | cfgName_p: "CfgLowerBoundaryMaxDeadline"    | `CheckpointReport_WithMinimalMaxDeadline`_                                             |
///       |                                  | | checkpointBufferSize: 20                    |                                                                                        |
///       |                                  | | maxDeadline: 2 ns                           |                                                                                        |
///       |                                  | | minDeadline:  1 ns                          |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r:  ["Process1"]               |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgEmptyName`                  | | cfgName_p: ""                               | `ConfigNameIsCorrectlyCopied`_                                                         |
///       |                                  | | checkpointBufferSize: 20                    |                                                                                        |
///       |                                  | | maxDeadline: 2 ns                           |                                                                                        |
///       |                                  | | minDeadline:  1 ns                          |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r:  ["Process1"]               |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///       | _`CfgMaxDistanceMinMaxDeadline`  | | cfgName_p: "CfgMaxDistanceMinMaxDeadline"   | `VerifyMaxDistanceBetweenMinAndMaxDeadline`_                                           |
///       |                                  | | checkpointBufferSize: 20                    |                                                                                        |
///       |                                  | | maxDeadline: 10 min                         |                                                                                        |
///       |                                  | | minDeadline:  1 ns                          |                                                                                        |
///       |                                  | | isMinCheckDisabled: false                   |                                                                                        |
///       |                                  | | isMaxCheckDisabled: false                   |                                                                                        |
///       |                                  | | refFuntionGroupStates_r: [10,42]            |                                                                                        |
///       |                                  | | refProcesses_r:  ["Process1"]               |                                                                                        |
///       +----------------------------------+-----------------------------------------------+----------------------------------------------------------------------------------------+
///
///     The core logic of Deadline Supervision can be modeled as a state transition table based on the state machine from detailed design :ref:`Deadline Supervision state machine<supervision-state-machine-overview>`:
///
///     .. uml:: deadline-supervision-state-machine.puml
///
///     Each transition is covered by at least one test.
///
///     Note: Not testing with every ProcessState exhaustively, because the Process Activation/Deactivation/NoChange is determined by ProcessStateTracker class, which is mocked here.
///     Deadline is only passing the states along without any processing. Therefore, the result from ProcessStateTracker, which is either Process Activation/Deactivation/NoChange are treated as
///     individual equivalence classes instead of the ProcessState values.
///
///     **Common transitions valid for any state**
///
///        +-------------+---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        | State       | Input                                 | Action                              | Target State |  TestCase (Parameterized with each state)                        |
///        +=============+=======================================+=====================================+==============+==================================================================+
///        | Any state   | None                                  | None                                | Same state   | `VerifyNoopOperation`_                                           |
///        +             +---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        |             | Checkpoint: Data Loss Shared Memory   | [state!=Expired] Notify Local,      | Expired      | `VerifySharedMemoryOverflow`_                                    |
///        |             |                                       | timestamp=lastSyncTimestamp,        |              |                                                                  |
///        |             |                                       | processExecError=default            |              |                                                                  |
///        +             +---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        |             | Checkpoint: Data Loss HistoryBuffer   | [state!=Expired] Notify Local,      | Expired      | `VerifyHistoryBufferOverflow_viaCheckpointReport`_               |
///        |             |                                       | timestamp=lastSyncTimestamp,        |              |                                                                  |
///        |             |                                       | processExecError=default            |              |                                                                  |
///        +             +---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        |             | ProcessState: Data Loss HistoryBuffer | [state!=Expired] Notify Local,      | Expired      | `VerifyHistoryBufferOverflow_viaProcessStateReport`_             |
///        |             |                                       | timestamp=lastSyncTimestamp,        |              |                                                                  |
///        |             |                                       | processExecError=default            |              |                                                                  |
///        +-------------+---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///
///     **State transitions from Deactivated state**
///
///        +-------------+---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        | State       | Input                                 | Action                              | Target State |  TestCase                                                        |
///        +=============+=======================================+=====================================+==============+==================================================================+
///        | Deactivated | Checkpoint (no data loss)             | None                                | Deactivated  | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`_        |
///        |             |                                       |                                     |              |                                                                  |
///        +             +---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        |             | ProcessState: init/running            | Notify Local,                       | OK           | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`_        |
///        |             | with active fgstate                   | timestamp=init/running timestamp    |              |                                                                  |
///        |             | (Process Activation event)            |                                     |              |                                                                  |
///        +             +---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        |             | ProcessState: any state               | None                                | Deactivated  | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`_        |
///        |             | with inactive fgstate                 |                                     |              |                                                                  |
///        |             | (No Activation/Deactivation event)    |                                     |              |                                                                  |
///        +-------------+---------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///
///     **State transitions from OK state**
///
///        +-------------+---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        | State       | Input                                       | Action                              | Target State |  TestCase                                                                                    |
///        +=============+=============================================+=====================================+==============+==============================================================================================+
///        | OK          | | Checkpoint: Source                        | None                                | OK           | `ReqBasedTest_ASWS_HM_00294_TargetInNextCycle`_                                              |
///        |             | | [evaluation time<maxDeadline]             |                                     |              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source                        | None                                | OK           | `ReqBasedTest_ASWS_HM_00294_TargetInNextCycle`_                                              |
///        |             | | [evaluation time=maxDeadline]             |                                     |              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source                        | Notify Local,                       | Expired      | `ReqBasedTest_ASWS_HM_00228_TargetNotReached_ProcessActivated`_                              |
///        |             | | [evaluation time=maxDeadline+1]           | timestamp=maxDeadline+1,            |              |                                                                                              |
///        |             | |                                           | processExecError=from process config|              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source + Target               | Notify Local,                       | Expired      | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                              |
///        |             | | [Target time = minDeadline-1]             | timestamp=minDeadline-1,            |              | `ReqBasedTest_CheckpointReport_WithMinimalAndMaximalMinDeadline`_                            |
///        |             | |                                           | processExecError=from process config|              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source + Target               | None                                | OK           | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                              |
///        |             | | [Target time = minDeadline]               |                                     |              | `ReqBasedTest_CheckpointReport_WithMinimalAndMaximalMinDeadline`_                            |
///        |             |                                             |                                     |              | `VerifyMaxDistanceBetweenMinAndMaxDeadline`_                                                 |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source + Target               | None                                | OK           | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                              |
///        |             | | [Target time = minDeadline+1]             |                                     |              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source + Target               | None                                | OK           | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                              |
///        |             | | [Target time = maxDeadline-1]             |                                     |              | `CheckpointReport_WithMaximalMaxDeadline`_                                                   |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source + Target               | None                                | OK           | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                              |
///        |             | | [Target time = maxDeadline]               |                                     |              | `CheckpointReport_WithMinimalMaxDeadline`_                                                   |
///        |             |                                             |                                     |              | `VerifyMaxDistanceBetweenMinAndMaxDeadline`_                                                 |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source + Target               | Notify Local,                       | Expired      | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                              |
///        |             | | [Target time = maxDeadline+1]             | timestamp=maxDeadline+1,            |              | `CheckpointReport_WithMinimalMaxDeadline`_                                                   |
///        |             | |                                           | processExecError=from process config|              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | Checkpoint: Source + Source               | Notify Local,timestamp=2nd Source,  | Expired      | `ReqBasedTest_ASWS_HM_00229_SourceTwoOrMoreTimes`_                                           |
///        |             | |                                           | processExecError=from process config|              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | Checkpoint: Target                          |                                     | OK           | `ReqBasedTest_ASWS_HM_00354_TargetbeforeSource`_                                             |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | | ProcessState: (all states except sigterm) |                                     | OK           | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`_                                    |
///        |             | | - idle                                    |                                     |              |                                                                                              |
///        |             | | - starting                                |                                     |              |                                                                                              |
///        |             | | - init                                    |                                     |              |                                                                                              |
///        |             | | - running                                 |                                     |              |                                                                                              |
///        |             | | - terminated                              |                                     |              |                                                                                              |
///        |             | | with active fgstate                       |                                     |              |                                                                                              |
///        |             | | (No Activation/Deactivation event)        |                                     |              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | ProcessState: sigterm                       | Notify Local,                       | Deactivated  | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`_                                    |
///        |             | with active fgstate OR any state            | timestamp=process state timestamp   |              |                                                                                              |
///        |             | with inactive fgstate                       |                                     |              |                                                                                              |
///        |             | (Process Deactivation event)                |                                     |              |                                                                                              |
///        +             +---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | kRecoveredFromCrash event                   | Notify Local,                       | OK           | `Deadline_Process_restart_after_crash_leads_from_ok_to_ok_status`_                           |
///        |             |                                             | timestamp=lastSyncTimestamp         |              |                                                                                              |
///        +-------------+---------------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///
///
///     **State transitions from Expired state**
///
///        +-------------+---------------------------------------------+-------------------------------------+--------------+-------------------------------------------------------------------------+
///        | State       | Input                                       | Action                              | Target State |  TestCase                                                               |
///        +=============+=============================================+=====================================+==============+=========================================================================+
///        | Expired     | Any Checkpoint                              | None                                | Expired      | `ReqBasedTest_ASWS_HM_00229_SourceTwoOrMoreTimes`_                      |
///        +             +---------------------------------------------+-------------------------------------+--------------+-------------------------------------------------------------------------+
///        |             | | ProcessState: (all states except sigterm) | None                                | Expired      | `ExpiredState_IgnoresUninterestingProcessEvent`_                        |
///        |             | | - idle                                    |                                     |              |                                                                         |
///        |             | | - starting                                |                                     |              |                                                                         |
///        |             | | - init                                    |                                     |              |                                                                         |
///        |             | | - running                                 |                                     |              |                                                                         |
///        |             | | - terminated                              |                                     |              |                                                                         |
///        |             | | with active fgstate                       |                                     |              |                                                                         |
///        |             | | (No Activation/Deactivation event)        |                                     |              |                                                                         |
///        +             +---------------------------------------------+-------------------------------------+--------------+-------------------------------------------------------------------------+
///        |             | ProcessState: sigterm                       | Notify Local,                       | Deactivated  | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243_Extended`_      |
///        |             | with active fgstate OR any state            | timestamp=process state timestamp   |              |                                                                         |
///        |             | with inactive fgstate                       |                                     |              |                                                                         |
///        |             | (Process Deactivation event)                |                                     |              |                                                                         |
///        +             +---------------------------------------------+-------------------------------------+--------------+-------------------------------------------------------------------------+
///        |             | kRecoveredFromCrash event                   | Notify Local,                       | OK           |                                                                         |
///        |             |                                             | timestamp=lastSyncTimestamp         |              |                                                                         |
///        +-------------+---------------------------------------------+-------------------------------------+--------------+-------------------------------------------------------------------------+
///
///     Equivalence classes for the interface have been tested in the following test cases:
///
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///        | Interface                                                                                                  | Equivalence Class                   | Test Case                                                                      |
///        +============================================================================================================+=====================================+================================================================================+
///        | `Deadline(bosch::vrte::saf::supervision::Deadline&&)`                                                      | Input:deadline[Any]                 | `VerifyDeadlineDefaultMoveConstructor`_                                        |
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///        | `Deadline(const bosch::vrte::saf::supervision::DeadlineSupervisionCfg)`                                    | Input:cfg=[Any]                     | Construction in every test, e.g.                                               |
///        |                                                                                                            |                                     | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                |
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///        | :cpp:func:`bosch::vrte::saf::supervision::Deadline::~Deadline`                                             | No input or output                  | Implicitly called in every test,                                               |
///        |                                                                                                            |                                     | unregisters from CheckpointObserver                                            |
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///        | `bosch::vrte::saf::supervision::Deadline::updateData(const bosch::vrte::saf::ifappl::CheckpointObserver&)` | Input:checkpoint=[checkpoint]       | `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_                |
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///        | `bosch::vrte::saf::supervision::Deadline::updateData(const bosch::vrte::saf::ifexm::ProcessState&)`        | Input:processState=[Any]            | `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`_                      |
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///        | :cpp:func:`bosch::vrte::saf::supervision::Deadline::evaluate`                                              | Input:timestamp=[0...UINT64_MAX]    | 0:UINT64_MAX: `VerifyDeadlineEvaluation_WithDifferentTimestamps`_              |
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///        | :cpp:func:`bosch::vrte::saf::supervision::Deadline::getStatus`                                             | | Output:status=[ok]                | | Ok, expired: `ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`_ |
///        |                                                                                                            | | Output:status=[expired]           | | deactivated: `ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`_       |
///        |                                                                                                            | | Output:status=[deactivated]       |                                                                                |
///        |                                                                                                            | | Note: Failed is not possible      |                                                                                |
///        |                                                                                                            | | for Deadline Supervision          |                                                                                |
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///        | :cpp:func:`bosch::vrte::saf::supervision::Deadline::getTimestamp`                                          | Output:timestamp=[0...UINT64_MAX]   | `VerifyDeadlineEvaluation_WithDifferentTimestamps`_                            |
///        +------------------------------------------------------------------------------------------------------------+-------------------------------------+--------------------------------------------------------------------------------+
///
///     **Test cases**
///
///     .. doxygenpage:: DeadlineUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

const ara::core::String kCfgCommon = "CfgCommon";
const ara::core::String kCfgDisabledMinDeadline = "CfgDisabledMinDeadline";
const ara::core::String kCfgDisabledMaxDeadline = "CfgDisabledMaxDeadline";
const ara::core::String kCfgTwoProcesses = "CfgTwoProcesses";
const ara::core::String kCfgLowerBoundaryBufferSize = "CfgLowerBoundaryBufferSize";
const ara::core::String kCfgUpperBoundaryBufferSize = "CfgUpperBoundaryBufferSize";
const ara::core::String kCfgLowerBoundaryMinDeadline = "CfgLowerBoundaryMinDeadline";
const ara::core::String kCfgUpperBoundaryMinMaxDeadline = "CfgUpperBoundaryMinMaxDeadline";
const ara::core::String kCfgLowerBoundaryMaxDeadline = "CfgLowerBoundaryMaxDeadline";
const ara::core::String kCfgEmptyName = "CfgEmptyName";
const ara::core::String kCfgMaxDistanceMinMaxDeadline = "CfgMaxDistanceMinMaxDeadline";

constexpr int16_t fgStateMin{0};
constexpr int16_t fgStateMid1{10};
constexpr int16_t fgStateMid2{42};
constexpr int16_t fgStateMax{INT16_MAX};

constexpr uint32_t execErrorMin{0U};
constexpr uint32_t execErrorMid1{100U};
constexpr uint32_t execErrorMid2{420U};
constexpr uint32_t execErrorMax{UINT32_MAX};

const timers::NanoSecondType kMaxDeadline = 10 * 60 * 1000U * 1000U * 1000U;  // 10 min

class Deadline_UT : public ::testing::Test
{
public:
    Deadline_UT()
    {
        ifexm::ProcessCfg processCfg1, processCfg2;
        processCfg1.processShortName = "Process1";
        processCfg1.processId = 1;
        processCfg1.configuredFunctionGroupStates = multipleFuncGrpStatesProcessCfg;
        processCfg1.processExecutionErrors = execErrorsMultipleFGstatesProcessCfg;
        processCfg2.processShortName = "Process2";
        processCfg2.processId = 2;
        processCfg2.configuredFunctionGroupStates = multipleFuncGrpStatesProcessCfg;
        processCfg2.processExecutionErrors = execErrorsMultipleFGstatesProcessCfg;

        processState1_p = std::make_unique<ifexm::ProcessState>(processCfg1);
        processState2_p = std::make_unique<ifexm::ProcessState>(processCfg2);
        refProcesses1.push_back(processState1_p.get());
        refProcesses2.push_back(processState1_p.get());
        refProcesses2.push_back(processState2_p.get());

        sourceCheckpoint_process1 =
            std::make_unique<ifappl::CheckpointObserver>("Source", kSourceCheckpoint, processState1_p.get());
        targetCheckpoint_process1 =
            std::make_unique<ifappl::CheckpointObserver>("Target", kTargetCheckpoint, processState1_p.get());
        targetCheckpoint_process2 =
            std::make_unique<ifappl::CheckpointObserver>("Target", kTargetCheckpoint, processState2_p.get());
        unknownCheckpoint1_process1 =
            std::make_unique<ifappl::CheckpointObserver>("Source", kUnknownCheckpoint1, processState1_p.get());
        unknownCheckpoint2_process1 =
            std::make_unique<ifappl::CheckpointObserver>("Target", kUnknownCheckpoint2, processState1_p.get());

        supervision::DeadlineSupervisionCfg cfgCommon(*sourceCheckpoint_process1, *targetCheckpoint_process1,
                                                      singleFuncGrpStateSupervisionCfg, refProcesses1);
        cfgCommon.cfgName_p = "CfgCommon";
        cfgCommon.checkpointBufferSize = 20;
        cfgCommon.maxDeadline = 10 * 1000U * 1000U;  // 10 ms
        cfgCommon.minDeadline = 4 * 1000U * 1000U;   //  4 ms
        cfgCommon.isMinCheckDisabled = false;
        cfgCommon.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgCommon, cfgCommon});

        supervision::DeadlineSupervisionCfg cfgDisabledMinDeadline(
            *sourceCheckpoint_process1, *targetCheckpoint_process1, multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgDisabledMinDeadline.cfgName_p = "CfgDisabledMinDeadline";
        cfgDisabledMinDeadline.checkpointBufferSize = 20;
        cfgDisabledMinDeadline.maxDeadline = 12 * 1000U * 1000U;  // 12 ms
        cfgDisabledMinDeadline.minDeadline = 0;                   //  0 ns
        cfgDisabledMinDeadline.isMinCheckDisabled = true;
        cfgDisabledMinDeadline.isMaxCheckDisabled = false;

        deadlineConfigs.insert({kCfgDisabledMinDeadline, cfgDisabledMinDeadline});

        supervision::DeadlineSupervisionCfg cfgDisabledMaxDeadline(
            *sourceCheckpoint_process1, *targetCheckpoint_process1, multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgDisabledMaxDeadline.cfgName_p = "CfgDisabledMaxDeadline";
        cfgDisabledMaxDeadline.checkpointBufferSize = 20;
        cfgDisabledMaxDeadline.maxDeadline = UINT64_MAX;
        cfgDisabledMaxDeadline.minDeadline = 4 * 1000U * 1000U;  //  4 ms
        cfgDisabledMaxDeadline.isMinCheckDisabled = false;
        cfgDisabledMaxDeadline.isMaxCheckDisabled = true;
        deadlineConfigs.insert({kCfgDisabledMaxDeadline, cfgDisabledMaxDeadline});

        supervision::DeadlineSupervisionCfg cfgTwoProcesses(*sourceCheckpoint_process1, *targetCheckpoint_process2,
                                                            multipleFuncGrpStatesSupervisionCfg, refProcesses2);
        cfgTwoProcesses.cfgName_p = "CfgTwoProcesses";
        cfgTwoProcesses.checkpointBufferSize = 20;
        cfgTwoProcesses.maxDeadline = 10 * 1000U * 1000U;  // 10 ms
        cfgTwoProcesses.minDeadline = 4 * 1000U * 1000U;   //  4 ms
        cfgTwoProcesses.isMinCheckDisabled = false;
        cfgTwoProcesses.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgTwoProcesses, cfgTwoProcesses});

        supervision::DeadlineSupervisionCfg cfgLowerBoundaryBufferSize(
            *sourceCheckpoint_process1, *targetCheckpoint_process1, multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgLowerBoundaryBufferSize.cfgName_p = "CfgLowerBoundaryBufferSize";
        cfgLowerBoundaryBufferSize.checkpointBufferSize = 0;
        cfgLowerBoundaryBufferSize.maxDeadline = 10 * 1000U * 1000U;  // 10 ms
        cfgLowerBoundaryBufferSize.minDeadline = 4 * 1000U * 1000U;   //  4 ms
        cfgLowerBoundaryBufferSize.isMinCheckDisabled = false;
        cfgLowerBoundaryBufferSize.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgLowerBoundaryBufferSize, cfgLowerBoundaryBufferSize});

        supervision::DeadlineSupervisionCfg cfgUpperBoundaryBufferSize(
            *sourceCheckpoint_process1, *targetCheckpoint_process1, multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgUpperBoundaryBufferSize.cfgName_p = "CfgUpperBoundaryBufferSize";
        cfgUpperBoundaryBufferSize.checkpointBufferSize = std::numeric_limits<std::uint16_t>::max();
        cfgUpperBoundaryBufferSize.maxDeadline = 10 * 1000U * 1000U;  // 10 ms
        cfgUpperBoundaryBufferSize.minDeadline = 4 * 1000U * 1000U;   //  4 ms
        cfgUpperBoundaryBufferSize.isMinCheckDisabled = false;
        cfgUpperBoundaryBufferSize.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgUpperBoundaryBufferSize, cfgUpperBoundaryBufferSize});

        supervision::DeadlineSupervisionCfg cfgLowerBoundaryMinDeadline(
            *sourceCheckpoint_process1, *targetCheckpoint_process1, multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgLowerBoundaryMinDeadline.cfgName_p = "CfgLowerBoundaryMinDeadline";
        cfgLowerBoundaryMinDeadline.checkpointBufferSize = 20;
        cfgLowerBoundaryMinDeadline.maxDeadline = 10 * 1000U * 1000U;  // 10 ms
        cfgLowerBoundaryMinDeadline.minDeadline = 1;                   //  1 ns
        cfgLowerBoundaryMinDeadline.isMinCheckDisabled = false;
        cfgLowerBoundaryMinDeadline.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgLowerBoundaryMinDeadline, cfgLowerBoundaryMinDeadline});

        supervision::DeadlineSupervisionCfg cfgUpperBoundaryMinDeadline(
            *sourceCheckpoint_process1, *targetCheckpoint_process1, multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgUpperBoundaryMinDeadline.cfgName_p = "CfgUpperBoundaryMinDeadline";
        cfgUpperBoundaryMinDeadline.checkpointBufferSize = 20;
        cfgUpperBoundaryMinDeadline.maxDeadline = kMaxDeadline;
        cfgUpperBoundaryMinDeadline.minDeadline = kMaxDeadline - 1U;
        cfgUpperBoundaryMinDeadline.isMinCheckDisabled = false;
        cfgUpperBoundaryMinDeadline.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgUpperBoundaryMinMaxDeadline, cfgUpperBoundaryMinDeadline});

        supervision::DeadlineSupervisionCfg cfgLowerBoundaryMaxDeadline(
            *sourceCheckpoint_process1, *targetCheckpoint_process1, multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgLowerBoundaryMaxDeadline.cfgName_p = "CfgLowerBoundaryMaxDeadline";
        cfgLowerBoundaryMaxDeadline.checkpointBufferSize = 20;
        cfgLowerBoundaryMaxDeadline.maxDeadline = 2;
        cfgLowerBoundaryMaxDeadline.minDeadline = 1;
        cfgLowerBoundaryMaxDeadline.isMinCheckDisabled = false;
        cfgLowerBoundaryMaxDeadline.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgLowerBoundaryMaxDeadline, cfgLowerBoundaryMaxDeadline});

        supervision::DeadlineSupervisionCfg cfgEmptyName(*sourceCheckpoint_process1, *targetCheckpoint_process1,
                                                         multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgEmptyName.cfgName_p = "";
        cfgEmptyName.checkpointBufferSize = 20;
        cfgEmptyName.maxDeadline = 2;
        cfgEmptyName.minDeadline = 1;
        cfgEmptyName.isMinCheckDisabled = false;
        cfgEmptyName.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgEmptyName, cfgEmptyName});

        supervision::DeadlineSupervisionCfg cfgMaxDistanceMinMaxDeadline(
            *sourceCheckpoint_process1, *targetCheckpoint_process1, multipleFuncGrpStatesSupervisionCfg, refProcesses1);
        cfgMaxDistanceMinMaxDeadline.cfgName_p = "CfgMaxDistanceMinMaxDeadline";
        cfgMaxDistanceMinMaxDeadline.checkpointBufferSize = 20;
        cfgMaxDistanceMinMaxDeadline.maxDeadline = kMaxDeadline;
        cfgMaxDistanceMinMaxDeadline.minDeadline = 1;
        cfgMaxDistanceMinMaxDeadline.isMinCheckDisabled = false;
        cfgMaxDistanceMinMaxDeadline.isMaxCheckDisabled = false;
        deadlineConfigs.insert({kCfgMaxDistanceMinMaxDeadline, cfgMaxDistanceMinMaxDeadline});

        currentFgState = fgStateMid1;
    }
    void SetUp() override
    {
        // Do nothing
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLocal_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockProcessStateTracker_p));
    }
    ~Deadline_UT()
    {
        // Do nothing
    }

    struct Comparator
    {
        bool operator()(
            const std::pair<timers::NanoSecondType, supervision::ProcessStateTracker::EProcessChangeType> event1,
            const std::pair<timers::NanoSecondType, supervision::ProcessStateTracker::EProcessChangeType> event2)
        {
            return event1.first < event2.first;
        }
    };

    enum class EData
    {
        data_loss,
        no_data_loss
    };

    enum class EProcess
    {
        not_ignored,
        ignored
    };

    struct LocalNotification
    {
        supervision::Deadline::EStatus status;
        timers::NanoSecondType timestamp;
    };

    void expectLocalNotification(ara::core::Vector<LocalNotification> expectation)
    {
        ::testing::Sequence s;
        for (const auto& localNotification : expectation)
        {
            EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_))
                .InSequence(s)
                .WillOnce(::testing::Invoke([=](const supervision::ICheckpointSupervision& deadline) {
                    EXPECT_THAT(deadline.getStatus(), Eq(localNotification.status));
                    EXPECT_THAT(deadline.getTimestamp(), Eq(localNotification.timestamp));
                }));
        }
    }

    void expectProcessActivation(
        supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec, ifexm::ProcessState& f_process,
        ifexm::ProcessState::EProcState f_reportedState = ifexm::ProcessState::EProcState::init)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kActivation});
        expectProcessChange(f_deadline_r, f_reportedState, currentFgState, f_timestampNanoSec, f_process);
    }

    void expectProcessActivation(
        supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec,
        ifexm::ProcessState::EProcState f_reportedState = ifexm::ProcessState::EProcState::init)
    {
        expectProcessActivation(f_deadline_r, f_timestampNanoSec, *processState1_p, f_reportedState);
    }

    void expectProcessDeactivation(supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec,
                                   ifexm::ProcessState& f_process)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kDeactivation});
        expectProcessChange(f_deadline_r, ifexm::ProcessState::EProcState::sigterm, currentFgState, f_timestampNanoSec,
                            f_process);
    }

    void expectProcessDeactivation(supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kDeactivation});
        expectProcessChange(f_deadline_r, ifexm::ProcessState::EProcState::sigterm, currentFgState, f_timestampNanoSec,
                            *processState1_p);
    }

    void expectProcessNoChange(supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec,
                               ifexm::ProcessState& f_process,
                               ifexm::ProcessState::EProcState f_reportedState = ifexm::ProcessState::EProcState::idle)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kNoChange});
        expectProcessChange(f_deadline_r, f_reportedState, currentFgState, f_timestampNanoSec, f_process);
    }

    void expectProcessNoChange(supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec,
                               ifexm::ProcessState::EProcState f_reportedState = ifexm::ProcessState::EProcState::idle)
    {
        expectProcessNoChange(f_deadline_r, f_timestampNanoSec, *processState1_p, f_reportedState);
    }

    void expectIgnoredProcessChange(supervision::Deadline& f_deadline_r)
    {
        expectProcessChange(f_deadline_r, ifexm::ProcessState::EProcState::idle, 0, 0U, *processState1_p);
    }

    void expectProcessCrashAndRestart(supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kNoChange});
        expectProcessChange(f_deadline_r, ifexm::ProcessState::EProcState::off, currentFgState, f_timestampNanoSec,
                            *processState1_p);
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kRecoveredFromCrash});
        expectProcessChange(f_deadline_r, ifexm::ProcessState::EProcState::init, currentFgState, f_timestampNanoSec,
                            *processState1_p);
    }

    void expectProcessChange(supervision::Deadline& f_deadline_r, ifexm::ProcessState::EProcState f_state,
                             int16_t f_funGrpId, timers::NanoSecondType f_timestampNanoSec,
                             ifexm::ProcessState& f_process)
    {
        const auto isRelevant = (f_state == ifexm::ProcessState::EProcState::init) ||
                                (f_state == ifexm::ProcessState::EProcState::running) ||
                                (f_state == ifexm::ProcessState::EProcState::sigterm) ||
                                (f_state == ifexm::ProcessState::EProcState::off);
        EXPECT_CALL(*supervision::s_mockProcessStateTracker_p, isProcessStateRelevant(_)).WillOnce(Return(isRelevant));

        f_process.setState(ifexm::ProcessState::EProcState::init);
        f_process.setFunctionGroupState(f_funGrpId);
        f_process.setTimestamp(f_timestampNanoSec);
        f_deadline_r.updateData(f_process);
    }

    void expectReportCheckpoint(timers::NanoSecondType f_timestampNanoSec, ifappl::CheckpointObserver& f_checkpoint,
                                EData f_data = EData::no_data_loss)
    {
        f_checkpoint.setDataLossEvent(f_data == EData::data_loss);
        f_checkpoint.pushData(f_timestampNanoSec);
    }

    void expectUnknownReportCheckpoint(supervision::Deadline& f_deadline_r, timers::NanoSecondType f_timestampNanoSec,
                                       ifappl::CheckpointObserver& f_checkpoint)
    {
        // PushData is used to update the timestamp, no data is pushed since unknown checkpoint has no observers
        unknownCheckpoint1_process1->pushData(f_timestampNanoSec);
        f_deadline_r.updateData(f_checkpoint);
    }

    void expectEvaluation(EData f_data = EData::no_data_loss)
    {
        if (f_data == EData::data_loss)
        {
            EXPECT_CALL(*supervision::s_mockProcessStateTracker_p, setAllProcessesActive()).Times(1);
        }
        else
        {
            // simulate timesorting buffer
            std::stable_sort(sortedProcessEvents.begin(), sortedProcessEvents.end(), Comparator{});

            Sequence seq;
            for (auto& sortedProcessEvent : sortedProcessEvents)
            {
                EXPECT_CALL(*supervision::s_mockProcessStateTracker_p, generateProcessChangeEvent(_))
                    .Times(1)
                    .InSequence(seq)
                    .WillOnce(Return(supervision::ProcessStateTracker::ProcessChangeEvent{sortedProcessEvent.first,
                                                                                          sortedProcessEvent.second}));
            }
        }
        sortedProcessEvents.clear();
    }

    int16_t currentFgState{fgStateMid1};

    // Note: Configured function groups can be different in process-startup-config and supervision-mode. To handle this
    // point, function group configurations are separated.

    // process configuration
    ara::core::Vector<int16_t> multipleFuncGrpStatesProcessCfg{fgStateMin, fgStateMid1, fgStateMid2, fgStateMax};
    ara::core::Vector<ifexm::ProcessCfg::ProcessExecutionError> execErrorsMultipleFGstatesProcessCfg{
        execErrorMin, execErrorMid1, execErrorMid2, execErrorMax};

    // supervision configuration
    ara::core::Vector<int16_t> singleFuncGrpStateSupervisionCfg{fgStateMid1};
    ara::core::Vector<int16_t> multipleFuncGrpStatesSupervisionCfg{multipleFuncGrpStatesProcessCfg};

    std::unique_ptr<ifexm::ProcessState> processState1_p, processState2_p;
    ara::core::Vector<ifexm::ProcessState*> refProcesses1, refProcesses2;
    std::unique_ptr<ifappl::CheckpointObserver> sourceCheckpoint_process1, targetCheckpoint_process1,
        targetCheckpoint_process2, unknownCheckpoint1_process1, unknownCheckpoint2_process1;

    ara::core::Map<ara::core::String, supervision::DeadlineSupervisionCfg> deadlineConfigs;
    const uint16_t kSourceCheckpoint{0U}, kTargetCheckpoint{1U}, kUnknownCheckpoint1{2U}, kUnknownCheckpoint2{3U};

    // Process event vector contains pairs of <timestamp, process_change_type>
    ara::core::Vector<std::pair<timers::NanoSecondType, supervision::ProcessStateTracker::EProcessChangeType>>
        sortedProcessEvents;

    test::LogCheck logCheck;
};

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the config name is correctly copied**
///
/// _`ConfigNameIsCorrectlyCopied`
///
/// ========= ================================================================= ===================
/// Test Step         Description                                               Expected value
///                                                                             of getConfigName()
/// ========= ================================================================= ===================
///     1      Deadline supervision created with config `CfgCommon`_            "CfgCommon"
///     2      Deadline supervision created with config `CfgEmptyName`_         ""
/// ========= ================================================================= ===================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ConfigNameIsCorrectlyCopied)
{
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    ASSERT_THAT(deadlineSupervision0.getConfigName(), ::testing::StrEq("CfgCommon"));

    supervision::Deadline deadlineSupervision1(deadlineConfigs.at(kCfgEmptyName));
    ASSERT_THAT(deadlineSupervision1.getConfigName(), ::testing::StrEq(""));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Construction of Deadline via defaulted move constructor**
///
/// _`VerifyDeadlineDefaultMoveConstructor`
///
/// ========= ===================================================================== ==============================
/// Test Step         Description                                                   Expectation
/// ========= ===================================================================== ==============================
///  Setup    Use configuration `CfgCommon`_
///     1     Construct a deadline supervision deadline1
///     2     Move deadline supervision deadline1 to status kOK
///     3     Construct another deadline supervision object deadline2 using the
///           move constructor with deadline1
///     4     Verify deadline2 has the same state as deadline1 did at the time of   | Successful equality check of
///           the move construction                                                 | - getConfigName()
///                                                                                 | - getTimestamp()
///                                                                                 | - getStatus()
///                                                                                 | for deadline2 and deadline1
/// ========= ===================================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyDeadlineDefaultMoveConstructor)
{
    // #1
    supervision::Deadline deadline1(deadlineConfigs.at(kCfgCommon));

    // #2
    expectProcessActivation(deadline1, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectEvaluation();
    deadline1.evaluate(11 * 1000 * 1000);

    // #3
    ASSERT_THAT(deadline1.getConfigName(), ::testing::StrEq(kCfgCommon.c_str()));
    ASSERT_THAT(deadline1.getTimestamp(), Eq(1 * 1000 * 1000));
    ASSERT_THAT(deadline1.getStatus(), Eq(supervision::Deadline::EStatus::ok));
    supervision::Deadline deadline2(std::move(deadline1));

    // #4
    ASSERT_THAT(deadline2.getConfigName(), ::testing::StrEq(kCfgCommon.c_str()));
    ASSERT_THAT(deadline2.getTimestamp(), Eq(1 * 1000 * 1000));
    ASSERT_THAT(deadline2.getStatus(), Eq(supervision::Deadline::EStatus::ok));
}

class DeadlineEvaluationWithMinAndMaxTimestamp : public Deadline_UT,
                                                 public ::testing::WithParamInterface<timers::NanoSecondType>
{
};

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify evaluate(timestamp) with different timestamp values**
///
/// _`VerifyDeadlineEvaluation_WithDifferentTimestamps`
///
/// ========= ================================================================== ==================================
/// Test Step Description                                                        Expectation
/// ========= ================================================================== ==================================
///  Setup    Use configuration `CfgCommon`_
///     1     Process is activated with parameterized timestamp value
///     2     Evaluate deadline supervision using parameterized timestamp value  Notification to Local supervision
///           as syncTimestamp                                                   with parameterized timestamp,
///                                                                              deadline supervision status
///                                                                              changes to Ok
///            | Run 1: timestamp=0
///            | Run 2: timestamp=1
///            | Run 3: timestamp=UINT64_MAX
/// ========= ================================================================== ==================================
///
/// @endverbatim
/// @}
TEST_P(DeadlineEvaluationWithMinAndMaxTimestamp, VerifyDeadlineEvaluation_WithDifferentTimestamps)
{
    // #1
    const timers::NanoSecondType timestamp = GetParam();
    supervision::Deadline deadline(deadlineConfigs.at(kCfgCommon));
    deadline.attachObserver(*supervision::s_mockLocal_p);
    expectProcessActivation(deadline, timestamp);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, timestamp}});
    expectEvaluation();
    deadline.evaluate(timestamp);

    // #2
    ASSERT_THAT(deadline.getStatus(), Eq(supervision::Deadline::EStatus::ok));
    ASSERT_THAT(deadline.getTimestamp(), Eq(timestamp));
}

INSTANTIATE_TEST_CASE_P(EvaluateWithMinAndMaxTimestamp, DeadlineEvaluationWithMinAndMaxTimestamp,
                        ::testing::Values(0, 1, std::numeric_limits<timers::NanoSecondType>::max()),
                        [](const ::testing::TestParamInfo<DeadlineEvaluationWithMinAndMaxTimestamp::ParamType>& info) {
                            const std::string name =
                                "EvaluateTimestamp_" + std::to_string(static_cast<timers::NanoSecondType>(info.param));
                            return name;
                        });

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Target checkpoint exceeds time limits**
///
/// | _`ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits`
/// | :need:`ASWS_HM_00294`
/// | :need:`TPS_MANI_03509`
/// | :need:`TPS_MANI_03511`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028`
///
/// ========= ============================================================ ======================= =================
/// Test Step         Description                                          Expected value          Expected value
///                                                                        of getStatus()          of getTimestamp()
/// ========= ============================================================ ======================= =================
///   Setup   Deadline(0,1,2,3,4,5) used config `CfgCommon`_
///     1     Deadline0: Report target 1 ns too early                      Expired,                target:14ms-1ns
///                                                                        execError:execErrorMid1
///     2     Deadline1: Report target 2 ms too early                      Expired,                target:12ms
///                                                                        execError:execErrorMid1
///     3     Deadline2: Report target at minDeadline                      Ok                      target:14ms
///     4     Deadline2: Report target at minDeadline+1                    Ok                      target:19ms+1ns
///     5     Deadline3: Report target 1 ns too late                       Expired,                target:20ms+1ns
///                                                                        execError:execErrorMid1
///     6     Deadline4: Report target 2 ms too late                       Expired,                target:20ms+1ns
///                                                                        execError:execErrorMid1
///     7     Deadline5: Report target at maxDeadline                      Ok                      target:20ms
///     8     Deadline5: Report target at maxDeadline-1                    Ok                      target:20ms
/// ========= ============================================================ ======================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00294_TPS_MANI_03509_03511_ExceedLimits)
{
    // 1. Report target 1 ns too early
    {
        auto cfg = deadlineConfigs.at(kCfgCommon);
        cfg.cfgName_p = "deadline0";
        supervision::Deadline deadlineSupervision0(cfg);
        deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);
        expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
        expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint(((14 * 1000 * 1000) - 1),
                               *targetCheckpoint_process1);  //+(4 ms - 1 ns)
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                                 {supervision::Deadline::EStatus::expired, (14 * 1000 * 1000) - 1}});
        expectEvaluation();
        logCheck.capture();
        deadlineSupervision0.evaluate(15 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

        ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_TRUE(deadlineSupervision0.getProcessExecutionError() == execErrorMid1);
    }

    // 2. Report target 2 ms too early
    {
        auto cfg = deadlineConfigs.at(kCfgCommon);
        cfg.cfgName_p = "deadline1";
        supervision::Deadline deadlineSupervision1(cfg);
        deadlineSupervision1.attachObserver(*supervision::s_mockLocal_p);
        expectProcessActivation(deadlineSupervision1, 1 * 1000 * 1000);
        expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((12 * 1000 * 1000), *targetCheckpoint_process1);  //+(4 ms - 2 ms)
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                                 {supervision::Deadline::EStatus::expired, 12 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision1.evaluate(13 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

        ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_TRUE(deadlineSupervision1.getProcessExecutionError() == execErrorMid1);
    }

    // 3. Report target at minDeadline
    {
        supervision::Deadline deadlineSupervision2(deadlineConfigs.at(kCfgCommon));
        deadlineSupervision2.attachObserver(*supervision::s_mockLocal_p);

        expectProcessActivation(deadlineSupervision2, 1 * 1000 * 1000);
        expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((14 * 1000 * 1000), *targetCheckpoint_process1);  //+4 ms
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(15 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);

        // 4. Report target at minDeadline+1
        expectReportCheckpoint((15 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint(((19 * 1000 * 1000) + 1),
                               *targetCheckpoint_process1);  //+4 ms + 1ns
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(20 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);
    }

    // 5. Report target 1 ns too late
    {
        supervision::Deadline deadlineSupervision3(deadlineConfigs.at(kCfgCommon));
        deadlineSupervision3.attachObserver(*supervision::s_mockLocal_p);

        expectProcessActivation(deadlineSupervision3, 1 * 1000 * 1000);
        expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint(((20 * 1000 * 1000) + 1),
                               *targetCheckpoint_process1);  //+(10 ms + 1 ns)
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                                 {supervision::Deadline::EStatus::expired, (20 * 1000 * 1000) + 1}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision3.evaluate(21 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

        ASSERT_EQ(deadlineSupervision3.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_TRUE(deadlineSupervision3.getProcessExecutionError() == execErrorMid1);
    }

    // 6. Report target 2 ms too late
    {
        supervision::Deadline deadlineSupervision4(deadlineConfigs.at(kCfgCommon));
        deadlineSupervision4.attachObserver(*supervision::s_mockLocal_p);

        expectProcessActivation(deadlineSupervision4, 1 * 1000 * 1000);
        expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((22 * 1000 * 1000), *targetCheckpoint_process1);  //+(10 ms + 2ms)
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                                 {supervision::Deadline::EStatus::expired, (20 * 1000 * 1000) + 1}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision4.evaluate(23 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

        ASSERT_EQ(deadlineSupervision4.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_TRUE(deadlineSupervision4.getProcessExecutionError() == execErrorMid1);
    }
    // 7. Report target at maxDeadline
    {
        supervision::Deadline deadlineSupervision5(deadlineConfigs.at(kCfgCommon));
        deadlineSupervision5.attachObserver(*supervision::s_mockLocal_p);

        expectProcessActivation(deadlineSupervision5, 1 * 1000 * 1000);
        expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((20 * 1000 * 1000), *targetCheckpoint_process1);  //+10 ms
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision5.evaluate(21 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

        ASSERT_EQ(deadlineSupervision5.getStatus(), supervision::Deadline::EStatus::ok);

        // 8. Report target at maxDeadline-1
        expectReportCheckpoint((22 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((32 * 1000 * 1000) - 1, *targetCheckpoint_process1);  //+10 ms-1ns
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision5.evaluate(32 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {});

        ASSERT_EQ(deadlineSupervision5.getStatus(), supervision::Deadline::EStatus::ok);
    }
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify De-/Activation based on Process start / termination**
///
/// | _`ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243`
/// | :need:`SWS_PHM_00241`
/// | :need:`SWS_PHM_00242`
/// | :need:`SWS_PHM_00243`
///
/// ========= ============================================== ============== =================
/// Test Step         Description                            Expected value Expected value
///                                                          of getStatus() of getTimestamp()
/// ========= ============================================== ============== =================
///   Setup   Used configuration `CfgCommon`_
///     1     Construct Deadline supervision class           Deactivated
///     2     Supervised Process activeFG[0] init            Ok             activation:1ms
///     3     Supervised Process activeFG[0] running         Ok             1ms
///     4     Supervised Process activeFG[1] running         Ok             1ms
///     5     Supervised Process activeFG[0] sigterm         Deactivated    deactivation:7ms
///     6     Supervised Process activeFG[1] sigterm,
///           Source and target checkpoints are ignored.     Deactivated    7ms
///     7     Supervised Process activeFG[1] init            Ok             activation:16ms
/// ========= ============================================== ============== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243)
{
    // Step 1: Construct
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);

    // Step 2: Supervised Process activeFG[0] init
    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000, ifexm::ProcessState::EProcState::init);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);

    // Step 3: Supervised Process activeFG[0] running
    expectProcessNoChange(deadlineSupervision0, 3 * 1000 * 1000, ifexm::ProcessState::EProcState::running);
    expectEvaluation();

    deadlineSupervision0.evaluate(4 * 1000 * 1000);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (1 * 1000 * 1000));

    // Step 4: Supervised Process activeFG[1] running
    expectProcessNoChange(deadlineSupervision0, 5 * 1000 * 1000, ifexm::ProcessState::EProcState::running);
    expectEvaluation();

    deadlineSupervision0.evaluate(6 * 1000 * 1000);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (1 * 1000 * 1000));

    // Step 5: Supervised Process activeFG[0] sigterm
    expectProcessDeactivation(deadlineSupervision0, 7 * 1000 * 1000);
    expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 7 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(8 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);

    // Step 6: Supervised Process activeFG[1] sigterm
    expectProcessNoChange(deadlineSupervision0, 9 * 1000 * 1000, ifexm::ProcessState::EProcState::sigterm);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1, EData::no_data_loss);
    expectReportCheckpoint((12 * 1000 * 1000), *targetCheckpoint_process1, EData::no_data_loss);
    expectEvaluation();

    deadlineSupervision0.evaluate(14 * 1000 * 1000);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (7 * 1000 * 1000));

    // Step 7: Supervised Process activeFG[1] init
    expectProcessActivation(deadlineSupervision0, 16 * 1000 * 1000, ifexm::ProcessState::EProcState::init);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 16 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(18 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Ignores uninteresting process event in EXPIRED state**
///
/// _`ExpiredState_IgnoresUninterestingProcessEvent`
///
/// ========= ================================================= =====================
/// Test Step         Description                               Expectation
/// ========= ================================================= =====================
///   Setup   Used configuration `CfgCommon`_
///     1     Construct Deadline supervision class
///     2     Move supervision to expired state                 Expired, notify Local
///                                                             supervision
///     3     Report uninteresting process event                Still expired, no
///           (process state: idle)                             notification to Local
/// ========= ================================================= =====================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ExpiredState_IgnoresUninterestingProcessEvent)
{
    // Step 1: Construct
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // Step 2: Move supervision to expired
    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
    expectReportCheckpoint(2 * 1000 * 1000, *sourceCheckpoint_process1);
    expectReportCheckpoint(2 * 1000 * 1000, *sourceCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, 2 * 1000 * 1000}});
    expectEvaluation();
    logCheck.capture();
    deadlineSupervision0.evaluate(5 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARN", "EXPIRED"}});

    // Step 3: Report uninteresting process event
    expectIgnoredProcessChange(deadlineSupervision0);
    expectEvaluation();
    logCheck.capture();
    deadlineSupervision0.evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify crash recovering out of expired state**
///
/// _`Deadline_Process_restart_after_crash_leads_from_expired_to_ok_status`
///
/// ========= ================================================= =====================
/// Test Step         Description                               Expectation
/// ========= ================================================= =====================
///   Setup   Used configuration `CfgCommon`_
///     1     Construct Deadline supervision class
///     2     Move supervision to expired state                 Expired, notify Local
///                                                             supervision
///     3     Crash and restart process                         Deactivated -> OK,
///                                                             notification to Local
/// ========= ================================================= =====================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, Deadline_Process_restart_after_crash_leads_from_expired_to_ok_status)
{
    // Step 1: Construct
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // Step 2: Move supervision to expired
    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
    expectReportCheckpoint(2 * 1000 * 1000, *sourceCheckpoint_process1);
    expectReportCheckpoint(2 * 1000 * 1000, *sourceCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, 2 * 1000 * 1000}});
    expectEvaluation();
    logCheck.capture();
    deadlineSupervision0.evaluate(5 * 1000 * 1000);
    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARN", "EXPIRED"}}, true);

    // Step 3: Let process crash
    expectProcessCrashAndRestart(deadlineSupervision0, 7 * 1000 * 1000);
    expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 2 * 1000 * 1000},
                             {supervision::Deadline::EStatus::ok, 7 * 1000 * 1000}});
    expectEvaluation();
    logCheck.capture();
    deadlineSupervision0.evaluate(8 * 1000 * 1000);
    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}}, true);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify crash recovering out of ok state**
///
/// _`Deadline_Process_restart_after_crash_leads_from_ok_to_ok_status`
///
/// ========= ================================================= =====================
/// Test Step         Description                               Expectation
/// ========= ================================================= =====================
///   Setup   Used configuration `CfgCommon`_
///     1     Construct Deadline supervision class
///     2     Correctly trigger deadline supervision            Stays in Ok
///                                                             notification to Local
///     3     Crash and restart process                         Deactivated -> OK,
///                                                             notification to Local
/// ========= ================================================= =====================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, Deadline_Process_restart_after_crash_leads_from_ok_to_ok_status)
{
    // Step 1: Construct
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // Step 2: Correctly trigger deadline supervision
    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
    expectReportCheckpoint(5 * 1000 * 1000, *sourceCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();
    logCheck.capture();
    deadlineSupervision0.evaluate(5 * 1000 * 1000);
    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    // Step 3: Let process crash
    expectProcessCrashAndRestart(deadlineSupervision0, 7 * 1000 * 1000);
    expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 1 * 1000 * 1000},
                             {supervision::Deadline::EStatus::ok, 7 * 1000 * 1000}});
    expectEvaluation();
    logCheck.capture();
    deadlineSupervision0.evaluate(8 * 1000 * 1000);
    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}}, true);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify activation and deactivation in same cycle and adjacent cycle**
///
/// | _`ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243_Extended`
/// | :need:`SWS_PHM_00241`
/// | :need:`SWS_PHM_00242`
/// | :need:`SWS_PHM_00243`
///
/// ========= ================================================================== ===========================
/// Test Step         Description                                                Expected value of
///                                                                              getStatus(), getTimestamp()
/// ========= ================================================================== ===========================
///   Setup   Used configuration `CfgCommon`_
///     1     Report min error: Activation and deactivation in same cycle        OK, Expired, Deactivated,
///                                                                              deactivation:16ms
///     2     Report max error: Activation and deactivation in same cycle        OK, Expired, Deactivated,
///                                                                              deactivation:56ms
///     3     Report max error: Activation in last cycle and deactivation        OK, Expired, Deactivated,
///           current cycle                                                      deactivation:96ms
///     4     Report max error: Multiple activation and deactivation in same     OK, Expired, Deactivated,
///           cycle                                                              OK, Expired, Deactivated,
///                                                                              deactivation:140ms
/// ========= ================================================================== ===========================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_SWS_PHM_00241_SWS_PHM_00242_SWS_PHM_00243_Extended)
{
    // Construct
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);

    // Step 1: Report min error: Activation and deactivation in same cycle
    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((12 * 1000 * 1000), *targetCheckpoint_process1);
    expectProcessDeactivation(deadlineSupervision0, 16 * 1000 * 1000);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, 12 * 1000 * 1000},
                             {supervision::Deadline::EStatus::deactivated, 16 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(20 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);

    // Step 2: Report max error: Activation and deactivation in same cycle
    // Consider checkpoints after deactivation event.
    expectProcessActivation(deadlineSupervision0, 30 * 1000 * 1000);
    expectReportCheckpoint((40 * 1000 * 1000), *sourceCheckpoint_process1);
    expectProcessDeactivation(deadlineSupervision0, 56 * 1000 * 1000);
    expectReportCheckpoint((52 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 30 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, 50 * 1000 * 1000 + 1},
                             {supervision::Deadline::EStatus::deactivated, 56 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(60 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED", "2 ms after"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);

    // Step 3: Report max error: Activation in last cycle and deactivation in current cycle.
    // Consider checkpoints after deactivation event.
    expectProcessActivation(deadlineSupervision0, 70 * 1000 * 1000);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 70 * 1000 * 1000}});
    expectEvaluation();
    logCheck.capture();
    deadlineSupervision0.evaluate(71 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    expectReportCheckpoint((80 * 1000 * 1000), *sourceCheckpoint_process1);
    expectProcessDeactivation(deadlineSupervision0, 96 * 1000 * 1000);

    expectReportCheckpoint((92 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::expired, (90 * 1000 * 1000) + 1},
                             {supervision::Deadline::EStatus::deactivated, 96 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "2 ms after"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);

    expectProcessActivation(deadlineSupervision0, 101 * 1000 * 1000);
    expectReportCheckpoint((102 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((114 * 1000 * 1000), *targetCheckpoint_process1);
    expectProcessDeactivation(deadlineSupervision0, 116 * 1000 * 1000);

    expectProcessActivation(deadlineSupervision0, 120 * 1000 * 1000);
    expectReportCheckpoint((122 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((136 * 1000 * 1000), *targetCheckpoint_process1);
    expectProcessDeactivation(deadlineSupervision0, 140 * 1000 * 1000);

    expectLocalNotification({{supervision::Deadline::EStatus::ok, 101 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, (112 * 1000 * 1000) + 1},
                             {supervision::Deadline::EStatus::deactivated, 116 * 1000 * 1000},
                             {supervision::Deadline::EStatus::ok, 120 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, (132 * 1000 * 1000) + 1},
                             {supervision::Deadline::EStatus::deactivated, 140 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(145 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"},
                                   {"WARNING", "EXPIRED", "2 ms after"},
                                   {"DEBUG", "DEACTIVATED"},
                                   {"INFO", "OK"},
                                   {"WARNING", "EXPIRED", "4 ms after"},
                                   {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (140 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify configuration with maximum distance between minDeadline and maxDeadline**
///
/// _`VerifyMaxDistanceBetweenMinAndMaxDeadline`
///
/// ========= =================================================== ============== ====================
/// Test Step Description                                         Expected value Expected Local
///                                                               of getStatus() Notification
/// ========= =================================================== ============== ====================
///   Setup   Used configuration `CfgMaxDistanceMinMaxDeadline`_
///     1     Trigger Process Activation
///     2     Report source and target checkpoint directly        ok             notification with
///           on minDeadline (minimal difference btw.                            activation timestamp
///           source and target checkpoint timestamp)
///     3     Report source and target checkpoint directly
///           on maxDeadline (maximal difference btw.
///           source and target checkpoint timestamp)             ok             no
///                                                                              notification
/// ========= =================================================== ============== ====================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyMaxDistanceBetweenMinAndMaxDeadline)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgMaxDistanceMinMaxDeadline));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // #1
    expectProcessActivation(deadlineSupervision, 1);

    // #2
    expectReportCheckpoint((1), *sourceCheckpoint_process1);
    expectReportCheckpoint((2), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1}});
    expectEvaluation();
    deadlineSupervision.evaluate(2);

    EXPECT_THAT(deadlineSupervision.getStatus(), Eq(supervision::Deadline::EStatus::ok));

    // #3
    // Timestamp 0 cannot be used, as CheckpointObserver will set data loss flag
    expectReportCheckpoint((1), *sourceCheckpoint_process1);
    expectReportCheckpoint((kMaxDeadline), *targetCheckpoint_process1);
    expectEvaluation();
    deadlineSupervision.evaluate(kMaxDeadline);

    EXPECT_THAT(deadlineSupervision.getStatus(), Eq(supervision::Deadline::EStatus::ok));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify target checkpoint in next cycle**
///
/// | _`ReqBasedTest_ASWS_HM_00294_TargetInNextCycle`
/// | :need:`ASWS_HM_00294`
///
/// ========= ================================================ ============== =================
/// Test Step Description                                      Expected value Expected value
///                                                            of getStatus() of getTimestamp()
/// ========= ================================================ ============== =================
///   Setup   Used configuration `CfgCommon`_
///     1     Report source in cycle 1                          OK            activation:1ms
///     2     Report target within max deadline in cycle 2,
///           Report another source in cycle 2                  OK            target:20ms
///           (Evaluation exactly on max deadline)
///     3     Report target beyond max deadline in cycle 3      Expired       target:37ms
/// ========= ================================================ ============== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00294_TargetInNextCycle)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report source in cycle 1
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(15 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);

    // *** Step2: Report target and source in cycle 2
    expectReportCheckpoint((20 * 1000 * 1000), *targetCheckpoint_process1);
    expectReportCheckpoint((25 * 1000 * 1000), *sourceCheckpoint_process1);
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(35 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (20 * 1000 * 1000));

    // *** Step3: Report target in cycle 3
    expectReportCheckpoint((37 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::expired, (35 * 1000 * 1000) + 1}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(40 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Target checkpoint not reached**
///
/// | _`ReqBasedTest_ASWS_HM_00228_TargetNotReached_ProcessActivated`
/// | :need:`ASWS_HM_00228`
///
/// ========= ============================================== ======================= =================
/// Test Step Description                                    Expected value          Expected value
///                                                          of getStatus()          of getTimestamp()
/// ========= ============================================== ======================= =================
///   Setup   Used configuration `CfgCommon`_
///     1     Don't report target within maxDeadline         Expired,                target:20ms+1ns
///           Evaluation at maxDeadline+1ns                  execError:execErrorMid1
/// ========= ============================================== ======================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00228_TargetNotReached_ProcessActivated)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Don't report target in maxDeadline
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, (20 * 1000 * 1000) + 1}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate((20 * 1000 * 1000) + 1);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_TRUE(deadlineSupervision.getProcessExecutionError() == execErrorMid1);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if deadline supervision fails for missing target (process is deactivated in current daemon**
/// **cycle)**
///
/// | _`ReqBasedTest_ASWS_HM_00228_TargetNotReached_ProcessActivatedDeactivated`
/// | :need:`ASWS_HM_00228`
///
/// ========= ====================================================================== ============ ==================
/// Test Step Description                                                            Expected     Expected
///                                                                                  status       timestamp
/// ========= ====================================================================== ============ ==================
///   Setup   | Used configuration `CfgCommon`_
///           | Report below events to trigger maximum deadline error:
///           |  activation: 1ms
///           |  source: 10ms,                                                       Ok,Expired,
///           |  deactivation: 40ms                                                  Deactivated  deactivation:40ms
/// ========= ====================================================================== ============ ==================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00228_TargetNotReached_ProcessActivatedDeactivated)
{
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    expectProcessActivation(deadlineSupervision0, (1 * 1000 * 1000));
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectProcessDeactivation(deadlineSupervision0, (40 * 1000 * 1000));
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, (20 * 1000 * 1000) + 1},
                             {supervision::Deadline::EStatus::deactivated, 40 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(50 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Source reported two or more times**
///
/// | _`ReqBasedTest_ASWS_HM_00229_SourceTwoOrMoreTimes`
/// | :need:`ASWS_HM_00229`
///
/// ========= =============================================== ======================= =================
/// Test Step Description                                     Expected value          Expected value
///                                                           of getStatus()          of getTimestamp()
/// ========= =============================================== ======================= =================
///   Setup   Used configuration `CfgCommon`_
///     1     Report source twice before target               Expired,                source:11ms
///                                                           execError:execErrorMid1
///     2     Report source 4 times before target             Expired,                11ms
///                                                           execError:execErrorMid1
/// ========= =============================================== ======================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00229_SourceTwoOrMoreTimes)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report source twice before target
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((11 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((20 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, 11 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(21 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_TRUE(deadlineSupervision.getProcessExecutionError() == execErrorMid1);

    // *** Step2: Report source 4 times before target
    expectReportCheckpoint((31 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((32 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((33 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((34 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((43 * 1000 * 1000), *targetCheckpoint_process1);
    expectEvaluation();

    // Note: No warning is logged since the deadline supervision is still in EXPIRED state.
    logCheck.capture();
    deadlineSupervision.evaluate(44 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (11 * 1000 * 1000));
    ASSERT_TRUE(deadlineSupervision.getProcessExecutionError() == execErrorMid1);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report target before source**
///
/// | _`ReqBasedTest_ASWS_HM_00354_TargetbeforeSource`
/// | :need:`ASWS_HM_00354`
///
/// ========= =============================================== ============== =================
/// Test Step Description                                     Expected value Expected value
///                                                           of getStatus() of getTimestamp()
/// ========= =============================================== ============== =================
///   Setup   Used configuration `CfgCommon`_
///     1     Report target twice before source               Ok             target:11ms,24ms
/// ========= =============================================== ============== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00354_TargetbeforeSource)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report target twice before source
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *targetCheckpoint_process1);
    expectReportCheckpoint((11 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);

    expectReportCheckpoint((17 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((24 * 1000 * 1000), *targetCheckpoint_process1);
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(25 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
    ASSERT_EQ(deadlineSupervision.getTimestamp(), (24 * 1000 * 1000));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report checkpoint which is neither target or source**
///
/// | _`ReqBasedTest_ASWS_HM_00299_NeitherTargetNorSource`
/// | :need:`ASWS_HM_00299`
///
/// ========= ======================================================= ================= =================
/// Test Step Description                                             Expected value    Expected value
///                                                                   of getStatus()    of getTimestamp()
/// ========= ======================================================= ================= =================
///   Setup   Used configuration `CfgCommon`_
///     1     Report 2 checkpoints that are neither target nor source  Ok               activation:1ms
/// ========= ======================================================= ================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_ASWS_HM_00299_NeitherTargetNorSource)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report 2 checkpoints that are neither target nor source
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000);
    expectUnknownReportCheckpoint(deadlineSupervision, (10 * 1000 * 1000), *unknownCheckpoint1_process1);
    expectUnknownReportCheckpoint(deadlineSupervision, (17 * 1000 * 1000), *unknownCheckpoint2_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(18 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Min Deadline disabled**
///
/// | _`ReqBasedTest_TPS_MANI_03573_MinDeadlineDisabled`
/// | :need:`TPS_MANI_03573`
///
/// ========= ================================================================================= =================
/// Test Step Description                                                                       Expected
///                                                                                             status,timestamp
/// ========= ================================================================================= =================
///   Setup   Used configuration `CfgCommon`_
///     1     MinDeadline Enabled: Report source and target within the same absolute timestamp   Expired,
///                                                                                              target:10ms
///   Setup   Used configuration `CfgDisabledMinDeadline`_
///     2     MinDeadline Disabled: Report source and target within the same absolute timestamp  Ok,
///                                                                                              target:10ms
/// ========= ================================================================================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_TPS_MANI_03573_MinDeadlineDisabled)
{
    // *** Step1: MinDeadline Enabled - Report source and target within the same absolute timestamp
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((10 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, 10 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);

    // *** Step2: MinDeadline Disabled - Report source and target within the same absolute timestamp
    supervision::Deadline deadlineSupervision1(deadlineConfigs.at(kCfgDisabledMinDeadline));
    deadlineSupervision1.attachObserver(*supervision::s_mockLocal_p);

    expectProcessActivation(deadlineSupervision1, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((10 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision1.evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::ok);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Max Deadline disabled**
///
/// | _`ReqBasedTest_TPS_MANI_03574_MaxDeadlineDisabled`
/// | :need:`TPS_MANI_03574`
///
/// ========= ================================================================== ===================
/// Test Step Description                                                        Expected
///                                                                              status, timestamp
/// ========= ================================================================== ===================
///   Setup   Used configuration `CfgDisabledMaxDeadline`_
///     1     Report source only and evaluate after maximum possible time value  Ok,
///                                                                              target:UINT64_MAX-1
/// ========= ================================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_TPS_MANI_03574_MaxDeadlineDisabled)
{
    // *** Step1: Report source only and evaluate after maximum possible time value
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgDisabledMaxDeadline));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((UINT64_MAX - 1), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(UINT64_MAX);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
}

class Deadline_UT_ParameterizedConfig : public Deadline_UT, public ::testing::WithParamInterface<ara::core::String>
{
};

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Checkpoint Report with configured minimal and maximal MinDeadline**
///
/// | _`ReqBasedTest_CheckpointReport_WithMinimalAndMaximalMinDeadline`
///
/// ========= ===================================================================== =========
/// Test Step Description                                                           Expected
///                                                                                 status
/// ========= ===================================================================== =========
///   Setup   Run 1. Used configuration `CfgLowerBoundaryMinDeadline`_
///           minDeadline = 1ns
///           Run 2. Used configuration `CfgUpperBoundaryMinMaxDeadline`_
///           minDeadline = UINT64_MAX-1
///     1     Report target checkpoint at minDeadline                               OK
///     2     Report target checkpoint at minDeadline-1                             EXPIRED
/// ========= ===================================================================== =========
///
/// @endverbatim
/// @}
TEST_P(Deadline_UT_ParameterizedConfig, ReqBasedTest_CheckpointReport_WithMinimalAndMaximalMinDeadline)
{
    const ara::core::String config = GetParam();

    const auto minDeadline = deadlineConfigs.at(config).minDeadline;
    supervision::Deadline deadline(deadlineConfigs.at(config));
    deadline.attachObserver(*supervision::s_mockLocal_p);
    expectProcessActivation(deadline, 1);
    expectReportCheckpoint(1, *sourceCheckpoint_process1);
    expectReportCheckpoint(1 + minDeadline, *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1}});
    expectEvaluation();

    logCheck.capture();
    deadline.evaluate(1 + minDeadline);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    expectReportCheckpoint(1, *sourceCheckpoint_process1);
    expectReportCheckpoint(1 + minDeadline - 1, *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::expired, minDeadline}});
    expectEvaluation();

    logCheck.capture();
    deadline.evaluate(1 + minDeadline);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});
}

INSTANTIATE_TEST_CASE_P(MinDeadlineBoundaryTests, Deadline_UT_ParameterizedConfig,
                        ::testing::Values(kCfgLowerBoundaryMinDeadline, kCfgUpperBoundaryMinMaxDeadline));

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Checkpoint Report with configured maximal MaxDeadline**
///
/// _`CheckpointReport_WithMaximalMaxDeadline`
///
/// ========= ================================================================== =========
/// Test Step Description                                                        Expected
///                                                                              status
/// ========= ================================================================== =========
///   Setup   Used configuration `CfgUpperBoundaryMinMaxDeadline`_
///           maxDeadline=10min
///     1     Report target checkpoint at maxDeadline-1                           OK
///           Note: Reporting at or after maxDeadline is not possible
///           due to UINT64 type limits (sourceCheckpoint must be > 0).
/// ========= ================================================================== =========
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, CheckpointReport_WithMaximalMaxDeadline)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgUpperBoundaryMinMaxDeadline));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);
    expectProcessActivation(deadlineSupervision, 1);
    expectReportCheckpoint(1, *sourceCheckpoint_process1);
    expectReportCheckpoint(kMaxDeadline, *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(kMaxDeadline);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Checkpoint Report with configured minimal MaxDeadline**
///
/// _`CheckpointReport_WithMinimalMaxDeadline`
///
/// ========= ================================================================== =========
/// Test Step Description                                                        Expected
///                                                                              status
/// ========= ================================================================== =========
///   Setup   Used configuration `CfgLowerBoundaryMaxDeadline`_
///           maxDeadline=minDeadline+1=2ns
///     1     Report target checkpoint at maxDeadline                             OK
///     2     Report target checkpoint at maxDeadline+1                           EXPIRED
/// ========= ================================================================== =========
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, CheckpointReport_WithMinimalMaxDeadline)
{
    const auto maxDeadline = deadlineConfigs.at(kCfgLowerBoundaryMaxDeadline).maxDeadline;
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgLowerBoundaryMaxDeadline));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);
    expectProcessActivation(deadlineSupervision, 1);
    expectReportCheckpoint(1, *sourceCheckpoint_process1);
    expectReportCheckpoint(1 + maxDeadline, *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(maxDeadline);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    expectReportCheckpoint(1, *sourceCheckpoint_process1);
    expectReportCheckpoint((1 + maxDeadline) + 1, *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::expired, (1 + maxDeadline) + 1}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(2 + maxDeadline);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Construction**
///
/// _`VerifyConstruction`
///
/// ========= ================================================ ==============
/// Test Step Description                                      Expected value
///                                                            of getStatus()
/// ========= ================================================ ==============
///   Setup   Used configuration `CfgCommon`_
///     1     Verify normal initialization                     deactivated
/// ========= ================================================ ==============
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyConstruction)
{
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // *** Step 1: Verify normal initialization
    EXPECT_STREQ(deadlineSupervision0.getConfigName(), "CfgCommon");
    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Data Loss event**
///
/// _`VerifyDataLossEvent`
///
/// ========= ============================================================================= ====================
/// Test Step Description                                                                   Expected
///                                                                                         status, timestamp
/// ========= ============================================================================= ====================
///   Setup   Used configuration `CfgCommon`_
///     1     Deadline0: Report data loss event via checkpoint                               Expired,
///                                                                                          data_loss:1ms,
///                                                                                          execError: default
///     2     Deadline0: Report data loss event via checkpoint a 2nd time (no message log)   Expired,
///                                                                                          data_loss:11ms
///     3     Deadline0: Report checkpoints without data loss (retain old state)             Expired,
///                                                                                          data_loss:21ms
///     4     Deadline1: Report too many checkpoints (History buffer overflow)               Expired,
///           Note: Sync event also fails.                                                   data_loss:1ms,
///                                                                                          execError: default
///     5     Deadline1: Report checkpoints without data loss (retain old state)             Expired,
///                                                                                          data_loss:1ms
/// ========= ============================================================================= ====================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyDataLossEvent)
{
    {
        supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
        deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

        // *** Step1: Report data loss event via checkpoint
        expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision0.evaluate(1 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});
        ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);

        expectReportCheckpoint(0, *sourceCheckpoint_process1, EData::data_loss);
        expectLocalNotification({{supervision::Deadline::EStatus::expired, 1 * 1000 * 1000}});
        expectEvaluation(EData::data_loss);

        logCheck.capture();
        deadlineSupervision0.evaluate(11 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

        ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_TRUE(deadlineSupervision0.getProcessExecutionError() ==
                    ifexm::ProcessCfg::kDefaultProcessExecutionError);

        // *** Step2: Report data loss event via checkpoint a 2nd time (no message log)
        expectReportCheckpoint(0, *sourceCheckpoint_process1, EData::data_loss);
        expectEvaluation(EData::data_loss);

        logCheck.capture();
        deadlineSupervision0.evaluate(22 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {});

        ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_EQ(deadlineSupervision0.getTimestamp(), (11 * 1000 * 1000));

        // *** Step3: Report checkpoints without data loss
        expectReportCheckpoint((32 * 1000 * 1000), *sourceCheckpoint_process1, EData::no_data_loss);
        expectReportCheckpoint((40 * 1000 * 1000), *targetCheckpoint_process1, EData::no_data_loss);
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision0.evaluate(41 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {});

        ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_EQ(deadlineSupervision0.getTimestamp(), (11 * 1000 * 1000));
    }

    {
        supervision::Deadline deadlineSupervision1(deadlineConfigs.at(kCfgCommon));
        deadlineSupervision1.attachObserver(*supervision::s_mockLocal_p);

        // *** Step4: Report too many checkpoints (History buffer overflow)
        expectEvaluation();
        logCheck.capture();
        deadlineSupervision1.evaluate(1 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {});

        // Try to fill history buffer with 21 checkpoints: activation + 20 checkpoints (maximum 20)
        expectProcessActivation(deadlineSupervision1, 1 * 1000 * 1000);
        for (uint8_t report{0}; report < 10; report++)
        {
            expectReportCheckpoint(((10 * 1000 * 1000) + ((report + 1) * 10 * 1000 * 1000)),
                                   *sourceCheckpoint_process1);
            expectReportCheckpoint(((18 * 1000 * 1000) + ((report + 1) * 10 * 1000 * 1000)),
                                   *targetCheckpoint_process1);
        }
        expectLocalNotification({{supervision::Deadline::EStatus::expired, 1 * 1000 * 1000}});
        expectEvaluation(EData::data_loss);

        logCheck.capture();
        deadlineSupervision1.evaluate(120 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

        ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_TRUE(deadlineSupervision1.getProcessExecutionError() ==
                    ifexm::ProcessCfg::kDefaultProcessExecutionError);

        // *** Step5: Report checkpoints without data loss
        expectReportCheckpoint((130 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((138 * 1000 * 1000), *targetCheckpoint_process1);
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision1.evaluate(139 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {});

        ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::expired);
        ASSERT_EQ(deadlineSupervision1.getTimestamp(), (1 * 1000 * 1000));
    }
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss event from history buffer overflow**
///
/// _`VerifyDataLossEventHistoryBufferOverflow`
///
/// ========= ============================================================ ==================== =================
/// Test Step Description                                                  Expected value       Expected value
///                                                                        of getStatus()       of getTimestamp()
/// ========= ============================================================ ==================== =================
///   Setup   Used configuration `CfgCommon`_
///     1     Report correct deadline.                                      OK                  target:15ms
///     2     Report history buffer overflow via activation checkpoint.     Expired,            data_loss:18ms
///                                                                         execError: default
///     3     Restart process. Report correct deadline.                     DEACTIVATED,OK      target:55ms
///     4     Report history buffer overflow via deactivation checkpoint.   Expired,            data_loss:60ms
///                                                                         execError: default
///     5     Restart process. Report correct deadline.                     DEACTIVATED,OK      target:110ms
/// ========= ============================================================ ==================== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyDataLossEventHistoryBufferOverflow)
{
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // *** Step1: Report correct deadline
    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((15 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(18 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);

    // *** Step2: Report data loss event via activation checkpoint
    expectProcessDeactivation(deadlineSupervision0, 19 * 1000 * 1000);
    for (uint8_t cycle{0}; cycle < 19; cycle++)
    {
        expectUnknownReportCheckpoint(deadlineSupervision0, ((20 + cycle) * 1000 * 1000), *unknownCheckpoint1_process1);
    }
    expectProcessActivation(deadlineSupervision0, 41 * 1000 * 1000, ifexm::ProcessState::EProcState::init);
    expectLocalNotification({{supervision::Deadline::EStatus::expired, 18 * 1000 * 1000}});
    expectEvaluation(EData::data_loss);

    logCheck.capture();
    deadlineSupervision0.evaluate(42 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "History Buffer Overflow"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_TRUE(deadlineSupervision0.getProcessExecutionError() == ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // *** Step3: Report correct deadline
    // Previous Activation event was not processed due to buffer overflow
    // Still process information was updated
    expectProcessDeactivation(deadlineSupervision0, 46 * 1000 * 1000);
    expectProcessActivation(deadlineSupervision0, 47 * 1000 * 1000);
    expectReportCheckpoint((50 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((55 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 46 * 1000 * 1000},
                             {supervision::Deadline::EStatus::ok, 47 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(60 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);

    // *** Step4: Report data loss event via deactivation checkpoint
    for (uint8_t cycle{0}; cycle < 20; cycle++)
    {
        expectUnknownReportCheckpoint(deadlineSupervision0, ((65 + cycle) * 1000 * 1000), *unknownCheckpoint1_process1);
    }
    expectProcessDeactivation(deadlineSupervision0, 90 * 1000 * 1000);
    expectLocalNotification({{supervision::Deadline::EStatus::expired, 60 * 1000 * 1000}});
    expectEvaluation(EData::data_loss);

    logCheck.capture();
    deadlineSupervision0.evaluate(95 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "History Buffer Overflow"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision0.getTimestamp(), (60 * 1000 * 1000));
    ASSERT_TRUE(deadlineSupervision0.getProcessExecutionError() == ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // *** Step5: Report correct deadline
    // Deactivation not ignored, previous deactivation got reverted due to data loss
    expectProcessDeactivation(deadlineSupervision0, 100 * 1000 * 1000);
    expectProcessActivation(deadlineSupervision0, 101 * 1000 * 1000);
    expectReportCheckpoint((105 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((110 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 100 * 1000 * 1000},
                             {supervision::Deadline::EStatus::ok, 101 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(115 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss event from history buffer overflow with minimal buffer size**
///
/// | _`VerifyHistoryBufferOverflow_WithMinimalBufferSize`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028`
///
/// ========= ==================================================================== ====================
/// Test Step Description                                                          Expectation
/// ========= ==================================================================== ====================
///   Setup   Use configuration `CfgLowerBoundaryBufferSize`_ (buffer size = 0)
///     1     Report activation event
///     2     Evaluate()                                                            EXPIRED, History
///                                                                                 Buffer overflow
/// ========= ==================================================================== ====================
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyHistoryBufferOverflow_WithMinimalBufferSize)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgLowerBoundaryBufferSize));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // #1
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000, ifexm::ProcessState::EProcState::init);

    // #2
    expectLocalNotification({{supervision::Deadline::EStatus::expired, 0}});
    expectEvaluation(EData::data_loss);
    logCheck.capture();
    deadlineSupervision.evaluate(1 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "History Buffer Overflow"}});
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss event from history buffer overflow with maximal buffer size**
///
/// | _`VerifyHistoryBufferOverflow_WithMaximalBufferSizes`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028`
///
/// ========= ======================================================================== ====================
/// Test Step Description                                                              Expectation
/// ========= ======================================================================== ====================
///   Setup   Use configuration `CfgUpperBoundaryBufferSize`_
///           (buffer size = UINT16_MAX)
///     1     Report activation event
///           Report UINT16_MAX checkpoints
///     3     Evaluate()                                                               EXPIRED, History
///                                                                                    Buffer overflow
/// ========= ======================================================================== ====================
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyHistoryBufferOverflow_WithMaximalBufferSizes)
{
    // #1
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgUpperBoundaryBufferSize));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);
    const auto bufferSize = deadlineConfigs.at(kCfgUpperBoundaryBufferSize).checkpointBufferSize;

    // #2
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000);
    for (std::uint16_t i = 0; i < bufferSize; i++)
    {
        expectReportCheckpoint((1 + i) * 1000 * 1000, *sourceCheckpoint_process1);
    }

    // #3
    expectLocalNotification({{supervision::Deadline::EStatus::expired, 0}});
    expectEvaluation(EData::data_loss);
    logCheck.capture();
    deadlineSupervision.evaluate(bufferSize * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "History Buffer Overflow"}});
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify time sorting buffer for reported checkpoints from multiple supervised entities**
///
/// _`VerifyTimeSortingBuffer_MultipleSupervisedEntities`
///
/// ========= ====================================================================== ============ ==================
/// Test Step Description                                                            Expected     Expected
///                                                                                  status       timestamp
/// ========= ====================================================================== ============ ==================
///   Setup   | Used configuration `CfgCommon`_
///           | NOTE: Sorting of events can be verified for unsorted checkpoints
///           | and process state events in this test. Sorting within process
///           | state events cannot be verified in UT. This has to be verified in
///           | higher tests. (e.g, component test)
///     1     | Simulate reporting of checkpoints from different SupervisedEntities
///           | Supervised Entity B: Target: 18ms
///           | Supervised Entity B: Target: 48ms
///           | Supervised Entity A: Target: 10ms
///           | Supervised Entity A: Target: 40ms                                     Ok           target:48ms
/// ========= ====================================================================== ============ ==================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyTimeSortingBuffer_MultipleSupervisedEntities)
{
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // 1
    expectProcessActivation(deadlineSupervision0, 1 * 1000 * 1000);
    // Report target twice (SupervisedEntity B)
    expectReportCheckpoint((18 * 1000 * 1000), *targetCheckpoint_process1);
    expectReportCheckpoint((48 * 1000 * 1000), *targetCheckpoint_process1);
    // Report source twice (SupervisedEntity A)
    // Go back in history and report source before target
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((40 * 1000 * 1000), *sourceCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(50 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::ok);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify time sorting buffer with unsorted process events and checkpoint events**
///
/// _`VerifyTimeSortingBuffer_SortedActivationDeactivation`
///
/// ========= ====================================================================== ============ ==================
/// Test Step Description                                                            Expected     Expected
///                                                                                  status       timestamp
/// ========= ====================================================================== ============ ==================
///   Setup   | Used configuration `CfgCommon`_
///           | NOTE: Sorting of events can be verified for unsorted checkpoints
///           | and process state events in this test. Sorting within process
///           | state events cannot be verified in UT. This has to be verified in
///           | higher tests. (e.g, component test)
///     1     | Report below unsorted events to trigger minimum deadline error:
///           |  deactivation: 120ms
///           |  target: 72ms, source: 70ms,                                         Ok,Expired,
///           |  activation: 66ms                                                    Deactivated  deactivation:80ms
/// ========= ====================================================================== ============ ==================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyTimeSortingBuffer_SortedActivationDeactivation)
{
    supervision::Deadline deadlineSupervision0(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision0.attachObserver(*supervision::s_mockLocal_p);

    // 1
    expectProcessDeactivation(deadlineSupervision0, (80 * 1000 * 1000));
    expectReportCheckpoint((72 * 1000 * 1000), *targetCheckpoint_process1);
    expectReportCheckpoint((70 * 1000 * 1000), *sourceCheckpoint_process1);
    expectProcessActivation(deadlineSupervision0, (66 * 1000 * 1000));
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 66 * 1000 * 1000},
                             {supervision::Deadline::EStatus::expired, 72 * 1000 * 1000},
                             {supervision::Deadline::EStatus::deactivated, 80 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision0.evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision0.getStatus(), supervision::Deadline::EStatus::deactivated);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify transitions not covered by requirement based testing**
///
/// | _`ReqBasedTest_SWS_PHM_00240`
/// | :need:`SWS_PHM_00240`
///
/// ========= ================================================== ============== =================
/// Test Step Description                                        Expected value Expected value
///                                                              of getStatus() of getTimestamp()
/// ========= ================================================== ============== =================
///   Setup   Used configuration `CfgCommon`_
///     1     Verify initial state                               Deactivated
///     2     Supervised Process activeFG[0] init                Ok             target:18ms
///     3     Report target 3 ms too early                       Expired        target:23ms
///     4     Supervised Process activeFG[0] sigterm             Deactivated    deactivation:28ms
/// ========= ================================================== ============== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, ReqBasedTest_SWS_PHM_00240)
{
    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // 1. Verify initial state
    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::deactivated);

    // 2. Supervised Process activeFG[0] init
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000);
    expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((18 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);

    // 3. Report target 3 ms too early
    expectReportCheckpoint((20 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((21 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::expired, 21 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(24 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);

    // 4. Supervised Process activeFG[0] sigterm
    expectProcessDeactivation(deadlineSupervision, 28 * 1000 * 1000);
    expectReportCheckpoint((30 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((38 * 1000 * 1000), *targetCheckpoint_process1);
    expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 28 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(39 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::deactivated);
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the consistency of deadline supervision for process terminations**
///
/// _`VerifyTermination`
///
/// ========= =============================================================== ================= =================
/// Test Step Description                                                     Expected          Expected
///                                                                           behavior          status,timestamp
/// ========= =============================================================== ================= =================
///   Setup   Used configuration `CfgCommon`_
///     1     Verify initial state                                                               Deactivated
///     2     "Process1" has proc state init and activeFG[0]                                     Ok,
///                                                                                              activation:1ms
///     3     Report source, "Process1" has proc state sigterm,                                  Deactivated,
///           report target (max error)                                                          deactivation:11ms
///   Setup   Used configuration CfgTwoProcesses
///     4     Verify initial state                                                               Deactivated
///     5     "Process1" and "Process2" have proc stat init and activeFG[0]                      Ok,
///                                                                                              activation:2ms
///     6     Report source, "Process1" has proc state sigterm,                                  Deactivated,
///           report target (max error)                                                          deactivation:11ms
///     7     Report source, "Process2" has proc state sigterm,               Checkp.ignored     Deactivated,
///           report target (max error)                                                          deactivation:11ms
///     8     Report source, "Process1" has proc state init,                  Source ignored     Deactivated,
///           report target (max error)                                                          deactivation:11ms
///     9     Report source, "Process2" has proc state init,                                     Ok,
///           report target (max error)                                                          target:46ms
///    10     Report source, report target (no error),                                           Deactivated,
///           "Process2" has proc state sigterm                                                  target:56ms
///    11     "Process2" has proc state init, Report source,                                     Ok,
///           report target (no error)                                                           target:66ms,
///           Report source, report target (max error),                                          Expired,
///           "Process2" has proc state sigterm                                                  Deactivated,
///                                                                                              deactivation:86ms
/// ========= =============================================================== ================= =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyTermination)
{
    {
        // 1
        supervision::Deadline deadlineSupervision1(deadlineConfigs.at(kCfgCommon));
        deadlineSupervision1.attachObserver(*supervision::s_mockLocal_p);

        ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::deactivated);

        // 2
        expectProcessActivation(deadlineSupervision1, 1 * 1000 * 1000);
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision1.evaluate(2 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

        ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::ok);

        // 3
        expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
        expectProcessDeactivation(deadlineSupervision1, 11 * 1000 * 1000);
        expectReportCheckpoint((16 * 1000 * 1000), *targetCheckpoint_process1);
        expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 11 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision1.evaluate(17 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

        ASSERT_EQ(deadlineSupervision1.getStatus(), supervision::Deadline::EStatus::deactivated);
    }
    {
        // 4
        supervision::Deadline deadlineSupervision2(deadlineConfigs.at(kCfgTwoProcesses));
        deadlineSupervision2.attachObserver(*supervision::s_mockLocal_p);

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);

        // 5
        // Only 1 of 2 processes started
        expectProcessNoChange(deadlineSupervision2, 1 * 1000 * 1000, *processState1_p,
                              ifexm::ProcessState::EProcState::init);
        // 2 of 2 processes started
        expectProcessActivation(deadlineSupervision2, 2 * 1000 * 1000, *processState2_p);
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 2 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(3 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);

        // 6
        expectReportCheckpoint((10 * 1000 * 1000), *sourceCheckpoint_process1);
        // 1 of 2 processes terminated -> deactivates deadline supervision
        expectProcessDeactivation(deadlineSupervision2, 11 * 1000 * 1000, *processState1_p);
        expectReportCheckpoint((16 * 1000 * 1000), *targetCheckpoint_process2);
        expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 11 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(17 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);

        // 7
        expectReportCheckpoint((20 * 1000 * 1000), *sourceCheckpoint_process1);
        // 2 of 2 process terminated, deadline supervision was already deactivated
        expectProcessNoChange(deadlineSupervision2, 21 * 1000 * 1000, *processState2_p,
                              ifexm::ProcessState::EProcState::sigterm);
        expectReportCheckpoint((26 * 1000 * 1000), *targetCheckpoint_process2);
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(27 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
        ASSERT_EQ(deadlineSupervision2.getTimestamp(), (11 * 1000 * 1000));

        // 8
        expectReportCheckpoint((30 * 1000 * 1000), *sourceCheckpoint_process1);
        // Only 1 of 2 processes started
        expectProcessNoChange(deadlineSupervision2, 31 * 1000 * 1000, *processState1_p,
                              ifexm::ProcessState::EProcState::init);
        expectReportCheckpoint((36 * 1000 * 1000), *targetCheckpoint_process2);
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(37 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
        ASSERT_EQ(deadlineSupervision2.getTimestamp(), (11 * 1000 * 1000));

        // 9
        expectReportCheckpoint((40 * 1000 * 1000), *sourceCheckpoint_process1);
        // 2 of 2 processes started -> activation of deadline supervision
        expectProcessActivation(deadlineSupervision2, 41 * 1000 * 1000, *processState2_p);
        expectReportCheckpoint((46 * 1000 * 1000), *targetCheckpoint_process2);
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 41 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(47 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);

        // 10
        expectReportCheckpoint((50 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((55 * 1000 * 1000), *targetCheckpoint_process2);
        // 1 of 2 processes terminated -> deactivated deadline supervision
        expectProcessDeactivation(deadlineSupervision2, 56 * 1000 * 1000, *processState2_p);
        expectLocalNotification({{supervision::Deadline::EStatus::deactivated, 56 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(57 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
        ASSERT_EQ(deadlineSupervision2.getTimestamp(), (56 * 1000 * 1000));

        // 11
        // 2 of 2 processes are running again -> activation of deadline supervision
        expectProcessActivation(deadlineSupervision2, 60 * 1000 * 1000, *processState2_p);
        expectReportCheckpoint((61 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((66 * 1000 * 1000), *targetCheckpoint_process2);
        expectLocalNotification({{supervision::Deadline::EStatus::ok, 60 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(67 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::ok);

        expectReportCheckpoint((70 * 1000 * 1000), *sourceCheckpoint_process1);
        expectReportCheckpoint((85 * 1000 * 1000), *targetCheckpoint_process2);
        // 1 of 2 processes terminated -> deactivates deadline supervision
        expectProcessDeactivation(deadlineSupervision2, 86 * 1000 * 1000, *processState2_p);
        expectLocalNotification({{supervision::Deadline::EStatus::expired, (80 * 1000 * 1000) + 1},
                                 {supervision::Deadline::EStatus::deactivated, 86 * 1000 * 1000}});
        expectEvaluation();

        logCheck.capture();
        deadlineSupervision2.evaluate(87 * 1000 * 1000);
        logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}, {"DEBUG", "DEACTIVATED"}});

        ASSERT_EQ(deadlineSupervision2.getStatus(), supervision::Deadline::EStatus::deactivated);
    }
}

class Deadline_ProcessExecError_UT
    : public ::testing::WithParamInterface<
          std::tuple</*funcGrpStateId*/ int16_t, /*procExecError*/ ifexm::ProcessCfg::ProcessExecutionError>>,
      public Deadline_UT
{
};

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reported process execution error for expired deadline supervision**
///
/// _`VerifyProcessExecutionError`
///
/// ========= ======================================================================= ================================
/// Test Step Description                                                             Expected status, timestamp
/// ========= ======================================================================= ================================
///   Setup   | Used configuration CfgTwoProcesses
///           | RUN1: funcGrpId:0, execError:0
///           | RUN2: funcGrpId:10, execError:100
///           | RUN3: funcGrpId:42, execError:420
///           | RUN4: funcGrpId:INT16_MAX, execError:UINT32_MAX
///     1     | Verify initial state                                                  Deactivated
///     2     | "Process1" and "Process2" have proc stat init and active FG (at 10ms) Ok at 10ms,
///     3     | Report source (20ms),                                                 Expired at 30ms+1ns,
///           | report target (35ms) which triggers max error                         ProcExecError is set according
///           |                                                                       to current function group state.
/// ========= ======================================================================= ================================
///
/// @endverbatim
/// @}
TEST_P(Deadline_ProcessExecError_UT, VerifyProcessExecutionError)
{
    auto funGrpState{std::get<0>(GetParam())};
    auto procExecError{std::get<1>(GetParam())};

    supervision::Deadline deadlineSupervision(deadlineConfigs.at(kCfgTwoProcesses));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::deactivated);

    currentFgState = funGrpState;
    expectProcessNoChange(deadlineSupervision, 8 * 1000 * 1000, *processState1_p,
                          ifexm::ProcessState::EProcState::init);
    expectProcessActivation(deadlineSupervision, 10 * 1000 * 1000, *processState2_p,
                            ifexm::ProcessState::EProcState::init);
    expectReportCheckpoint((20 * 1000 * 1000), *sourceCheckpoint_process1);
    expectReportCheckpoint((35 * 1000 * 1000), *targetCheckpoint_process2);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, (10 * 1000 * 1000)},
                             {supervision::Deadline::EStatus::expired, ((30 * 1000 * 1000) + 1)}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(110 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_EQ(deadlineSupervision.getProcessExecutionError(), procExecError);
}

INSTANTIATE_TEST_CASE_P(Deadline_ExecErrors, Deadline_ProcessExecError_UT,
                        ::testing::Values(std::make_tuple(fgStateMin, execErrorMin),
                                          std::make_tuple(fgStateMid1, execErrorMid1),
                                          std::make_tuple(fgStateMid2, execErrorMid2),
                                          std::make_tuple(fgStateMax, execErrorMax)),
                        [](const ::testing::TestParamInfo<Deadline_ProcessExecError_UT::ParamType>& info) {
                            std::string name = "FunGrp_" + std::to_string(std::get<0>(info.param));
                            name += "_ExecError_" + std::to_string(std::get<1>(info.param));
                            return name;
                        });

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
/// _`VerifyDataCorruption`
///
/// ========= ================================================== ================== =================
/// Test Step Description                                        Expected value     Expected value
///                                                              of getStatus()     of getTimestamp()
/// ========= ================================================== ================== =================
///   Setup   Used configuration `CfgCommon`_
///     1     Activate Deadline Supervision                      Ok                 activation:1ms
///     2     Force data corruption of deadlineStatus            Expired,           data_loss:2ms
///                                                              execError: default
/// ========= ================================================== ================== =================
///
/// @endverbatim
/// @}
TEST_F(Deadline_UT, VerifyDataCorruption)
{
    DeadlineCorruptData deadlineSupervision(deadlineConfigs.at(kCfgCommon));
    deadlineSupervision.attachObserver(*supervision::s_mockLocal_p);

    // 1
    expectProcessActivation(deadlineSupervision, 1 * 1000 * 1000);
    expectLocalNotification({{supervision::Deadline::EStatus::ok, 1 * 1000 * 1000}});
    expectEvaluation();

    logCheck.capture();
    deadlineSupervision.evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::ok);

    // 2
    expectLocalNotification({{supervision::Deadline::EStatus::expired, 2 * 1000 * 1000}});
    expectEvaluation();

    deadlineSupervision.forceStatus(1234);  // Force Data Corruption
    logCheck.capture();
    deadlineSupervision.evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(deadlineSupervision.getStatus(), supervision::Deadline::EStatus::expired);
    ASSERT_TRUE(deadlineSupervision.getProcessExecutionError() == ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

class Deadline_UT_ParameterizedState : public Deadline_UT,
                                       public ::testing::WithParamInterface<supervision::Deadline::EStatus>
{
public:
    void SetUp() override
    {
        deadline.attachObserver(*supervision::s_mockLocal_p);
    }

    /// @brief Moves deadline supervision to the desired state
    /// @param[in] deadline The deadline supervision
    /// @param[in] desiredState Target state
    /// @return The last syncTimestamp that was used for evaluation
    timers::NanoSecondType moveToState(supervision::Deadline& deadline, supervision::Deadline::EStatus desiredState)
    {
        timers::NanoSecondType timestamp = 1 * 1000 * 1000;
        switch (desiredState)
        {
            case supervision::Deadline::EStatus::deactivated:
            {
                return 0;
            }
            case supervision::Deadline::EStatus::ok:
            {
                return moveToOkState(deadline, timestamp);
            }
            case supervision::Deadline::EStatus::expired:
            {
                return moveToExpiredState(deadline, timestamp);
            }
            default:
            {
                throw std::runtime_error("invalid state");
            }
        };
    }

    timers::NanoSecondType moveToOkState(supervision::Deadline& deadline, timers::NanoSecondType timestamp)
    {
        expectProcessActivation(deadline, timestamp);
        expectLocalNotification({{supervision::Deadline::EStatus::ok, timestamp}});
        expectEvaluation();
        timestamp += 1;
        deadline.evaluate(timestamp);
        EXPECT_THAT(deadline.getStatus(), ::testing::Eq(supervision::Deadline::EStatus::ok));
        return timestamp;
    }

    timers::NanoSecondType moveToExpiredState(supervision::Deadline& deadline, timers::NanoSecondType timestamp)
    {
        timestamp = moveToOkState(deadline, timestamp);
        timestamp += 1;
        expectReportCheckpoint(timestamp, *sourceCheckpoint_process1);
        expectReportCheckpoint(timestamp, *sourceCheckpoint_process1);
        expectLocalNotification({{supervision::Deadline::EStatus::expired, timestamp}});
        expectEvaluation();
        timestamp += 1;
        deadline.evaluate(timestamp);
        EXPECT_THAT(deadline.getStatus(), ::testing::Eq(supervision::Deadline::EStatus::expired));
        return timestamp;
    }

protected:
    supervision::Deadline deadline{deadlineConfigs.at(kCfgCommon)};
    const std::uint16_t checkpointBufferSize{deadlineConfigs.at(kCfgCommon).checkpointBufferSize};
};

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify history buffer overflow via checkpoint report in all supervision states**
///
/// _`VerifyHistoryBufferOverflow_viaCheckpointReport`
///
/// ========= ================================================== ============== ======================
/// Test Step Description                                        Initial Status Expected final status
/// ========= ================================================== ============== ======================
///   Setup   Used configuration `CfgCommon`_
///     1     Move deadline supervision to start state
///     2     Report more checkpoints than history buffer
///           size
///           Test Run 1                                          Deactivated    Expired,
///                                                                              execError: default
///           Test Run 2                                          Ok             Expired,
///                                                                              execError: default
///           Test Run 3                                          Expired        Expired
/// ========= ================================================== ============== ======================
///
/// @endverbatim
/// @}
TEST_P(Deadline_UT_ParameterizedState, VerifyHistoryBufferOverflow_viaCheckpointReport)
{
    // #1
    supervision::Deadline::EStatus startState = GetParam();
    const timers::NanoSecondType lastSyncTimestamp = moveToState(deadline, startState);
    timers::NanoSecondType timestamp = lastSyncTimestamp;

    // #2
    for (int i = 0; i < checkpointBufferSize + 1; i++)
    {
        timestamp += 1;
        expectUnknownReportCheckpoint(deadline, timestamp, *unknownCheckpoint1_process1);
    }

    if (startState != supervision::Deadline::EStatus::expired)
    {
        expectLocalNotification({{supervision::Deadline::EStatus::expired, lastSyncTimestamp}});
    }
    expectEvaluation(EData::data_loss);
    deadline.evaluate(timestamp);

    // If startState is expired, default execution error for data loss is not expected here.
    if (startState != supervision::Deadline::EStatus::expired)
    {
        ASSERT_TRUE(deadline.getProcessExecutionError() == ifexm::ProcessCfg::kDefaultProcessExecutionError);
    }
    ASSERT_THAT(deadline.getStatus(), ::testing::Eq(supervision::Deadline::EStatus::expired));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify history buffer overflow via process state report in all supervision states**
///
/// _`VerifyHistoryBufferOverflow_viaProcessStateReport`
///
/// ========= ================================================== ============== ======================
/// Test Step Description                                        Initial Status Expected final status
/// ========= ================================================== ============== ======================
///   Setup   Used configuration `CfgCommon`_
///     1     Move deadline supervision to start state
///     2     Report more process states than history buffer
///           size
///           Test Run 1                                          Deactivated    Expired,
///                                                                              execError: default
///           Test Run 2                                          Ok             Expired,
///                                                                              execError: default
///           Test Run 3                                          Expired        Expired
/// ========= ================================================== ============== ======================
///
/// @endverbatim
/// @}
TEST_P(Deadline_UT_ParameterizedState, VerifyHistoryBufferOverflow_viaProcessStateReport)
{
    // #1
    supervision::Deadline::EStatus startState = GetParam();
    const timers::NanoSecondType lastSyncTimestamp = moveToState(deadline, startState);
    timers::NanoSecondType timestamp = lastSyncTimestamp;

    // #2
    for (int i = 0; i < checkpointBufferSize; i++)
    {
        timestamp += 1;
        expectProcessActivation(deadline, timestamp);
    }
    timestamp += 1;
    expectProcessActivation(deadline, timestamp, ifexm::ProcessState::EProcState::init);
    if (startState != supervision::Deadline::EStatus::expired)
    {
        expectLocalNotification({{supervision::Deadline::EStatus::expired, lastSyncTimestamp}});
    }
    expectEvaluation(EData::data_loss);
    deadline.evaluate(timestamp);

    if (startState != supervision::Deadline::EStatus::expired)
    {
        ASSERT_TRUE(deadline.getProcessExecutionError() == ifexm::ProcessCfg::kDefaultProcessExecutionError);
    }
    ASSERT_THAT(deadline.getStatus(), ::testing::Eq(supervision::Deadline::EStatus::expired));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify shared memory overflow in all supervision states**
///
/// _`VerifySharedMemoryOverflow`
///
/// ========= ================================================== ============== ======================
/// Test Step Description                                        Initial Status Expected final status
/// ========= ================================================== ============== ======================
///   Setup   Used configuration `CfgCommon`_
///     1     Move deadline supervision to start state
///     2     Report shared memory overflow event
///     3     Evaluate deadline supervision:
///           Test Run 1                                          Deactivated    Expired,
///                                                                              execError: default
///           Test Run 2                                          Ok             Expired,
///                                                                              execError: default
///           Test Run 3                                          Expired        Expired
/// ========= ================================================== ============== ======================
///
/// @endverbatim
/// @}
TEST_P(Deadline_UT_ParameterizedState, VerifySharedMemoryOverflow)
{
    // #1
    supervision::Deadline::EStatus startState = GetParam();
    const timers::NanoSecondType lastSyncTimestamp = moveToState(deadline, startState);
    timers::NanoSecondType timestamp = lastSyncTimestamp;

    // #2
    timestamp += 1;
    expectReportCheckpoint(0, *sourceCheckpoint_process1, EData::data_loss);

    if (startState != supervision::Deadline::EStatus::expired)
    {
        expectLocalNotification({{supervision::Deadline::EStatus::expired, lastSyncTimestamp}});
    }
    expectEvaluation(EData::data_loss);
    deadline.evaluate(timestamp);

    if (startState != supervision::Deadline::EStatus::expired)
    {
        ASSERT_TRUE(deadline.getProcessExecutionError() == ifexm::ProcessCfg::kDefaultProcessExecutionError);
    }
    ASSERT_THAT(deadline.getStatus(), ::testing::Eq(supervision::Deadline::EStatus::expired));
}

/// @page DeadlineUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify deadline stays in same state for subsequent evaluations without data**
///
/// _`VerifyNoopOperation`
///
/// ========= ================================================== ============== ======================
/// Test Step Description                                        Initial Status Expected final status
/// ========= ================================================== ============== ======================
///   Setup   Used configuration `CfgCommon`_
///     1     Move deadline supervision to start state
///     2     Evaluate deadline supervision for two cycles
///           without reporting any data:
///           Test Run 1                                          Deactivated    Deactivated
///           Test Run 2                                          Ok             Ok
///           Test Run 3                                          Expired        Expired
/// ========= ================================================== ============== ======================
///
/// @endverbatim
/// @}
TEST_P(Deadline_UT_ParameterizedState, VerifyNoopOperation)
{
    // #1
    supervision::Deadline::EStatus startState = GetParam();
    timers::NanoSecondType lastSyncTimestamp = moveToState(deadline, startState);

    // #2
    expectEvaluation();
    deadline.evaluate(lastSyncTimestamp + 1000);
    expectEvaluation();
    deadline.evaluate(lastSyncTimestamp + 2000);

    ASSERT_THAT(deadline.getStatus(), ::testing::Eq(startState));
}

INSTANTIATE_TEST_CASE_P(TestingForAllDeadlineStates, Deadline_UT_ParameterizedState,
                        ::testing::Values(supervision::Deadline::EStatus::deactivated,
                                          supervision::Deadline::EStatus::ok, supervision::Deadline::EStatus::expired),
                        [](const ::testing::TestParamInfo<Deadline_UT_ParameterizedState::ParamType>& info) {
                            const std::string name = "InitialState_" + std::to_string(static_cast<int>(info.param));
                            return name;
                        });

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    // // Gets hold of the event listener list.
    // testing::TestEventListeners& listeners = testing::UnitTest::GetInstance()->listeners();
    // // Adds a listener to the end.  GoogleTest takes the ownership.
    // listeners.Append(new MinimalistPrinter);

    int testResult = RUN_ALL_TESTS();

    delete supervision::s_mockLocal_p;
    delete supervision::s_mockProcessStateTracker_p;

    return testResult;
}
