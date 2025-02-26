//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// @copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================

#include <memory>

#define private public
#include "bosch/vrte/saf/supervision/Logical.hpp"
#undef private

#include <algorithm>
#include <utility>

#include "MockLocal.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessStateTracker.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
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
using ::testing::Sequence;
using ::testing::StrictMock;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of class Logical
///
/// @page LogicalUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Logical_UT
///     :id: TS_UT_SUPERVISION-LOGICAL
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION,
///         DD_DATA_LOSS_EVENT,
///         DD_SUPERVISION_STOP
///     :tags: 
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_fault_inj,
///         test_classi_tree,
///         test_state_transition,
///         test_ASWS_HM_00296,
///         test_ASWS_HM_00273,
///         test_ASWS_HM_00252,
///         test_ASWS_HM_00331,
///         test_SWS_PHM_00240,
///         test_SWS_PHM_00241,
///         test_SWS_PHM_00242,
///         test_SWS_PHM_00243,
///         test_TPS_MANI_03510,
///         test_SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Logical Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a binary test level.
///
///     **Test Design**
///
///         Google test with mocked interfaces is applied for testing Logical class.
///         The following interfaces are not mocked:
///
///             - CheckpointObserver
///             - ProcessState
///
///         A Logical supervision is configured by the struct :cpp:class:`bosch::vrte::saf::supervision::LogicalSupervisionCfg`.
///         The Logical supervision class :cpp:class:`bosch::vrte::saf::supervision::Logical` contains subclasses 
///         :cpp:class:`bosch::vrte::saf::supervision::Logical::Graph` and :cpp:class:`bosch::vrte::saf::supervision::Logical::GraphElement`
///         which are used to construct initial checkpoint, final checkpoint and valid next elements of configured logical graph.
///
///         **Equivalence Class Partitions and Boundary Value Analysis (2-Value)**
///
///         +-------------------------+----------------------+------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         | Input                   | Description          | Partition              | Value                                                       | Configuration/Testcase                                               |
///         +=========================+======================+========================+=============================================================+======================================================================+
///         | f_logicalCfg_r.         | configuration        | valid [any string]     | logicalSupAllGraphFeatures                                  | `logicalSupAllGraphFeatures`_                                        |
///         | cfgName_p               | element              +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | invalid [null ptr]     | | covered by tooling,                                       |                                                                      |
///         |                         |                      |                        | | DSL reference:                                            |                                                                      |
///         |                         |                      |                        | |  *node PhmLogicalSupervision(SHORTNAME, 18)*              |                                                                      |
///         +-------------------------+----------------------+------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         | f_logicalCfg_r.         | configuration        | valid [0,INT16_MAX]    | boundary_values: 0,INT16_MAX                                | `logicalSupMaxBufferMinMaxFunGrpState`_                              |
///         | refFuntionGroupStates_r | element              |                        +-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      |                        | equivalence_values: 10,42                                   | `logicalSupAllGraphFeatures`_                                        |
///         |                         |                      +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | invalid1 [<0]          | Logical object is not constructed.                          |                                                                      |
///         |                         |                      |                        | Tested in *FlatCfgFactory_UT*                               |                                                                      |
///         |                         |                      +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | invalid2 [empty]       | | covered by tooling                                        |                                                                      |
///         |                         |                      |                        | | DSL reference:                                            |                                                                      |
///         |                         |                      |                        | |  *PhmLogicalSupervision.refFunctionGroupStates MANDATORY* |                                                                      |
///         +-------------------------+----------------------+------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         | f_logicalCfg_r.         | configuration        | single [1 process]     | Process1                                                    | `logicalSupMaxBufferMinMaxFunGrpState`_                              |
///         | refProcesses_r          | element              +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | multiple [2 processes] | Process1,Process2                                           | `logicalSupAllGraphFeatures`_                                        |
///         |                         |                      +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | invalid [0 process]    | | covered by tooling                                        |                                                                      |
///         |                         |                      |                        | | DSL reference:                                            |                                                                      |
///         |                         |                      |                        | |  *PhmLogicalSupervision.refProcesses  MANDATORY*          |                                                                      |
///         |                         |                      +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | ProcessExecutionError  | | boundary_values:0, UINT32_MAX                             | `VerifyProcessExecutionErrorPerFgStatePerProcess`_                   |
///         |                         |                      | [0, UINT32_MAX]        | | equivalence_Values: 55                                    |                                                                      |
///         +-------------------------+----------------------+------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         | f_logicalCfg_r.         | configuration        | valid [0,UINT16_MAX]   | boundary_min: 0                                             | `logicalSupMinBuffer`_                                               |
///         | checkpointBufferSize    | element              |                        +-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      |                        | equivalence_value: 20                                       | `logicalSupAllGraphFeatures`_                                        |
///         |                         |                      |                        +-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      |                        | boundary_max: UINT16_MAX                                    | `logicalSupMaxBufferMinMaxFunGrpState`_                              |
///         +-------------------------+----------------------+------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         | f_graphEntries_r        | configuration        | single [1 entry]       | Graph1Initial_100                                           | `logicalSupMaxBufferMinMaxFunGrpState`_                              |
///         |                         | element              +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | multiple [>1 entries]  | Graph0Initial_0, Graph0Initial_1                            | `logicalSupAllGraphFeatures`_                                        |
///         |                         |                      +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | invalid [0 entry]      | covered by tooling constraint VRTE_AS_161                   |                                                                      |
///         +-------------------------+----------------------+------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         | f_graphElements_r       | configuration        | minimum [2 elements]   | elements of logicalSupMinGraphElements                      | `logicalSupMinGraphElements`_                                        |
///         |                         | element              +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | all_graph_features     | | elements of logicalSupAllGraphFeatures                    | `logicalSupAllGraphFeatures`_                                        |
///         |                         |                      | [>2 elements]          | | (possible features of graph from AUTOSAR specification:   |                                                                      |
///         |                         |                      |                        | |  :ref:`Example Control Flow Graph`                        |                                                                      |
///         |                         |                      |                        | |  :ref:`Abstracted Example Control Flow Graph`)            |                                                                      |
///         |                         |                      +------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      | invalid [<=1 entry]    | covered by tooling constraint VRTE_AS_161                   |                                                                      |
///         +-------------------------+----------------------+------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///         | f_syncTimestamp         | argument parameter   | valid [0,UINT64_MAX]   | boundary_min: 0                                             | `CheckSyncTimestampBoundary_Graph2_Evaluation`_                      |
///         |                         |                      |                        +-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      |                        | equivalence_value: 20000000                                 | `ReqBasedTest_TPS_MANI_03510_ASWS_HM_00252_Graph0_TransitionCheck`_  |
///         |                         |                      |                        +-------------------------------------------------------------+----------------------------------------------------------------------+
///         |                         |                      |                        | boundary_max: UINT64_MAX                                    | `CheckSyncTimestampBoundary_Graph2_Evaluation`_                      |
///         +-------------------------+----------------------+------------------------+-------------------------------------------------------------+----------------------------------------------------------------------+
///
///         Each configuration is covered with at least one test case:
///
///         +------------------------------------------+-----------------------------------------------------------------------------------------------------+
///         | Configuration                            | Test Case                                                                                           |
///         +==========================================+=====================================================================================================+
///         | `logicalSupAllGraphFeatures`_            | | `ReqBasedTest_ASWS_HM_00296_00273_Activate_Graph_via_Initial`_                                    |
///         |                                          | | `ReqBasedTest_TPS_MANI_03510_ASWS_HM_00252_Graph0_TransitionCheck`_                               |
///         |                                          | | `ReqBasedTest_ASWS_HM_00331_GraphDeactivatedAfterFinal`_                                          |
///         |                                          | | `ReqBasedTest_SWS_PHM_00240_00241_00242_00243_Activate_Deactivate_via_Process_start_termination`_ |
///         |                                          | | `VerifyTimeSortingBuffer`_                                                                        |
///         |                                          | | [...]                                                                                             |
///         +------------------------------------------+-----------------------------------------------------------------------------------------------------+
///         | `logicalSupMaxBufferMinMaxFunGrpState`_  | `ReqBasedTest_ASWS_HM_00252_Graph1_TransitionCheck`_                                                |
///         +------------------------------------------+-----------------------------------------------------------------------------------------------------+
///         | `logicalSupMinGraphElements`_            | | `ReqBasedTest_ASWS_HM_00252_Graph2_TransitionCheck`_                                              |
///         |                                          | | `VerifyNoOperation_InAllStates`_                                                                  |
///         |                                          | | `CheckSyncTimestampBoundary_Graph2_Evaluation`_                                                   |
///         |                                          | | `Logical_Process_restart_after_crash_leads_from_ok_to_ok_status`_                                 |
///         |                                          | | `Logical_Process_restart_after_crash_leads_from_expired_to_ok_status`_                            |
///         +------------------------------------------+-----------------------------------------------------------------------------------------------------+
///         | `logicalSupMinBuffer`_                   | `VerifyZeroBuffer_Graph3`_                                                                          |
///         +------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
///         **Classification Tree**
///
///          .. uml:: ../Logical/docs/logical-classi-tree.puml
///
///         **State Transitions**
///
///          .. uml:: logical-supervision-state-machine.puml
///
///         Each transition is covered by at least one test.
///
///         +-------------+------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         | State       | Input                              | Action                              | Target State |  TestCase                                                                                         | TestStep               |
///         +=============+====================================+=====================================+==============+===================================================================================================+========================+
///         | Deactivated | None                               | None                                | Deactivated  | `VerifyNoOperation_InAllStates`_                                                                  | Source:1.1, Target:1.2 |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | No Activation/Deactivation event   | None                                | Deactivated  | `ReqBasedTest_SWS_PHM_00240_00241_00242_00243_Activate_Deactivate_via_Process_start_termination`_ | Source:6, Target:7     |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Process Activation event           | Notify Local,                       | Ok           | `ReqBasedTest_SWS_PHM_00240_00241_00242_00243_Activate_Deactivate_via_Process_start_termination`_ | Source:7, Target:8     |
///         |             |                                    | timestamp=activation timestamp      |              |                                                                                                   |                        |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Data Loss (history overflow)       | Notify Local,                       | Expired      | `VerifyZeroBuffer_Graph3`_                                                                        | Source:1, Target:2     |
///         |             |                                    | timestamp=lastSyncTimestamp         |              |                                                                                                   |                        |
///         |             |                                    | ProcessExecutionError=              |              |                                                                                                   |                        |
///         |             |                                    | kDefaultProcessExecutionError       |              |                                                                                                   |                        |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Data Corruption                    | Notify Local,                       | Expired      | `VerifyDataCorruptionDeactivatedToExpired`_                                                       | Source:1, Target:2     |
///         |             |                                    | timestamp=lastSyncTimestamp         |              |                                                                                                   |                        |
///         |             |                                    | ProcessExecutionError=              |              |                                                                                                   |                        |
///         |             |                                    | kDefaultProcessExecutionError       |              |                                                                                                   |                        |
///         +-------------+------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         | Ok          | None                               | None                                | Ok           | `VerifyNoOperation_InAllStates`_                                                                  | Source:2.1, Target:2.2 |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Report valid checkpoint transition | timestamp=checkpoint timestamp      | Ok           | `ReqBasedTest_TPS_MANI_03510_ASWS_HM_00252_Graph0_TransitionCheck`_                               | Source:1.1, Target:1.2 |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Process Deactivation event         | Notify Local,                       | Deactivated  | `ReqBasedTest_SWS_PHM_00240_00241_00242_00243_Activate_Deactivate_via_Process_start_termination`_ | Source:5, Target:6     |
///         |             |                                    | timestamp=deactivation timestamp,   |              |                                                                                                   |                        |
///         |             |                                    | Reset Graph                         |              |                                                                                                   |                        |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Data Loss (clock error)            | Notify Local,                       | Expired      | `VerifyDataLossEventSharedMemory`_                                                                | Source:1, Target:2     |
///         |             |                                    | timestamp=lastSyncTimestamp         |              |                                                                                                   |                        |
///         |             |                                    | ProcessExecutionError=              |              |                                                                                                   |                        |
///         |             |                                    | kDefaultProcessExecutionError       |              |                                                                                                   |                        |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Data Corruption                    | Notify Local,                       | Expired      | `VerifyDataCorruptionOkToExpired`_                                                                | Source:1, Target:2     |
///         |             |                                    | timestamp=lastSyncTimestamp,        |              |                                                                                                   |                        |
///         |             |                                    | ProcessExecutionError=              |              |                                                                                                   |                        |
///         |             |                                    | kDefaultProcessExecutionError       |              |                                                                                                   |                        |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Report invalid checkpoint          | Notify Local,                       | Expired      | `ReqBasedTest_ASWS_HM_00296_00273_Activate_Graph_via_Initial`_                                    | Source:3.1, Target:3.2 |
///         |             | transition                         | timestamp=checkpoint timestamp      |              | `VerifyProcessExecutionErrorPerFgStatePerProcess`_                                                |                        |
///         |             |                                    | ProcessExecutionError (PEE)=        |              |                                                                                                   |                        |
///         |             |                                    | PEE of the process reporting the    |              |                                                                                                   |                        |
///         |             |                                    | invalid checkpoint                  |              |                                                                                                   |                        |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | kRecoveredFromCrash event          | Notify Local,                       | OK           | `Logical_Process_restart_after_crash_leads_from_ok_to_ok_status`_                                 | Source:1, Target:2     |
///         |             |                                    | timestamp=lastSyncTimestamp         |              |                                                                                                   |                        |
///         +-------------+------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         | Expired     | None                               | None                                | Expired      | `VerifyNoOperation_InAllStates`_                                                                  | Source:3.1, Target:3.2 |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | No Activation/Deactivation event   | None                                | Expired      | `ReqBasedTest_TPS_MANI_03510_ASWS_HM_00252_Graph0_TransitionCheck`_                               | Source:2.2, Target:2.3 |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Data Loss (shared memory)          | timestamp=checkpoint timestamp      | Expired      | `VerifyDataLossEventSharedMemory`_                                                                | Source:2, Target:3     |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Data Corruption                    | timestamp=lastSyncTimestamp         | Expired      | `VerifyDataCorruptionExpiredToExpired`_                                                           | Source:1, Target:2     |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Report valid checkpoint transition | timestamp=checkpoint timestamp      | Expired      | `VerifyDataLossEventSharedMemory`_                                                                | Source:3, Target:4     |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | Process Deactivation event         | Notify Local,                       | Deactivated  | `VerifyResetOfGraphOnDeactivation`_                                                               | Source:1, Target:2     |
///         |             |                                    | timestamp=deactivation timestamp,   |              |                                                                                                   |                        |
///         |             |                                    | Reset Graph                         |              |                                                                                                   |                        |
///         |             +------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///         |             | kRecoveredFromCrash event          | Notify Local,                       | OK           | `Logical_Process_restart_after_crash_leads_from_expired_to_ok_status`_                            | Source:1, Target:2     |
///         |             |                                    | timestamp=lastSyncTimestamp         |              |                                                                                                   |                        |
///         +-------------+------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------+------------------------+
///
///         .. note::
///
///             - Process Activation event: If process state is changed to init or running with active function group 
///               state, activation event is triggered.
///             - Process Deactivation event: If process state is changed to sigterm with active function group state, 
///               deactivation event is triggered. If function group state is changed to inactive function group state, 
///               deactivation event is triggered.
///             - Extensive testing for activation/deactivation is not considered in this UT as this is implemented by 
///               ProcessStatetracker class. 
///               e.g: Transition from "Deactivation" to "Activation" when configured processes are started in stages.
///
///         **Coverage for Requirement Based Test and Classification Tree**
///
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | TestCase                                                                                           | TestStep   | Requirement       | CT node                    |
///         +====================================================================================================+============+===================+============================+
///         | `ReqBasedTest_ASWS_HM_00296_00273_Activate_Graph_via_Initial`_                                     | all        | ASWS_HM_00296,    | MultipleInitialCheckpoints |
///         |                                                                                                    |            | ASWS_HM_00273     |                            |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `ReqBasedTest_TPS_MANI_03510_ASWS_HM_00252_Graph0_TransitionCheck`_                                | all        | ASWS_HM_00252     |                            |
///         |                                                                                                    +------------+-------------------+----------------------------+
///         |                                                                                                    | 1          |                   | SelfTransition,            |
///         |                                                                                                    |            |                   | Branch,                    |
///         |                                                                                                    |            |                   | SuccessfulTransition       |
///         |                                                                                                    +------------+-------------------+----------------------------+
///         |                                                                                                    | 2          |                   | FailedTransition           |
///         |                                                                                                    |            |                   | FailedTransition           |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `ReqBasedTest_ASWS_HM_00252_Graph1_TransitionCheck`_                                               | all        | ASWS_HM_00252     | SingleInitialCheckpoint,   |
///         |                                                                                                    |            |                   | SingleFinalCheckpoint      |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `ReqBasedTest_ASWS_HM_00252_Graph2_TransitionCheck`_                                               | all        | ASWS_HM_00252     |                            |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `ReqBasedTest_ASWS_HM_00331_GraphDeactivatedAfterFinal`_                                           | all        | ASWS_HM_00331     | MultipleFinalCheckpoints   |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `ReqBasedTest_SWS_PHM_00240_00241_00242_00243_Activate_Deactivate_via_Process_start_termination`_  | 6          | SWS_PHM_00240     |                            |
///         |                                                                                                    +------------+-------------------+----------------------------+
///         |                                                                                                    | 3          | SWS_PHM_00241     |                            |
///         |                                                                                                    +------------+-------------------+----------------------------+
///         |                                                                                                    | 8          | SWS_PHM_00242     |                            |
///         |                                                                                                    +------------+-------------------+----------------------------+
///         |                                                                                                    | 4,5        | SWS_PHM_00243     |                            |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `VerifyTimeSortingBuffer`_                                                                         | all        |                   | TimeSortedEvents           |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `StopGraphCheck_Sigterm`_                                                                          | all        |                   | StopGraphAfterSigterm      |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `VerifyDataLossEventSharedMemory`_,                                                                | all        |                   | DataLoss                   |
///         | `VerifyDataLossEventHistoryOverflow`_                                                              |            |                   |                            |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `VerifyDataCorruptionDeactivatedToExpired`_,                                                       | all        |                   | DataCorruption             |
///         | `VerifyDataCorruptionOkToExpired`_,                                                                |            |                   |                            |
///         | `VerifyDataCorruptionExpiredToExpired`_                                                            |            |                   |                            |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `VerifyEvaluateWithoutGraph`_                                                                      | all        |                   | EvaluateWithoutGraph       |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `VerifyNoOperation_InAllStates`_                                                                   | all        |                   | EvaluateNoOperation        |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `EvaluationCycle_Spawn_and_Terminate`_                                                             | all        |                   | SpawnAndTerminateInCycle   |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///         | `EvaluationCycle_Terminate_and_Spawn`_                                                             | all        |                   | TerminateAndSpawnInCycle   |
///         +----------------------------------------------------------------------------------------------------+------------+-------------------+----------------------------+
///
///         .. note::
///
///             - Some test design elements (e.g: classification tree node, equivalence class value, state transition 
///               and so on) are covered in more than one test. This is not exhaustively specified in above coverage   
///               tables. This table is intended to show test coverage in at least one test.
///
///     **Configurations**
///
///     .. doxygenpage:: LogicalUTConfig
///        :project: Platform_Health_Management
///
///     **Test cases**
///
///     .. doxygenpage:: LogicalUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class Logical_UT : public ::testing::Test
{
public:
    Logical_UT()
    {
    }
    void SetUp() override
    {
        resetLogical();
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLocal_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockProcessStateTracker_p));
    }
    ~Logical_UT()
    {
        // Do nothing
    }

    void resetLogical(void)
    {
        ifexm::ProcessCfg processCfg1, processCfg2, processCfgBoundary;
        processCfg1.processShortName = "Process1";
        processCfg1.processId = 1;
        processCfg1.configuredFunctionGroupStates = activeFunctionGroupStateIds;
        processCfg1.processExecutionErrors = processExecutionErrorsProcess1;
        processCfg2.processShortName = "Process2";
        processCfg2.processId = 2;
        processCfg2.configuredFunctionGroupStates = activeFunctionGroupStateIds;
        processCfg2.processExecutionErrors = processExecutionErrorsProcess2;
        process1_p = std::make_unique<ifexm::ProcessState>(processCfg1);
        process2_p = std::make_unique<ifexm::ProcessState>(processCfg2);

        refTwoProcesses.clear();
        refTwoProcesses.push_back(process1_p.get());
        refTwoProcesses.push_back(process2_p.get());

        refOneProcess.clear();
        refOneProcess.push_back(process1_p.get());

        graph0CheckpointInitial_0 =
            std::make_unique<ifappl::CheckpointObserver>("Graph0Initial_0", 0, process1_p.get());
        graph0CheckpointInitial_1 =
            std::make_unique<ifappl::CheckpointObserver>("Graph0Initial_1", 1, process2_p.get());
        graph0Checkpoint_2 = std::make_unique<ifappl::CheckpointObserver>("Graph0Checkpoint_2", 2, process1_p.get());
        graph0Checkpoint_3 = std::make_unique<ifappl::CheckpointObserver>("Graph0Checkpoint_3", 3, process2_p.get());
        graph0Checkpoint_4 = std::make_unique<ifappl::CheckpointObserver>("Graph0Checkpoint_4", 4, process1_p.get());
        graph0Checkpoint_5 = std::make_unique<ifappl::CheckpointObserver>("Graph0Checkpoint_5", 5, process2_p.get());
        graph0Checkpoint_6 = std::make_unique<ifappl::CheckpointObserver>("Graph0Checkpoint_6", 6, process1_p.get());
        graph0CheckpointFinal_7 = std::make_unique<ifappl::CheckpointObserver>("Graph0Final_7", 7, process2_p.get());
        graph0CheckpointFinal_8 = std::make_unique<ifappl::CheckpointObserver>("Graph0Final_8", 8, process1_p.get());

        graph1CheckpointInitial_100 =
            std::make_unique<ifappl::CheckpointObserver>("Graph1Initial_100", 100, process1_p.get());
        graph1Checkpoint_101 =
            std::make_unique<ifappl::CheckpointObserver>("Graph1Checkpoint_101", 101, process1_p.get());
        graph1Checkpoint_102 =
            std::make_unique<ifappl::CheckpointObserver>("Graph1Checkpoint_102", 102, process1_p.get());
        graph1CheckpointFinal_103 =
            std::make_unique<ifappl::CheckpointObserver>("Graph1Final_103", 103, process1_p.get());

        graph2CheckpointInitial_200 =
            std::make_unique<ifappl::CheckpointObserver>("Graph2Initial_200", 200, process1_p.get());
        graph2CheckpointFinal_201 =
            std::make_unique<ifappl::CheckpointObserver>("Graph2Final_201", 201, process1_p.get());

        graph3CheckpointInitial_300 =
            std::make_unique<ifappl::CheckpointObserver>("Graph3Initial_300", 300, process1_p.get());
        graph3CheckpointFinal_301 =
            std::make_unique<ifappl::CheckpointObserver>("Graph3Final_301", 301, process1_p.get());

        /// @page LogicalUTConfig
        /// @{
        /// @verbatim embed:rst:leading-slashes
        /// _`logicalSupAllGraphFeatures`
        ///
        ///     This graph contains multiple initial checkpoints and multiple final checkpoints. It contains looped
        ///     transition and self-transition. Multiple processes report logical checkpoints.
        ///
        ///     - 9 Checkpoints: 0 to 8
        ///     - checkpointBufferSize = 20
        ///     - refFunGroupStates = {5, 10, 42}
        ///     - refProcesses = {Process1, Process2}
        ///
        ///     .. uml:: ../Logical/docs/logical-graph-0.puml
        ///
        /// @endverbatim
        /// @}
        supervision::LogicalSupervisionCfg logicalCfgGraph0(activeFunctionGroupStateIds, refTwoProcesses);
        logicalCfgGraph0.cfgName_p = "logicalSupAllGraphFeatures";
        logicalCfgGraph0.checkpointBufferSize = 20;
        logicalSupAllGraphFeatures_p = std::make_unique<supervision::Logical>(logicalCfgGraph0);

        ara::core::Vector<supervision::Logical::GraphElement> graph0;
        ara::core::Vector<supervision::Logical::GraphElement*> entriesGraph0;
        graph0.emplace_back(*graph0CheckpointInitial_0, false);
        graph0.emplace_back(*graph0CheckpointInitial_1, false);
        graph0.emplace_back(*graph0Checkpoint_2, false);
        graph0.emplace_back(*graph0Checkpoint_3, false);
        graph0.emplace_back(*graph0Checkpoint_4, false);
        graph0.emplace_back(*graph0Checkpoint_5, false);
        graph0.emplace_back(*graph0Checkpoint_6, false);
        graph0.emplace_back(*graph0CheckpointFinal_7, true);
        graph0.emplace_back(*graph0CheckpointFinal_8, true);
        graph0.at(0).addValidNextGraphElement(graph0.at(2));
        graph0.at(1).addValidNextGraphElement(graph0.at(2));
        graph0.at(2).addValidNextGraphElement(graph0.at(3));
        graph0.at(3).addValidNextGraphElement(graph0.at(4));
        graph0.at(3).addValidNextGraphElement(graph0.at(5));
        graph0.at(4).addValidNextGraphElement(graph0.at(4));
        graph0.at(4).addValidNextGraphElement(graph0.at(6));
        graph0.at(5).addValidNextGraphElement(graph0.at(2));
        graph0.at(6).addValidNextGraphElement(graph0.at(7));
        graph0.at(6).addValidNextGraphElement(graph0.at(8));

        entriesGraph0.emplace_back(&graph0.at(0));
        entriesGraph0.emplace_back(&graph0.at(1));

        logicalSupAllGraphFeatures_p->addGraph(entriesGraph0, graph0);
        logicalSupAllGraphFeatures_p->attachObserver(*supervision::s_mockLocal_p);

        /// @page LogicalUTConfig
        /// @{
        /// @verbatim embed:rst:leading-slashes
        /// _`logicalSupMaxBufferMinMaxFunGrpState`
        ///
        ///     This graph contains single initial checkpoint and single final checkpoint.  It contains maximum
        ///     checkpoint buffer size and boundary values of funGrpState values. Single process reports logical
        ///     checkpoints.
        ///
        ///     - 4 Checkpoints: 100 to 103
        ///     - checkpointBufferSize = UINT16_MAX
        ///     - refFunGroupStates = {0, 55, INT16_MAX}
        ///     - refProcesses = {Process1}
        ///
        ///     .. uml:: ../Logical/docs/logical-graph-1.puml
        ///
        /// @endverbatim
        /// @}
        supervision::LogicalSupervisionCfg logicalCfgGraph1(activeFunctionGroupStateIdsBoundary, refOneProcess);
        logicalCfgGraph1.cfgName_p = "logicalSupMaxBufferMinMaxFunGrpState";
        logicalCfgGraph1.checkpointBufferSize = UINT16_MAX;
        logicalSupMaxBufferMinMaxFunGrpState_p = std::make_unique<supervision::Logical>(logicalCfgGraph1);

        ara::core::Vector<supervision::Logical::GraphElement> graph1;
        ara::core::Vector<supervision::Logical::GraphElement*> entriesGraph1;
        graph1.emplace_back(*graph1CheckpointInitial_100, false);
        graph1.emplace_back(*graph1Checkpoint_101, false);
        graph1.emplace_back(*graph1Checkpoint_102, false);
        graph1.emplace_back(*graph1CheckpointFinal_103, true);
        graph1.at(0).addValidNextGraphElement(graph1.at(1));
        graph1.at(1).addValidNextGraphElement(graph1.at(2));
        graph1.at(2).addValidNextGraphElement(graph1.at(3));

        entriesGraph1.emplace_back(&graph1.at(0));

        logicalSupMaxBufferMinMaxFunGrpState_p->addGraph(entriesGraph1, graph1);
        logicalSupMaxBufferMinMaxFunGrpState_p->attachObserver(*supervision::s_mockLocal_p);

        /// @page LogicalUTConfig
        /// @{
        /// @verbatim embed:rst:leading-slashes
        /// _`logicalSupMinGraphElements`
        ///
        ///     This graph contains single initial checkpoint and single final checkpoint.  It contains only 2 graph
        ///     elements. Single process reports logical checkpoints.
        ///
        ///     - 2 Checkpoints: 200 to 201
        ///     - checkpointBufferSize = 20
        ///     - refFunGroupStates = {5, 10, 42}
        ///     - refProcesses = {Process1}
        ///
        ///     .. uml:: ../Logical/docs/logical-graph-2.puml
        ///
        /// @endverbatim
        /// @}
        supervision::LogicalSupervisionCfg logicalCfgGraph2(activeFunctionGroupStateIds, refOneProcess);
        logicalCfgGraph2.cfgName_p = "logicalSupMinGraphElements";
        logicalCfgGraph2.checkpointBufferSize = 20;
        logicalSupMinGraphElements_p = std::make_unique<supervision::Logical>(logicalCfgGraph2);

        ara::core::Vector<supervision::Logical::GraphElement> graph2;
        ara::core::Vector<supervision::Logical::GraphElement*> entriesGraph2;
        graph2.emplace_back(*graph2CheckpointInitial_200, false);
        graph2.emplace_back(*graph2CheckpointFinal_201, true);
        graph2.at(0).addValidNextGraphElement(graph2.at(1));

        entriesGraph2.emplace_back(&graph2.at(0));

        logicalSupMinGraphElements_p->addGraph(entriesGraph2, graph2);
        logicalSupMinGraphElements_p->attachObserver(*supervision::s_mockLocal_p);

        /// @page LogicalUTConfig
        /// @{
        /// @verbatim embed:rst:leading-slashes
        /// _`logicalSupMinBuffer`
        ///
        ///     This graph contains single initial checkpoint and single final checkpoint.  It contains only 2 graph
        ///     elements. It contains zero checkpoint buffer size. Single process reports logical checkpoints.
        ///
        ///     - 2 Checkpoints: 300 to 301
        ///     - checkpointBufferSize = 0
        ///     - refFunGroupStates = {5, 10, 42}
        ///     - refProcesses = {Process1}
        ///
        ///     .. uml:: ../Logical/docs/logical-graph-3.puml
        ///
        /// @endverbatim
        /// @}
        supervision::LogicalSupervisionCfg logicalCfgGraph3(activeFunctionGroupStateIds, refOneProcess);
        logicalCfgGraph3.cfgName_p = "logicalSupMinBuffer";
        logicalCfgGraph3.checkpointBufferSize = 0;
        logicalSupMinBuffer_p = std::make_unique<supervision::Logical>(logicalCfgGraph3);

        ara::core::Vector<supervision::Logical::GraphElement> graph3;
        ara::core::Vector<supervision::Logical::GraphElement*> entriesGraph3;
        graph3.emplace_back(*graph3CheckpointInitial_300, false);
        graph3.emplace_back(*graph3CheckpointFinal_301, true);
        graph3.at(0).addValidNextGraphElement(graph3.at(1));

        entriesGraph3.emplace_back(&graph3.at(0));

        logicalSupMinBuffer_p->addGraph(entriesGraph3, graph3);
        logicalSupMinBuffer_p->attachObserver(*supervision::s_mockLocal_p);

        // Corrupted logicalSupMinGraphElements
        supervision::LogicalSupervisionCfg logicalCfg2Corrupted(activeFunctionGroupStateIds, refOneProcess);
        logicalCfg2Corrupted.cfgName_p = "CorruptLogicalSupMinGraphElements";
        logicalCfg2Corrupted.checkpointBufferSize = 30;
        corruptLogicalSupMinGraphElements_p = std::make_unique<LogicalCorruptData>(logicalCfg2Corrupted);

        // Setup Graph
        ara::core::Vector<supervision::Logical::GraphElement> graph2Corrupt;
        ara::core::Vector<supervision::Logical::GraphElement*> entries2Corrupt;
        graph2Corrupt.emplace_back(*graph2CheckpointInitial_200, false);
        graph2Corrupt.emplace_back(*graph2CheckpointFinal_201, true);
        graph2Corrupt.at(0).addValidNextGraphElement(graph2Corrupt.at(1));

        entries2Corrupt.emplace_back(&graph2Corrupt.at(0));

        corruptLogicalSupMinGraphElements_p->addGraph(entries2Corrupt, graph2Corrupt);
        corruptLogicalSupMinGraphElements_p->attachObserver(*supervision::s_mockLocal_p);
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

    void expectProcessActivation(supervision::Logical& f_logical_r, timers::NanoSecondType f_timestampNanoSec)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kActivation});
        expectProcessChange(f_logical_r, ifexm::ProcessState::EProcState::running, 10, f_timestampNanoSec);
    }

    void expectProcessActivation(supervision::Logical& f_logical_r, timers::NanoSecondType f_timestampNanoSec,
                                 ifexm::ProcessState* f_process_p, int16_t f_fgState)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kActivation});
        expectProcessChange(f_logical_r, ifexm::ProcessState::EProcState::running, f_fgState, f_timestampNanoSec,
                            f_process_p);
    }

    void expectProcessDeactivation(supervision::Logical& f_logical_r, timers::NanoSecondType f_timestampNanoSec)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kDeactivation});
        expectProcessChange(f_logical_r, ifexm::ProcessState::EProcState::sigterm, 99, f_timestampNanoSec);
    }

    void expectProcessNoChange(supervision::Logical& f_logical_r, timers::NanoSecondType f_timestampNanoSec)
    {
        expectProcessNoChange(f_logical_r, f_timestampNanoSec, process1_p.get(), 10);
    }

    void expectProcessNoChange(supervision::Logical& f_logical_r, timers::NanoSecondType f_timestampNanoSec,
                               ifexm::ProcessState* f_processState_p, int16_t f_fgState)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kNoChange});
        expectProcessChange(f_logical_r, ifexm::ProcessState::EProcState::running, f_fgState, f_timestampNanoSec,
                            f_processState_p);
    }

    void expectIgnoredProcessChange(supervision::Logical& f_logical_r, ifexm::ProcessState* f_processState_p,
                                    int16_t f_fgState)
    {
        expectProcessChange(f_logical_r, ifexm::ProcessState::EProcState::idle, f_fgState, 0U, f_processState_p);
    }

    void expectIgnoredProcessChange(supervision::Logical& f_logical_r)
    {
        expectProcessChange(f_logical_r, ifexm::ProcessState::EProcState::idle, 0, 0U);
    }

    void expectProcessCrashAndRestart(supervision::Logical& f_logical_r, timers::NanoSecondType f_timestampNanoSec)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kNoChange});
        expectProcessChange(f_logical_r, ifexm::ProcessState::EProcState::off, 99, f_timestampNanoSec);

        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kRecoveredFromCrash});
        expectProcessChange(f_logical_r, ifexm::ProcessState::EProcState::init, 99, f_timestampNanoSec);
    }

    void expectProcessChange(supervision::Logical& f_logical_r, ifexm::ProcessState::EProcState f_state,
                             int16_t f_funGrpId, timers::NanoSecondType f_timestampNanoSec)
    {
        expectProcessChange(f_logical_r, f_state, f_funGrpId, f_timestampNanoSec, process1_p.get());
    }

    void expectProcessChange(supervision::Logical& f_logical_r, ifexm::ProcessState::EProcState f_state,
                             int16_t f_funGrpId, timers::NanoSecondType f_timestampNanoSec,
                             ifexm::ProcessState* f_process_p)
    {
        const auto isRelevant = (f_state == ifexm::ProcessState::EProcState::init) ||
                                (f_state == ifexm::ProcessState::EProcState::running) ||
                                (f_state == ifexm::ProcessState::EProcState::sigterm) ||
                                (f_state == ifexm::ProcessState::EProcState::off);

        EXPECT_CALL(*supervision::s_mockProcessStateTracker_p, isProcessStateRelevant(_))
            .Times(1)
            .WillOnce(Return(isRelevant));
        f_process_p->setFunctionGroupState(f_funGrpId);
        f_process_p->setState(f_state);
        f_process_p->setTimestamp(f_timestampNanoSec);
        f_logical_r.updateData(*f_process_p);
    }

    void reportCheckpoint(ifappl::CheckpointObserver* f_checkpoint_p, const timers::NanoSecondType f_timestampNanoSec,
                          const EData f_data = EData::no_data_loss)
    {
        f_data == EData::data_loss ? f_checkpoint_p->setDataLossEvent(true) : f_checkpoint_p->setDataLossEvent(false);
        f_checkpoint_p->pushData(f_timestampNanoSec);
    }
    void reportCheckpoint(std::unique_ptr<ifappl::CheckpointObserver>& f_checkpoint_r,
                          const timers::NanoSecondType f_timestampNanoSec, const EData f_data = EData::no_data_loss)
    {
        reportCheckpoint(f_checkpoint_r.get(), f_timestampNanoSec, f_data);
    }

    void expectEvaluation(uint16_t f_numUpdateData, EData f_data = EData::no_data_loss)
    {
        if (f_data == EData::data_loss)
        {
            EXPECT_CALL(*supervision::s_mockProcessStateTracker_p, setAllProcessesActive()).Times(1);
        }
        else
        {
            // simulate timesorting buffer
            std::stable_sort(sortedProcessEvents.begin(), sortedProcessEvents.end(), Comparator{});

            Sequence seq1;
            for (auto& sortedProcessEvent : sortedProcessEvents)
            {
                EXPECT_CALL(*supervision::s_mockProcessStateTracker_p, generateProcessChangeEvent(_))
                    .Times(1)
                    .InSequence(seq1)
                    .WillOnce(Return(supervision::ProcessStateTracker::ProcessChangeEvent{sortedProcessEvent.first,
                                                                                          sortedProcessEvent.second}));
            }
        }
        sortedProcessEvents.clear();

        EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(f_numUpdateData);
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

    std::unique_ptr<ifexm::ProcessState> process1_p;
    std::unique_ptr<ifexm::ProcessState> process2_p;
    ara::core::Vector<ifexm::ProcessState*> refOneProcess, refTwoProcesses;
    ara::core::Vector<int16_t> activeFunctionGroupStateIds{5, 10, 42},
        activeFunctionGroupStateIdsBoundary{0, 55, INT16_MAX};
    ara::core::Vector<ifexm::ProcessCfg::ProcessExecutionError> processExecutionErrorsProcess1{0U, 55U, UINT32_MAX};
    ara::core::Vector<ifexm::ProcessCfg::ProcessExecutionError> processExecutionErrorsProcess2{0U, 54U, UINT32_MAX};

    // logicalSupAllGraphFeatures
    std::unique_ptr<ifappl::CheckpointObserver> graph0CheckpointInitial_0;
    std::unique_ptr<ifappl::CheckpointObserver> graph0CheckpointInitial_1;
    std::unique_ptr<ifappl::CheckpointObserver> graph0Checkpoint_2;
    std::unique_ptr<ifappl::CheckpointObserver> graph0Checkpoint_3;
    std::unique_ptr<ifappl::CheckpointObserver> graph0Checkpoint_4;
    std::unique_ptr<ifappl::CheckpointObserver> graph0Checkpoint_5;
    std::unique_ptr<ifappl::CheckpointObserver> graph0Checkpoint_6;
    std::unique_ptr<ifappl::CheckpointObserver> graph0CheckpointFinal_7;
    std::unique_ptr<ifappl::CheckpointObserver> graph0CheckpointFinal_8;

    // logicalSupMaxBufferMinMaxFunGrpState
    std::unique_ptr<ifappl::CheckpointObserver> graph1CheckpointInitial_100;
    std::unique_ptr<ifappl::CheckpointObserver> graph1Checkpoint_101;
    std::unique_ptr<ifappl::CheckpointObserver> graph1Checkpoint_102;
    std::unique_ptr<ifappl::CheckpointObserver> graph1CheckpointFinal_103;

    // logicalSupMinGraphElements
    std::unique_ptr<ifappl::CheckpointObserver> graph2CheckpointInitial_200;
    std::unique_ptr<ifappl::CheckpointObserver> graph2CheckpointFinal_201;

    // logicalSupMinBuffer
    std::unique_ptr<ifappl::CheckpointObserver> graph3CheckpointInitial_300;
    std::unique_ptr<ifappl::CheckpointObserver> graph3CheckpointFinal_301;

    std::unique_ptr<supervision::Logical> logicalSupAllGraphFeatures_p, logicalSupMaxBufferMinMaxFunGrpState_p,
        logicalSupMinGraphElements_p, logicalSupMinBuffer_p;
    std::unique_ptr<LogicalCorruptData> corruptLogicalSupMinGraphElements_p;

    // Process event vector contains pairs of <timestamp, process_change_type>
    ara::core::Vector<std::pair<timers::NanoSecondType, supervision::ProcessStateTracker::EProcessChangeType>>
        sortedProcessEvents;

    test::LogCheck logCheck;
};

// clang-format off
/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ReqBasedTest_ASWS_HM_00296_00273_Activate_Graph_via_Initial`
///
/// Tests:
///     - :need:`ASWS_HM_00296`
///     - :need:`ASWS_HM_00273`
///
/// ========= =========================================== =================== ================== ================================
/// Test Step Input                                       getStatus()         getTimestamp()     getProcessExecutionError()
/// ========= =========================================== =================== ================== ================================
///  Config   | `logicalSupAllGraphFeatures`_
///    1      | 1. Activate Logical Supervision 0 at 10ms | Ok                | activation:10ms, |
///           | 2. Report Graph0Initial_0 at 12ms         | Ok                | checkpoint:12ms  | kDefaultProcessExecutionError
///    2      | 1. Activate Logical Supervision 0 at 14ms | Ok                | activation:14ms, |
///           | 2. Report Graph0Initial_1 at 16ms         | Ok                | checkpoint:16ms  | kDefaultProcessExecutionError
///    3      | 1. Activate Logical Supervision 0 at 18ms | Ok                | activation:18ms, |
///           | 2. Report Graph0Checkpoint_5 at 20ms      | Expired           | checkpoint:20ms  | 54 (for FG state 10, process2)
/// ========= =========================================== =================== ================== ================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Logical_UT, ReqBasedTest_ASWS_HM_00296_00273_Activate_Graph_via_Initial)
{
    // 1
    expectProcessNoChange(*logicalSupAllGraphFeatures_p, 9 * 1000 * 1000, process1_p.get(),
                          10 /*fgState*/);  // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 10 * 1000 * 1000, process2_p.get(),
                            10 /*fgState*/);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (10 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    reportCheckpoint(graph0CheckpointInitial_0, (12 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(13 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (12 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 2
    resetLogical();
    expectProcessNoChange(*logicalSupAllGraphFeatures_p, 13 * 1000 * 1000, process1_p.get(),
                          10 /*fgState*/);  // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 14 * 1000 * 1000, process2_p.get(),
                            10 /*fgState*/);  // Process 2 of 2 gets active

    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(15 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (14 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    reportCheckpoint(graph0CheckpointInitial_1, (16 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(17 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (16 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 3
    resetLogical();
    expectProcessNoChange(*logicalSupAllGraphFeatures_p, 1 * 1000 * 1000, process1_p.get(),
                          10 /*fgState*/);  // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 18 * 1000 * 1000, process2_p.get(),
                            10 /*fgState*/);  // Process 2 of 2 gets active

    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (18 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    reportCheckpoint(graph0Checkpoint_5, (20 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(21 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "no initial checkpoint"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (20 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(), 54);
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ReqBasedTest_TPS_MANI_03510_ASWS_HM_00252_Graph0_TransitionCheck`
///
/// Tests:
///     - :need:`ASWS_HM_00252`
///     - :need:`TPS_MANI_03510`
///
/// ========= ========================================== =================== ==================
/// Test Step Input                                      getStatus()         getTimestamp()
/// ========= ========================================== =================== ==================
///  Config   | `logicalSupAllGraphFeatures`_
///     1     | 1. Activate Logical Supervision 0 at 5ms | Ok                | activation:5ms,
///           | 2. Report Checkpoints in sequence 1:     |                   |
///           |   Graph0Initial_0 at 10ms                |                   |
///           |   Graph0Checkpoint_2 at 11ms             |                   |
///           |   Graph0Checkpoint_3 at 12ms             |                   |
///           |   Graph0Checkpoint_5 at 13ms             |                   |
///           |   Graph0Checkpoint_2 at 14ms             |                   |
///           |   Graph0Checkpoint_3 at 15ms             |                   |
///           |   Graph0Checkpoint_4 at 16ms             |                   |
///           |   Graph0Checkpoint_4 at 17ms             |                   |
///           |   Graph0Checkpoint_6 at 18ms             |                   |
///           |   Graph0Final_7 at 19ms                  | Ok                | checkpoint:19ms
///     2     | 1. Activate Logical Supervision 0 at 5ms | Ok                | activation:5ms,
///           | 2. Report Checkpoints in sequence 2:     |                   |
///           |   Graph0Initial_0 at 10ms                |                   |
///           |   Graph0Checkpoint_2 at 11ms             |                   |
///           |   Graph0Checkpoint_6 at 12ms (Error)     | Expired           | checkpoint:12ms,
///           | 3. Report Checkpoint:                    |                   |
///           |   Graph0Checkpoint_3 at 14ms             | Expired           | checkpoint:12ms
/// ========= ========================================== =================== ==================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, ReqBasedTest_TPS_MANI_03510_ASWS_HM_00252_Graph0_TransitionCheck)
{
    // 1
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (11 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (12 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (13 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (14 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (15 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_4, (16 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_4, (17 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (18 * 1000 * 1000));
    reportCheckpoint(graph0CheckpointFinal_7, (19 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(20 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (19 * 1000 * 1000));

    // 2
    resetLogical();
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (11 * 1000 * 1000));
    // no transition from 2->6
    reportCheckpoint(graph0Checkpoint_6, (12 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(13 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "no transition from checkpoint 2 to 6"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (12 * 1000 * 1000));

    reportCheckpoint(graph0Checkpoint_3, (14 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(15 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (12 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ReqBasedTest_ASWS_HM_00252_Graph1_TransitionCheck`
///
/// Tests:
///     - :need:`ASWS_HM_00252`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029`
///
/// ========= ========================================= =================== =================
/// Test Step Input                                     getStatus()         getTimestamp()
/// ========= ========================================= =================== =================
///  Config   | `logicalSupMaxBufferMinMaxFunGrpState`_
/// for each  | Activate Logical Supervision 1 at 5ms   | Ok
///     1     | Report Checkpoints in sequence:         |
///           |   Graph1Initial_100 at 10ms             |
///           |   Graph1Checkpoint_101 at 11ms          |
///           |   Graph1Checkpoint_102 at 12ms          |                   activation:5ms,
///           |   Graph1Final_103 at 13ms               | Ok                checkpoint:13ms
/// ========= ========================================= =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, ReqBasedTest_ASWS_HM_00252_Graph1_TransitionCheck)
{
    // 1
    expectProcessActivation(*logicalSupMaxBufferMinMaxFunGrpState_p, 5 * 1000 * 1000);  // Process gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupMaxBufferMinMaxFunGrpState_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupMaxBufferMinMaxFunGrpState_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMaxBufferMinMaxFunGrpState_p->getTimestamp(), (5 * 1000 * 1000));

    reportCheckpoint(graph1CheckpointInitial_100, (10 * 1000 * 1000));
    reportCheckpoint(graph1Checkpoint_101, (11 * 1000 * 1000));
    reportCheckpoint(graph1Checkpoint_102, (12 * 1000 * 1000));
    reportCheckpoint(graph1CheckpointFinal_103, (13 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupMaxBufferMinMaxFunGrpState_p->evaluate(14 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupMaxBufferMinMaxFunGrpState_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMaxBufferMinMaxFunGrpState_p->getTimestamp(), (13 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ReqBasedTest_ASWS_HM_00252_Graph2_TransitionCheck`
///
/// Tests:
///     - :need:`ASWS_HM_00252`
///
/// ========= ======================================== =================== =================
/// Test Step Input                                    getStatus()         getTimestamp()
/// ========= ======================================== =================== =================
///  Config   | `logicalSupMinGraphElements`_          |
/// for each  | Activate Logical Supervision 2 at 5ms  | Ok
///     1     | Report Checkpoints in sequence:        |
///           |   Graph2Initial_200 at 10ms            |                   activation:5ms,
///           |   Graph2Final_201 at 11ms              | Ok                checkpoint:11ms
/// ========= ======================================== =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, ReqBasedTest_ASWS_HM_00252_Graph2_TransitionCheck)
{
    // 1
    expectProcessActivation(*logicalSupMinGraphElements_p, 5 * 1000 * 1000);  // Process gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (5 * 1000 * 1000));

    reportCheckpoint(graph2CheckpointInitial_200, (10 * 1000 * 1000));
    reportCheckpoint(graph2CheckpointFinal_201, (11 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (11 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Logical_Process_restart_after_crash_leads_from_expired_to_ok_status`
///
/// Tests:
///     - :need:`ASWS_HM_00252`
///
/// ========= ======================================== =================== =================
/// Test Step Input                                    getStatus()         getTimestamp()
/// ========= ======================================== =================== =================
///  Config   | `logicalSupMinGraphElements`_          |
/// for each  | Activate Logical Supervision 2 at 5ms  | Ok                | activation:5ms
///     1     | Report wrong Checkpoint:               |
///           |   Graph2Final_201 at 10ms              | Expired           | checkpoint:10ms
///     2     | Let process crash and restart at 11ms  | Deactivated -> OK | restart: 11ms
/// ========= ======================================== =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, Logical_Process_restart_after_crash_leads_from_expired_to_ok_status)
{
    // SETUP
    expectProcessActivation(*logicalSupMinGraphElements_p, 5 * 1000 * 1000);  // Process gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (5 * 1000 * 1000));

    // 1
    reportCheckpoint(graph2CheckpointFinal_201, (10 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "no initial checkpoint"}});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (10 * 1000 * 1000));

    // 2
    expectProcessCrashAndRestart(*logicalSupMinGraphElements_p, 11 * 1000 * 1000);
    expectEvaluation(2U);
    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}}, true);
    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (11 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Logical_Process_restart_after_crash_leads_from_ok_to_ok_status`
///
/// Tests:
///     - :need:`ASWS_HM_00252`
///
/// ========= ======================================== ==================== =================
/// Test Step Input                                    getStatus()          getTimestamp()
/// ========= ======================================== ==================== =================
///  Config   | `logicalSupMinGraphElements`_          |
/// for each  | Activate Logical Supervision 2 at 5ms  | Ok
///           |                                        |
///     1     | Let process crash and restart at 7ms   | Deactivated -> OK  | restart: 7ms
/// ========= ======================================== ==================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, Logical_Process_restart_after_crash_leads_from_ok_to_ok_status)
{
    // SETUP
    expectProcessActivation(*logicalSupMinGraphElements_p, 5 * 1000 * 1000);  // Process gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (5 * 1000 * 1000));

    // 1
    expectProcessCrashAndRestart(*logicalSupMinGraphElements_p, 7 * 1000 * 1000);
    expectEvaluation(2U);
    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(8 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}}, true);
    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (7 * 1000 * 1000));
}

// TODO: Clarify if this test is any longer needed
// clang-format off
/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyZeroBuffer_Graph3`
///
/// Tests:
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029`
///
/// ========= ======================================== =================== =================== ===============================
/// Test Step Input                                    getStatus()         getTimestamp()      getProcessExecutionError()
/// ========= ======================================== =================== =================== ===============================
///  Config   | `logicalSupMinBuffer`_                 |                   |                   |
///     1     | Initial state                          | Deactivated       | initial value:0ms | kDefaultProcessExecutionError
///     2     | Activate Logical Supervision 3 at 5ms  | Expired           | data loss:0ms     | kDefaultProcessExecutionError
///     3     | Report Checkpoints in sequence:        |                   |                   |
///           |   Graph3Initial_300 at 10ms            |                   |                   |
///           |   Graph3Final_301 at 11ms              | Expired           | data loss:6ms     | kDefaultProcessExecutionError
/// ========= ======================================== =================== =================== ===============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Logical_UT, VerifyZeroBuffer_Graph3)
{
    // 1
    ASSERT_EQ(logicalSupMinBuffer_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupMinBuffer_p->getTimestamp(), (0 * 1000 * 1000));
    ASSERT_EQ(logicalSupMinBuffer_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 2
    expectProcessActivation(*logicalSupMinBuffer_p, 5 * 1000 * 1000);
    expectEvaluation(1U, EData::data_loss);

    logCheck.capture();
    logicalSupMinBuffer_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"EXPIRED", "data loss"}});

    ASSERT_EQ(logicalSupMinBuffer_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupMinBuffer_p->getTimestamp(), (0 * 1000 * 1000));
    ASSERT_EQ(logicalSupMinBuffer_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 3
    reportCheckpoint(graph3CheckpointInitial_300, (10 * 1000 * 1000), EData::no_data_loss);
    reportCheckpoint(graph3CheckpointFinal_301, (11 * 1000 * 1000), EData::no_data_loss);
    expectEvaluation(0U, EData::data_loss);

    logCheck.capture();
    logicalSupMinBuffer_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupMinBuffer_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupMinBuffer_p->getTimestamp(), (6 * 1000 * 1000));
    ASSERT_EQ(logicalSupMinBuffer_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ReqBasedTest_ASWS_HM_00331_GraphDeactivatedAfterFinal`
///
/// Tests:
///     - :need:`ASWS_HM_00331`
///
/// ========= ======================================== =================== ===================
/// Test Step Input                                    getStatus()         getTimestamp()
/// ========= ======================================== =================== ===================
///  Config   | `logicalSupAllGraphFeatures`_          |                   |
///   Setup   | Activate Logical Supervision 0 at 5ms  | Ok                | activation:5ms
///     1     | Report Checkpoints:                    |                   |
///           |   Graph0Initial_0 at 10ms              |                   |
///           |   Graph0Checkpoint_2 at 11ms           |                   |
///           |   Graph0Checkpoint_3 at 12ms           |                   |
///           |   Graph0Checkpoint_5 at 13ms           |                   |
///           |   Graph0Checkpoint_2 at 14ms           |                   |
///           |   Graph0Checkpoint_3 at 15ms           |                   |
///           |   Graph0Checkpoint_4 at 16ms           |                   |
///           |   Graph0Checkpoint_6 at 17ms           |                   |
///           |   Graph0Final_7 at 18ms                | Ok                | checkpoint:18ms
///     2     | Report Checkpoints:                    |                   |
///           |   Graph0Initial_0 at 19.1ms            | Ok                | checkpoint:19.1ms
///     3     | Report Checkpoints:                    |                   |
///           |   Graph0Checkpoint_2 at 20ms           |                   |
///           |   Graph0Checkpoint_3 at 21ms           |                   |
///           |   Graph0Checkpoint_5 at 22ms           |                   |
///           |   Graph0Checkpoint_2 at 23ms           |                   |
///           |   Graph0Checkpoint_3 at 24ms           |                   |
///           |   Graph0Checkpoint_4 at 25ms           |                   |
///           |   Graph0Checkpoint_6 at 26ms           |                   |
///           |   Graph0Final_8 at 27ms                | Ok                | checkpoint:27ms
///     4     | Report Checkpoints:                    |                   |
///           |   Graph0Checkpoint_2 at 29ms           | Expired           | checkpoint:29ms
/// ========= ======================================== =================== ===================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, ReqBasedTest_ASWS_HM_00331_GraphDeactivatedAfterFinal)
{
    // 1
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (11 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (12 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (13 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (14 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (15 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_4, (16 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (17 * 1000 * 1000));
    reportCheckpoint(graph0CheckpointFinal_7, (18 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (18 * 1000 * 1000));

    // 2
    reportCheckpoint(graph0CheckpointInitial_0, ((19 * 1000 * 1000) + (1000 * 1000)));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate((19 * 1000 * 1000) + (2000 * 1000));
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), ((19 * 1000 * 1000) + (1000 * 1000)));

    // 3
    reportCheckpoint(graph0Checkpoint_2, (20 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (21 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (22 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (23 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (24 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_4, (25 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (26 * 1000 * 1000));
    reportCheckpoint(graph0CheckpointFinal_8, (27 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(28 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (27 * 1000 * 1000));

    // 4
    reportCheckpoint(graph0Checkpoint_2, (29 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(30 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "no initial checkpoint"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (29 * 1000 * 1000));
}

// clang-format off
/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ReqBasedTest_SWS_PHM_00240_00241_00242_00243_Activate_Deactivate_via_Process_start_termination`
///
/// Tests:
///     - :need:`SWS_PHM_00240`
///     - :need:`SWS_PHM_00241`
///     - :need:`SWS_PHM_00242`
///     - :need:`SWS_PHM_00243`
///
/// ========= =================================================== ================= =========== =================== ============
/// Test Step         Description                                 Expected          getStatus() getTimestamp()      Graph active
/// ========= =================================================== ================= =========== =================== ============
///  Config   | `logicalSupAllGraphFeatures`_
///     1     | Construct Logical Supervision class                                 Deactivated                     false
///     2     | Supervised Process[1]   activeFG[0] Initializing                    Deactivated construction:0ms    false
///     3     | Supervised Process[1&2] activeFG[0] Initializing                                                    false
///           | at 5ms                                                              Ok          activation:5ms
///     4     | Supervised Process[1&2] activeFG[0] kRunning                                                        false
///           | at 5.0001ms (Process1) and 5.0002ms (Process2)                      Ok          activation:5ms
///     5     | Supervised Process[1&2] activeFG[1] Initializing                    Ok          activation:5ms      false
///     6     | Supervised Process[1&2] activeFG[0] Terminating                                                     false
///           | at 1000ms
///           | Report checkpoint 0 at 1005ms                     Checkpoints are
///           | Report checkpoint 0 at 1010ms                     Ignored           Deactivated deactivation:1000ms
///     7     | Supervised Process[1&2] activeFG[0] Terminated                      Deactivated deactivation:1000ms false
///     8     | Supervised Process[1&2] activeFG[1] kRunning                                                        false
///           | at 1025ms                                                           Ok          activation:1025ms
///     9     | Supervised Process[1]   activeFG[1] Terminating                                                     false
///           | at 1030ms                                                           Deactivated deactivation:1030ms false
///    10     | Sending Checkpoints at 1035ms                     Data not queried  Deactivated deactivation:1030ms false
/// ========= =================================================== ================= =========== =================== ============
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Logical_UT, ReqBasedTest_SWS_PHM_00240_00241_00242_00243_Activate_Deactivate_via_Process_start_termination)
{
    // 1
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);

    // 2
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 1 of 2 gets active
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(1 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (0 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 3
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 4
    expectProcessNoChange(*logicalSupAllGraphFeatures_p, ((5 * 1000 * 1000) + 100));  // Process 1 reports kRunning
    expectProcessNoChange(*logicalSupAllGraphFeatures_p, ((5 * 1000 * 1000) + 200));  // Process 2 reports kRunning
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 5
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 1 moves to other supervised fg state
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 2 moves to other supervised fg state
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(8 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 6
    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 1000 * 1000 * 1000);  // Process 1 of 2 terminates
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                     // Process 2 of 2 terminates
    reportCheckpoint(graph0CheckpointInitial_0, (1005 * 1000 * 1000), EData::no_data_loss);
    reportCheckpoint(graph0Checkpoint_2, (1010 * 1000 * 1000), EData::no_data_loss);
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(1020 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (1000 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 7
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 1 of 2 is terminated (off)
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 2 of 2 is terminated (off)
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(1022 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (1000 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 8
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 1025 * 1000 * 1000);  // Process 1 of 2 restarted
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                   // Process 2 of 2 restarted
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(1026 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (1025 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 9
    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 1030 * 1000 * 1000);  // Process 1 of 2 terminates
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(1031 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (1030 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 10
    reportCheckpoint(graph0CheckpointInitial_0, (1035 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (1035 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (1035 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (1035 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(1038 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (1030 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyTimeSortingBuffer`
///
/// ========= ==================================================================== =========== ===================
/// Test Step         Description                                                  getStatus() getTimestamp()
/// ========= ==================================================================== =========== ===================
///  Config   | `logicalSupAllGraphFeatures`_
///           | NOTE: Sorting of events can be verified for unsorted checkpoints
///           | and process state events in this test. Sorting within process
///           | state events cannot be verified in UT. This has to be verified in
///           | higher tests. (e.g, component test)
///     1     | Report below unsorted events to trigger invalid transition (3->7):
///           |  deactivation: 20ms
///           |  cp7: 18ms, cp3: 16ms, cp2: 14ms, cp0: 12ms                        Ok,Expired,
///           |  activation: 10ms                                                  Deactivated deactivation:20ms
/// ========= ==================================================================== =========== ===================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyTimeSortingBuffer)
{
    // 1
    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 20 * 1000 * 1000);
    reportCheckpoint(graph0CheckpointFinal_7, (18 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (16 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (14 * 1000 * 1000));
    reportCheckpoint(graph0CheckpointInitial_0, (12 * 1000 * 1000));
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 10 * 1000 * 1000);

    expectEvaluation(3U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(25 * 1000 * 1000);
    logCheck.expectLogs(
        __LINE__,
        {{"INFO", "OK"}, {"WARNING", "EXPIRED", "no transition from checkpoint 3 to 7"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (20 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`StopGraphCheck_Sigterm`
///
/// ========= ======================================== ============================== ===================
/// Test Step Input                                    getStatus()                    getTimestamp()
/// ========= ======================================== ============================== ===================
///  Config   | `logicalSupAllGraphFeatures`_
/// for each  | Activate Logical Supervision 0 at 5ms  | Ok
///     1     | Report:                                |
///           |  Process update data triggers          |
///           |   SigTerm       (12ms)                 |
///           |  Checkpoint update data triggers       |
///           |   Graph0Initial_0     (10ms)           |
///           |   Graph0Checkpoint_2  (11ms)           |
///           |   Graph0Checkpoint_6  (12ms)(Error)    |
///           |   Graph0Checkpoint_3  (12ms)           |                              activation:5ms,
///           | Evaluation                             | Deactivated                  checkpoint:12ms
///     2     | Report:                                |
///           |  Process update data triggers          |
///           |   SigTerm       (13ms)                 |
///           |  Checkpoint update data triggers       |
///           |   Graph0Initial_0     (10ms)           |
///           |   Graph0Checkpoint_2  (11ms)           |
///           |   Graph0Checkpoint_6  (12ms)(Error)    |
///           |   Graph0Checkpoint_3  (12ms)           |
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
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 12 * 1000 * 1000);  // Process 1 of 2 terminates
    // Checkpoints 6 and 3 are ignored as they come after sigterm
    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (11 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (12 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (12 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(13 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (12 * 1000 * 1000));

    // 2
    resetLogical();
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 13 * 1000 * 1000);  // Process 1 of 2 terminates
    // no transition from 2->6
    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (11 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (12 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (12 * 1000 * 1000));
    expectEvaluation(2U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(13 * 1000 * 1000);
    logCheck.expectLogs(__LINE__,
                        {{"WARNING", "EXPIRED", "no transition from checkpoint 2 to 6"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (13 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyResetOfGraphOnDeactivation`
///
/// ========= ===================================================== =========== =================== ============
/// Test Step Input                                                 getStatus() getTimestamp()      Graph active
/// ========= ===================================================== =========== =================== ============
///  Config   `logicalSupAllGraphFeatures`_
///     0     Activate Logical Supervision 0 at 5ms                 Ok          activation:5ms      false
///     1     Report Graph0CheckpointInitial_0 at 10ms              Ok          checkpoint:10ms     true
///     2     Report Graph0Checkpoint_6 at 20ms (invalid trans.)    Expired     checkpoint:10ms     true
///     3     Supervised Process activeFG[0] terminating: 1000ms    Deactivated deactivation:1000ms false
///     4     Supervised Process activeFG[0] initializing: 1010ms   Deactivated activation:1010ms   false
///     5     Report Graph0CheckpointInitial_0 at 1020ms            Ok          checkpoint:1020ms   true
/// ========= ===================================================== =========== =================== ============
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyResetOfGraphOnDeactivation)
{
    // 0
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 1
    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    logicalSupAllGraphFeatures_p->evaluate(11 * 1000 * 1000);

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (10 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), true);

    // 2
    reportCheckpoint(graph0Checkpoint_6, (20 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(21 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "no transition from checkpoint 0 to 6"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (20 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), true);

    // 3
    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 1000 * 1000 * 1000);  // Process 1 of 2 terminates
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                     // Process 2 of 2 terminates
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(1001 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (1000 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 4
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                   // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 1010 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(1010 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (1010 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), false);

    // 5
    reportCheckpoint(graph0CheckpointInitial_0, (1020 * 1000 * 1000));
    logicalSupAllGraphFeatures_p->evaluate(1020 * 1000 * 1000);

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (1020 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->graph_p->isActive(), true);
}

// clang-format off
/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyDataLossEventSharedMemory`
///
/// ========= ==================================== =================== ================= ================================
/// Test Step Input                                getStatus()         getTimestamp()    getProcessExecutionError()
/// ========= ==================================== =================== ================= ================================
///  Config   | `logicalSupAllGraphFeatures`_      |                   |                 |
///     1     | Activate supervision at 5ms,       |                   |                 |
///           | Evaluate at 6ms                    | Ok                | activation:5ms  | kDefaultProcessExecutionError
///     2     | Report CheckpointInitial_1 at 0ms  |                   |                 |
///           | with data loss,                    |                   |                 |
///           | Evaluate at 7ms                    | Expired           | data_loss:6ms   | kDefaultProcessExecutionError
///     3     | Report CheckpointInitial_1 at 8ms  |                   |                 |
///           | with data loss                     |                   |                 |
///           | Evaluate at 9ms                    | Expired           | data_loss:8ms   | kDefaultProcessExecutionError
///     4     | Report CheckpointInitial_1 at 10ms |                   |                 |
///           | Report Checkpoint_2 at 11ms        |                   |                 |
///           | Evaluate at 12ms                   | Expired           | data_loss:8ms   | kDefaultProcessExecutionError
/// ========= ==================================== =================== ================= ================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Logical_UT, VerifyDataLossEventSharedMemory)
{
    // 1
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 2
    reportCheckpoint(graph0CheckpointInitial_1, (0), EData::data_loss);
    expectEvaluation(1U, EData::data_loss);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (6 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 3
    reportCheckpoint(graph0CheckpointInitial_1, (8 * 1000 * 1000), EData::data_loss);
    expectEvaluation(0U, EData::data_loss);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(9 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (8 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 4
    reportCheckpoint(graph0CheckpointInitial_1, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (11 * 1000 * 1000));
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (8 * 1000 * 1000));
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyDataLossEventHistoryOverflow`
///
/// Tests:
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029`
///
/// ========= ========================================== =================== =================
/// Test Step Input                                      getStatus()         getTimestamp()
/// ========= ========================================== =================== =================
///  Config   | `logicalSupAllGraphFeatures`_            |
///     1     | 1. Activate Logical Supervision 0 at 5ms |
///           |    Evaluate at 6ms                       | Ok                activation:5ms,
///           | 2. Report 21 checkpoints at 10ms         |
///           |    (data loss due to buffer)             |
///           |    Evaluate at 11ms                      | Expired           data_loss:6ms
///     2     | 1. Activate Logical Supervision 0 at 5ms |
///           |    Evaluate at 6ms                       | Ok                activation:5ms,
///           | 2. Report 20 checkpoints at 10ms         |
///           |    Report sigterm at 11ms                |
///           |    (data loss due to buffer)             |
///           |    Evaluate at 12ms                      | Expired           data_loss:6ms
///     3     | 1. Activate Logical Supervision 0 at 5ms |
///           |    Evaluate at 6ms                       | Ok                activation:5ms,
///           | 2. Report 19 checkpoints at 10ms         |
///           |    Report sigterm at 11ms                |
///           |    Report initialization at 11ms         |
///           |    (data loss due to buffer)             |
///           |    Evaluate at 12ms                      | Expired           data_loss:6ms
/// ========= ========================================== =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyDataLossEventHistoryOverflow)
{
    // 1
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    expectEvaluation(1U, EData::data_loss);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (6 * 1000 * 1000));

    // 2
    resetLogical();
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    // Process deactivation happens when time sorted buffer is completely full.
    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 11 * 1000 * 1000);  // Process 1 of 2 terminates
    expectEvaluation(1U, EData::data_loss);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (6 * 1000 * 1000));

    // 3
    resetLogical();
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (10 * 1000 * 1000));
    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 11 * 1000 * 1000);  // Process 1 of 2 terminates
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 11 * 1000 * 1000);    // Process 1 of 2 restarts
    expectEvaluation(1U, EData::data_loss);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (6 * 1000 * 1000));
}

// clang-format off
/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyDataCorruptionDeactivatedToExpired`
///
/// ========= ================================================== ================ =================== ===============================
/// Test Step Input                                              getStatus()      getTimestamp()      getProcessExecutionError()
/// ========= ================================================== ================ =================== ===============================
///   Setup   | Corrupted `logicalSupMinGraphElements`_          |                |                   |
///     1     | Activate Logical Supervision at 5ms              |                |                   |
///           | Deactivate Logical Supervision at 10ms           |                |                   |
///           | Evaluate at 15ms                                 | Deactivated    | deactivation:10ms | kDefaultProcessExecutionError
///     2     | Force data corruption of logicalStatus           |                |                   |
///           | Report CheckpointInitial_200 at 20ms             |                |                   |
///           | Evaluate at 25ms                                 | Expired        | data_loss:15ms    | kDefaultProcessExecutionError
/// ========= ================================================== ================ =================== ===============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Logical_UT, VerifyDataCorruptionDeactivatedToExpired)
{
    // 1
    expectProcessActivation(*corruptLogicalSupMinGraphElements_p, 5 * 1000 * 1000);
    expectProcessDeactivation(*corruptLogicalSupMinGraphElements_p, 10 * 1000 * 1000);
    expectEvaluation(2U);

    logCheck.capture();
    corruptLogicalSupMinGraphElements_p->evaluate(15 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getTimestamp(), (10 * 1000 * 1000));
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 2
    corruptLogicalSupMinGraphElements_p->forceStatus(42);
    reportCheckpoint(graph2CheckpointInitial_200, (20 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    corruptLogicalSupMinGraphElements_p->evaluate(25 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getTimestamp(), (15 * 1000 * 1000));
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getProcessExecutionError(),
              ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

// clang-format off
/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyDataCorruptionOkToExpired`
///
/// ========= ================================================== ================ ================= ===============================
/// Test Step Input                                              getStatus()      getTimestamp()    getProcessExecutionError()
/// ========= ================================================== ================ ================= ===============================
///   Setup   | Corrupted `logicalSupMinGraphElements`_          |                |                 |
///     1     | Activate Logical Supervision at 5ms              |                |                 |
///           | Evaluate at 15ms                                 | Ok             | activation:5ms  |
///     2     | Force data corruption of logicalStatus           |                |                 |
///           | Report CheckpointInitial_200 at 20ms             |                |                 |
///           | Evaluate at 25ms                                 | Expired        | data_loss:15ms  | kDefaultProcessExecutionError
/// ========= ================================================== ================ ================= ===============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Logical_UT, VerifyDataCorruptionOkToExpired)
{
    // 1
    expectProcessActivation(*corruptLogicalSupMinGraphElements_p, 5 * 1000 * 1000);
    expectEvaluation(1U);

    logCheck.capture();
    corruptLogicalSupMinGraphElements_p->evaluate(15 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getTimestamp(), (5 * 1000 * 1000));

    // 2
    corruptLogicalSupMinGraphElements_p->forceStatus(42);
    reportCheckpoint(graph2CheckpointInitial_200, (20 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    corruptLogicalSupMinGraphElements_p->evaluate(25 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getTimestamp(), (15 * 1000 * 1000));
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getProcessExecutionError(),
              (ifexm::ProcessCfg::kDefaultProcessExecutionError));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyDataCorruptionExpiredToExpired`
///
/// ========= ================================================== ================ ===================
/// Test Step Input                                              getStatus()      getTimestamp()
/// ========= ================================================== ================ ===================
///   Setup   | Corrupted `logicalSupMinGraphElements`_          |                |
///     1     | Activate Logical Supervision at 5ms              |                |
///           | Report CheckpointFinal_201 (invalid) at 10ms     |                |
///           | Evaluate at 15ms                                 | Expired        | checkpoint:10ms
///     2     | Force data corruption of logicalStatus           |                |
///           | Report CheckpointInitial_200 at 20ms             |                |
///           | Evaluate at 25ms                                 | Expired        | data_loss:15ms
/// ========= ================================================== ================ ===================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyDataCorruptionExpiredToExpired)
{
    // 1
    expectProcessActivation(*corruptLogicalSupMinGraphElements_p, 5 * 1000 * 1000);
    reportCheckpoint(graph2CheckpointFinal_201, (10 * 1000 * 1000));
    expectEvaluation(2U);

    logCheck.capture();
    corruptLogicalSupMinGraphElements_p->evaluate(15 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED"}});

    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getTimestamp(), (10 * 1000 * 1000));

    // 2
    corruptLogicalSupMinGraphElements_p->forceStatus(42);
    reportCheckpoint(graph2CheckpointInitial_200, (20 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    corruptLogicalSupMinGraphElements_p->evaluate(25 * 1000 * 1000);
    // Warning is expected again due to data corruption.
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(corruptLogicalSupMinGraphElements_p->getTimestamp(), (15 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyEvaluateWithoutGraph`
///
/// ========= ================================================== =========== =================
/// Test Step Input                                              getStatus() getTimestamp()
/// ========= ================================================== =========== =================
///   Setup   Construct Logical Supervision without graph
///     1     Activate Logical Supervision at 5ms                Ok          activation:5ms
///     2     Report Checkpoint at 10ms                          Expired     checkpoint:10ms
///     3     Deactivate Logical Supervision at 50ms             Deactivated deactivation:50ms
/// ========= ================================================== =========== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyEvaluateWithoutGraph)
{
    // Setup
    std::unique_ptr<ifappl::CheckpointObserver> checkpoint{
        std::make_unique<ifappl::CheckpointObserver>("Checkpoint", 0, process1_p.get())};
    supervision::LogicalSupervisionCfg config(activeFunctionGroupStateIds, refTwoProcesses);
    config.cfgName_p = "LogicalSupervisionWithoutGraph";
    config.checkpointBufferSize = 5;
    supervision::Logical logicalSupervisionWithoutGraph(config);
    checkpoint->attachObserver(logicalSupervisionWithoutGraph);
    logicalSupervisionWithoutGraph.attachObserver(*supervision::s_mockLocal_p);

    // 1
    expectIgnoredProcessChange(logicalSupervisionWithoutGraph);                // Process 1 of 2 gets active
    expectProcessActivation(logicalSupervisionWithoutGraph, 5 * 1000 * 1000);  // Process 2 of 2 gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupervisionWithoutGraph.evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupervisionWithoutGraph.getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupervisionWithoutGraph.getTimestamp(), (5 * 1000 * 1000));

    // 2
    reportCheckpoint(checkpoint, (10 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupervisionWithoutGraph.evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "no initial checkpoint"}});

    ASSERT_EQ(logicalSupervisionWithoutGraph.getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupervisionWithoutGraph.getTimestamp(), (10 * 1000 * 1000));

    // 3
    expectProcessDeactivation(logicalSupervisionWithoutGraph, 50 * 1000 * 1000);  // Process 1 of 2 terminates
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupervisionWithoutGraph.evaluate(50 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupervisionWithoutGraph.getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupervisionWithoutGraph.getTimestamp(), (50 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyNoOperation_InAllStates`
///
/// ========= ======================================== =================== ===================
/// Test Step Input                                    getStatus()         getTimestamp()
/// ========= ======================================== =================== ===================
///  Config   | `logicalSupMinGraphElements`_          |                   |
///     1     | 1. No process or checkpoint update:    |                   |
///           |   evaluate(10ms)                       | Deactivated       | initial value:0ms
///           | 2. No process or checkpoint update:    |                   |
///           |   evaluate(20ms)                       | Deactivated       | initial value:0ms
///     2     | 1. Activate process at 25ms:           |                   |
///           |   evaluate(30ms)                       | Ok                | activation:25ms
///           | 2. No process or checkpoint update:    |                   |
///           |   evaluate(40ms)                       | Ok                | activation:25ms
///     3     | 1. Report invalid transition at 45ms:  |                   |
///           |   evaluate(50ms)                       | Expired           | checkpoint:45ms
///           | 2. No process or checkpoint update:    |                   |
///           |   evaluate(60ms)                       | Expired           | checkpoint:45ms
/// ========= ======================================== =================== ===================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, VerifyNoOperation_InAllStates)
{
    // 1
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (0 * 1000 * 1000));

    expectEvaluation(0U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(20 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (0 * 1000 * 1000));

    // 2
    expectProcessActivation(*logicalSupMinGraphElements_p, 25 * 1000 * 1000);  // Process gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(30 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (25 * 1000 * 1000));

    expectEvaluation(0U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(40 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (25 * 1000 * 1000));

    // 3
    reportCheckpoint(graph2CheckpointFinal_201, (45 * 1000 * 1000));
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(50 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "no initial checkpoint"}});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (45 * 1000 * 1000));

    expectEvaluation(0U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(60 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (45 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`EvaluationCycle_Spawn_and_Terminate`
///
/// ========= ==================================================== ====================== =================
/// Test Step Input                                                getStatus()            getTimestamp()
/// ========= ==================================================== ====================== =================
///  Config   | `logicalSupAllGraphFeatures`_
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
///           |   Graph0Initial_0       10ms                       |
///           |   Graph0Checkpoint_2    11ms                       |
///           |   Graph0Checkpoint_3    12ms                       |
///           |   Graph0Checkpoint_5    13ms                       |
///           |   Graph0Checkpoint_2    14ms                       |
///           |   Graph0Checkpoint_3    15ms                       |
///           |   Graph0Checkpoint_4    16ms                       |
///           |   Graph0Checkpoint_6    17ms                       |
///           |   Graph0Checkpoint_6    18ms (Error)               |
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
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active (init)
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active (init)

    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 1 of 2 reports kRunning
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 2 of 2 reports kRunning

    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 19 * 1000 * 1000);  // Process 1 of 2 terminates
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                   // Process 2 of 2 terminates

    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 1 of 2 terminated (off)
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 2 of 2 terminated (off)

    // no transition from 6->6
    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (11 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (12 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (13 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (14 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (15 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_4, (16 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (17 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (18 * 1000 * 1000));
    expectEvaluation(3U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(
        __LINE__,
        {{"INFO", "OK"}, {"WARNING", "EXPIRED", "no transition from checkpoint 6 to 6"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (19 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`EvaluationCycle_Terminate_and_Spawn`
///
/// ========= ==================================================== ====================== =================
/// Test Step Input                                                getStatus()            getTimestamp()
/// ========= ==================================================== ====================== =================
///  Config   | `logicalSupAllGraphFeatures`_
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
///           |   Graph0Initial_0       10ms                       |
///           |   Graph0Checkpoint_2    11ms                       |
///           |   Graph0Checkpoint_3    12ms                       |
///           |   Graph0Checkpoint_5    13ms                       |
///           |   Graph0Checkpoint_2    14ms                       |
///           |   Graph0Checkpoint_3    15ms                       |
///           |   Graph0Checkpoint_4    16ms                       |
///           |   Graph0Checkpoint_6    17ms                       |
///           |   Graph0Checkpoint_6    18ms (Error)               |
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
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active (init)
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 2 of 2 gets active (init)
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (5 * 1000 * 1000));

    // 1
    expectProcessDeactivation(*logicalSupAllGraphFeatures_p, 5 * 1000 * 1000);  // Process 1 of 2 terminates
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                  // Process 2 of 2 terminates

    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 2 of 2 terminated (off)
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 2 of 2 terminated (off)

    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);                // Process 1 of 2 gets active (init)
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 8 * 1000 * 1000);  // Process 2 of 2 gets active (init)

    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 1 of 2 reports kRunning
    expectIgnoredProcessChange(*logicalSupAllGraphFeatures_p);  // Process 2 of 2 reports kRunning

    // no transition from 6->6
    reportCheckpoint(graph0CheckpointInitial_0, (10 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (11 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (12 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_5, (13 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_2, (14 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_3, (15 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_4, (16 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (17 * 1000 * 1000));
    reportCheckpoint(graph0Checkpoint_6, (18 * 1000 * 1000));
    expectEvaluation(3U);

    logCheck.capture();
    logicalSupAllGraphFeatures_p->evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(
        __LINE__,
        {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}, {"WARNING", "EXPIRED", "no transition from checkpoint 6 to 6"}});

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getTimestamp(), (18 * 1000 * 1000));
}

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CheckSyncTimestampBoundary_Graph2_Evaluation`
///
/// ========= ======================================== =================== =================
/// Test Step Input                                    getStatus()         getTimestamp()
/// ========= ======================================== =================== =================
///  Config   | `logicalSupMinGraphElements`_
///     1     | evaluate(0)                            | Deactivated       initial value:0ms
///     2     | Activate Logical Supervision 2 at 5ms, |
///           | evaluate(UINT64_MAX)                   | Ok                activation:5ms
/// ========= ======================================== =================== =================
///
/// @endverbatim
/// @}
TEST_F(Logical_UT, CheckSyncTimestampBoundary_Graph2_Evaluation)
{
    // 1
    expectEvaluation(0U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(0);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::deactivated);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (0 * 1000 * 1000));

    // 2
    expectProcessActivation(*logicalSupMinGraphElements_p, 5 * 1000 * 1000);  // Process gets active
    expectEvaluation(1U);

    logCheck.capture();
    logicalSupMinGraphElements_p->evaluate(UINT64_MAX);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(logicalSupMinGraphElements_p->getStatus(), supervision::Logical::EStatus::ok);
    ASSERT_EQ(logicalSupMinGraphElements_p->getTimestamp(), (5 * 1000 * 1000));
}

class Logical_UT_Parameterized
    : public ::testing::WithParamInterface<
          std::tuple<int16_t, ifexm::ProcessCfg::ProcessExecutionError, ifexm::ProcessCfg::ProcessExecutionError>>,
      public Logical_UT
{
};

INSTANTIATE_TEST_SUITE_P(VerifyProcessExecutionError, Logical_UT_Parameterized,
                         testing::Values(std::make_tuple(5 /*fgState*/, 0 /*processExecutionError Process1 */,
                                                         0 /*processExecutionError Process2*/),
                                         std::make_tuple(10 /*fgState*/, 55 /*processExecutionError Process1*/,
                                                         54 /*processExecutionError Process2*/),
                                         std::make_tuple(42 /*fgState*/, UINT32_MAX /*processExecutionError Process1*/,
                                                         UINT32_MAX /*processExecutionError Process2*/)),
                         [](const ::testing::TestParamInfo<Logical_UT_Parameterized::ParamType>& info) {
                             std::string name = "fgState_";
                             name += std::to_string(std::get<0>(info.param));
                             name += "_processExecutionError_" + std::to_string(std::get<1>(info.param));
                             return name;
                         });

/// @page LogicalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyProcessExecutionErrorPerFgStatePerProcess`
///
/// ========= =============================================== ==========================================
/// Test Step Input                                           Expected Result
/// ========= =============================================== ==========================================
///  Config   | `logicalSupAllGraphFeatures`_                 |
///     1     | Activate Process1 and Process2                |
///     2     | Report valid initial checkpoint               | Logical Supervision in status OK
///     3     | Report invalid checkpoint                     | Logical Supervision in status Expired
///           |                                               | ProcessExecutionError is set (see below)
///           |                                               |
/// Test Runs | 1. Processes started in FG state = 5          |
///           |    - Invalid checkpoint reported by process1  | ProcessExecutionError = 0
///           |    - Invalid checkpoint reported by process2  | ProcessExecutionError = 0
///           |                                               |
///           | 2. Processes started in FG state = 10         |
///           |    - Invalid checkpoint reported by process1  | ProcessExecutionError = 55
///           |    - Invalid checkpoint reported by process2  | ProcessExecutionError = 54
///           |                                               |
///           | 3. Processes started in FG state = 42         |
///           |    - Invalid checkpoint reported by process1  | ProcessExecutionError = UINT32_MAX
///           |    - Invalid checkpoint reported by process2  | ProcessExecutionError = UINT32_MAX
///           |                                               |
/// ========= =============================================== ==========================================
///
/// @endverbatim
/// @}
TEST_P(Logical_UT_Parameterized, VerifyProcessExecutionErrorPerFgStatePerProcess)
{
    const int16_t fgState = {std::get<0>(GetParam())};
    const ifexm::ProcessCfg::ProcessExecutionError expectedProcessExecutionError_Process1 = {std::get<1>(GetParam())};
    const ifexm::ProcessCfg::ProcessExecutionError expectedProcessExecutionError_Process2 = {std::get<2>(GetParam())};

    // 1
    expectProcessNoChange(*logicalSupAllGraphFeatures_p, 9 * 1000 * 1000, process1_p.get(),
                          fgState);  // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 10 * 1000 * 1000, process2_p.get(),
                            fgState);  // Process 2 of 2 gets active
    // 2: Initial checkpoint reported by process1
    reportCheckpoint(graph0CheckpointInitial_0, (12 * 1000 * 1000));
    expectEvaluation(1U);

    logicalSupAllGraphFeatures_p->evaluate(12 * 1000 * 1000);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);

    // 3. Report wrong checkpoint by process1
    reportCheckpoint(graph0CheckpointFinal_8, (14 * 1000 * 1000));
    expectEvaluation(1U);
    logicalSupAllGraphFeatures_p->evaluate(17 * 1000 * 1000);

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(), expectedProcessExecutionError_Process1);

    resetLogical();

    // 1
    expectProcessNoChange(*logicalSupAllGraphFeatures_p, 9 * 1000 * 1000, process1_p.get(),
                          fgState);  // Process 1 of 2 gets active
    expectProcessActivation(*logicalSupAllGraphFeatures_p, 10 * 1000 * 1000, process2_p.get(),
                            fgState);  // Process 2 of 2 gets active
    // 2: Initial checkpoint reported by process1
    reportCheckpoint(graph0CheckpointInitial_0, (12 * 1000 * 1000));
    expectEvaluation(1U);

    logicalSupAllGraphFeatures_p->evaluate(12 * 1000 * 1000);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::ok);

    // 3. Report wrong checkpoint by process2
    reportCheckpoint(graph0CheckpointFinal_7, (14 * 1000 * 1000));
    expectEvaluation(1U);
    logicalSupAllGraphFeatures_p->evaluate(17 * 1000 * 1000);

    ASSERT_EQ(logicalSupAllGraphFeatures_p->getStatus(), supervision::Logical::EStatus::expired);
    ASSERT_EQ(logicalSupAllGraphFeatures_p->getProcessExecutionError(), expectedProcessExecutionError_Process2);
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();

    delete supervision::s_mockLocal_p;
    delete supervision::s_mockProcessStateTracker_p;

    return testResult;
}
