//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <unistd.h>

#include <csignal>
#include <iostream>
#include <vector>

#include "MockNotification.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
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
// clang-format off
/// @brief Supervision Component Test
///
/// @page SupervisionCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Supervision_SCT
///      :id: TS_CT_SUPERVISION
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_SUPERVISION,
///          PUB_ARA_PHM_SUPERVISEDENTITY,
///          DD_DATA_LOSS_EVENT,
///          DD_HEAL_CP_SUPERVISION,
///          DD_SUPERVISION_EVALUATION
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_fault_inj,
///         no_test_TPS_MANI_01280,
///         test_TPS_MANI_03513,
///         test_TPS_MANI_03633,
///         no_test_SWS_SAF_PHM_SUPERVISION_OF_NON_SELF_TERMINATING_PROCESS_00039,
///         no_test_SWS_SAF_PHM_SUPERVISION_OF_SELF_TERMINATING_PROCESS_00040,
///         test_SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041,
///         test_SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027,
///         test_SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028,
///         test_SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029,
///         test_SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030,
///         no_test_SWS_SAF_GLOBAL_SUPERVISION_TRANSITION_00001,
///         test_SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031,
///         no_test_ASWS_HM_00460,
///         no_test_ASWS_HM_00098,
///         no_test_ASWS_HM_00083,
///         no_test_ASWS_HM_00271,
///         no_test_ASWS_HM_00295,
///         no_test_ASWS_HM_00252,
///         no_test_ASWS_HM_00297,
///         no_test_SWS_PHM_00100,
///         no_test_SWS_PHM_01229,
///         no_test_SWS_PHM_00244,
///         no_test_SWS_PHM_00201,
///         no_test_SWS_PHM_00219
///
///      **Test Scope**
///
///          This component test is focusing on Supervision component.
///          The evaluation of Supervisions is tested
///
///          - :ref:`seq-supervisions-process-update`.
///          - :ref:`seq-supervisions-checkpoint-update`.
///          - :ref:`seq-icheckpointsupervision-evaluate`.
///          - :ref:`seq-local-evaluate`.
///          - :ref:`seq-global-evaluate`.
///
///      **Test Design**
///
///      The following software components are used without modifications:
///
///          - Common
///          - Interface Application
///          - Interface Execution Management
///          - Logging
///          - Supervision
///          - Timers
///
///      The following software components are mocked:
///
///          - Recovery
///
///      Interface Application and Interface Execution Management classes for distributing information are
///      directly used. The components won't read data from the actual interfaces.    
///
///      **Test Method Rationales**
///
///      The configuration variants (equivalence classes, boundary values) are tested in details in the corresponding supervision unit tests and binary tests.
///      Therefore not repeated on component test level.
///
///        +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///        | Functionality                    | Test Method     | Details                                     | Configuration reference                                                                   |
///        +==================================+=================+=============================================+===========================================================================================+
///        | Update Process Data              | Equivalence,    | | - Read Process Data                       | |                                                                                         |
///        |                                  | Fault Injection,| |   - min values                            | | `ActivationViaFunctionGroup`_ , `CheckpointUpdateBoundaries`_ (timestamp boundary)      |
///        |                                  | Interface,      | |   - mid values                            | | `ActivationViaFunctionGroup`_                                                           |
///        |                                  | Boundary        | |   - max values                            | | `ActivationViaFunctionGroup`_ , `CheckpointUpdateBoundaries`_ (timestamp boundary)      |
///        |                                  |                 | | - Error: History Buffer Overflow          | | `HistoryBufferOverflowProcessUpdates`_                                                  |
///        +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///        | Update Checkpoint Data           | Equivalence,    | | - Read Checkpoint Data                    | |                                                                                         |
///        |                                  | Fault Injection,| |   - min values (time: 1ns)                | | `CheckpointUpdateBoundaries`_                                                           |
///        |                                  | Interface,      | |   - mid values                            | | `HealingCheckpointSupervisions`_                                                        |
///        |                                  | Boundary        | |   - max values (time: UINT64_MAX-1ns)     | | `CheckpointUpdateBoundaries`_                                                           |
///        |                                  |                 | | - Error: Data Loss                        | | `DataLossCheckpoint`_                                                                   |
///        |                                  |                 | | - Error: History Buffer Overflow          | | `IgnoresProcessDeactivation_IfHistoryBufferOverflown`_                                  |
///        +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///        | Evaluate ICheckpointSupervisions | Equivalence,    | | - Push state changes to Local:            | |                                                                                         |
///        |                                  | Fault Injection,| |   - Ok                                    | | `ActivationViaFunctionGroup`_                                                           |
///        |                                  | Interface       | |   - Failed (only Alive)                   | | `ForwardStateFailed`_                                                                   |
///        |                                  |                 | |   - Expired                               | | `TimeSortedElementarySupervisionEvents`_                                                |
///        |                                  |                 | |   - Deactivated                           | | `ActivationViaFunctionGroup`_                                                           |
///        |                                  |                 | | - Error: Data Loss                        | | `DataLossCheckpoint`_                                                                   |
///        |                                  |                 | | - Error: Clock error (time:0,UINT64_MAX)  | | `ClockError`_ , `DataLossEventClock`_                                                   |
///        +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///        | Evaluate Local Supervision       | Equivalence,    | | - Push state changes to Global:           | |                                                                                         |
///        |                                  | Fault Injection,| |   - Ok                                    | | `ActivationViaFunctionGroup`_                                                           |
///        |                                  | Interface       | |   - Failed                                | | `ForwardStateFailed`_                                                                   |
///        |                                  |                 | |   - Expired                               | | `TimeSortedElementarySupervisionEvents`_                                                |
///        |                                  |                 | |   - Deactivated                           | | `ActivationViaFunctionGroup`_                                                           |
///        |                                  |                 | | - Error: Data Loss                        | | `DataLossCheckpoint`_                                                                   |
///        +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///        | Evaluate Global Supervision      | Equivalence,    | | - Send Notification (state Stopped)       | |                                                                                         |
///        |                                  | Fault Injection,| |   - no notification                       | | `NotificationBoundaries`_                                                               |
///        |                                  | Interface,      | |   - 1 notification                        | |                                                                                         |
///        |                                  | Boundary        | |     - min, mid and max values             | | `NotificationBoundaries`_                                                               |
///        |                                  |                 | |   - Multiple notifications                | |                                                                                         |
///        |                                  |                 | |     - min, mid and max values             | | `NotificationBoundaries`_                                                               |
///        |                                  |                 | | - Switch expired supervision tolerance    | | `GlobalSupervisionUpdatesExpirationTime`_                                               |
///        |                                  |                 | | - Send ProcessExecutionError              | |                                                                                         |
///        |                                  |                 | |     - Values (0, 1, UINT32_MAX)           | | `NotificationBoundaries`_                                                               |
///        |                                  |                 | |         - Coming from Alive               | | `NotificationBoundaries`_                                                               |
///        |                                  |                 | |         - Coming from Deadline            | | `NotificationBoundaries`_                                                               |
///        |                                  |                 | |         - Coming from Logical             | | `NotificationBoundaries`_                                                               |
///        |                                  |                 | | - Error: Data Loss                        | | `DataLossCheckpoint`_                                                                   |
///        |                                  |                 | | - Error: Clock error (time:0,UINT64_MAX)  | | `ClockError`_                                                                           |
///        +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///
///      If applicable requirement based testing is documented within the individual test cases.
///      For the following requirements the component test is not applicable as it misses further context such as reporting processes, full configuration context:
///
///          - :need:`TPS_MANI_01280`
///          - :need:`SWS_SAF_PHM_SUPERVISION_OF_NON_SELF_TERMINATING_PROCESS_00039`
///          - :need:`SWS_SAF_PHM_SUPERVISION_OF_SELF_TERMINATING_PROCESS_00040`
///          - :need:`ASWS_HM_00460`
///          - :need:`ASWS_HM_00098`
///          - :need:`ASWS_HM_00083`
///          - :need:`ASWS_HM_00271`
///          - :need:`ASWS_HM_00295`
///          - :need:`ASWS_HM_00252`
///          - :need:`ASWS_HM_00297`
///          - :need:`SWS_PHM_00100`
///          - :need:`SWS_PHM_01229`
///          - :need:`SWS_PHM_00244`
///          - :need:`SWS_PHM_00201`
///          - :need:`SWS_PHM_00219`
///
///      Interface based testing:
///
///        +----------------------------------+-------------------------------------------------+
///        | Interface                        | Test details                                    |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Interface Application | Interface CheckpointObserver class used to      |
///        |                                  | simulate report checkpoint by application.      |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Interface EXM         | Interface ProcessState class used to            |
///        |                                  | simulate report process updates by EXM.         |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Common                | Indirectly used in all test cases               |
///        |                                  | | - Forward data (Observer, Observable)         |
///        |                                  | | - Time sorting (TimeSortingBuffer)            |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Logging               | Indirectly proven by binary tests, as they set  |
///        |                                  | log expectations (positive and/or negative).    |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Supervision           | Provided interface classes used to verify       |
///        |                                  | component behavior                              |
///        |                                  | (Alive, Deadline, Logical, Local, Global)       |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Recovery              | Mocked to verify recovery handler invocation.   |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Timers                | Indirectly used in all test cases               |
///        +----------------------------------+-------------------------------------------------+
///        | Component: PhmLib                | Enum values (Local-, Global Supervision Status) |
///        +----------------------------------+-------------------------------------------------+
///
///      Additional test cases:
///
///      - Test cases based upon design decisions:
///         - :need:`DD_DATA_LOSS_EVENT`
///            - `HistoryBufferOverflowProcessUpdates`_
///            - `DataLossCheckpoint`_
///            - `IgnoresProcessDeactivation_IfHistoryBufferOverflown`_
///            - `DataLossEventClock`_
///         - :need:`DD_HEAL_CP_SUPERVISION`
///            - `HealingCheckpointSupervisions`_
///         - :need:`DD_SUPERVISION_EVALUATION`
///            - `EvaluationTrigger`_
///      - Verify time sorting behavior:
///         - `TimeSortedElementaryUpdateEvents_VerifyMultipleProcessesActivation`_
///         - `TimeSortedElementaryUpdateEvents_VerifyActivationDeactivation`_
///      - Class integration checks for process crash handling and recovery:
///         - `VerifyResetOfSupervisionsAfterProcessHasBeenRecoveredFromCrash`_
///         - `VerifySupervisionSwitchesToDeactivatedIfACrashedProcessRecoversAndAnotherIsDeactivatedAtTheSameTimestamp`_
///         - `VerifySupervisionSwitchesToDeactivatedIfACrashedProcessRecoversAndAnotherIsAlreadyDeactivated`_
///         - `VerifySupervisionSwitchesToOkIfACrashedProcessRecoversAndInThisTimespanAnotherProcessGetsTraditionallyRestarted`_
///
///      **Test Configurations**
///
///      .. doxygenpage:: SupervisionCompTestConfig
///         :project: Platform_Health_Management
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisionCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
class Supervision_SCT : public ::testing::Test
{
public:
    Supervision_SCT()
    {
    }
    void SetUp() override
    {
        // start_config_common
        const ara::core::Vector<int16_t> allConfiguredFgStates{0, 5, 42, INT16_MAX, 70};
        refProcessExecutionErrors = {0, 1, UINT32_MAX, 55, 2};

        refFunctionGroupStateIds =
            ara::core::Vector<int16_t>(allConfiguredFgStates.begin(), allConfiguredFgStates.end() - 1);
        refFunctionGroupStateIdsDegraded = {allConfiguredFgStates.back()};

        ifexm::ProcessCfg processCfg1;
        processCfg1.processShortName = "Process1";
        processCfg1.processId = 1;
        processCfg1.configuredFunctionGroupStates = refFunctionGroupStateIds;
        processCfg1.processExecutionErrors = refProcessExecutionErrors;
        processState1_p = std::make_unique<ifexm::ProcessState>(processCfg1);

        ifexm::ProcessCfg processCfg2;
        processCfg2.processShortName = "Process2";
        processCfg2.processId = 2;
        processCfg2.configuredFunctionGroupStates = refFunctionGroupStateIds;
        processCfg2.processExecutionErrors = refProcessExecutionErrors;
        processState2_p = std::make_unique<ifexm::ProcessState>(processCfg2);

        refSingleProcess.push_back(processState1_p.get());
        refTwoProcesses.push_back(processState1_p.get());
        refTwoProcesses.push_back(processState2_p.get());

        aliveCheckpoint_p = std::make_unique<ifappl::CheckpointObserver>("aliveCheckpoint", 0, refSingleProcess.back());
        deadlineSource_p = std::make_unique<ifappl::CheckpointObserver>("deadlineSource", 1, refSingleProcess.back());
        deadlineTarget_p = std::make_unique<ifappl::CheckpointObserver>("deadlineTarget", 2, refSingleProcess.back());
        deadlineTarget_process2_p =
            std::make_unique<ifappl::CheckpointObserver>("deadlineTarget", 2, refTwoProcesses.back());
        logicalInitial_p = std::make_unique<ifappl::CheckpointObserver>("Initial_0", 0, refSingleProcess.back());
        logicalCheckpoint_p = std::make_unique<ifappl::CheckpointObserver>("Checkpoint_1", 1, refSingleProcess.back());
        logicalFinal_p = std::make_unique<ifappl::CheckpointObserver>("Final_2", 2, refSingleProcess.back());
        // end_config_common

        // start_config_alive
        supervision::AliveSupervisionCfg aliveConfig(*aliveCheckpoint_p, refFunctionGroupStateIds, refSingleProcess);
        aliveConfig.aliveReferenceCycle = 15U * 1000U * 1000U;  // 15ms
        aliveConfig.cfgName_p = "Alive_Supervision";
        aliveConfig.failedCyclesTolerance = 0;
        aliveConfig.minAliveIndications = 1;
        aliveConfig.maxAliveIndications = 3;
        aliveConfig.isMinCheckDisabled = false;
        aliveConfig.isMaxCheckDisabled = false;
        aliveConfig.checkpointBufferSize = kAliveBufferSize;
        aliveConfig_p = std::make_unique<supervision::AliveSupervisionCfg>(aliveConfig);
        aliveSupervision_p = std::make_unique<supervision::Alive>(aliveConfig);

        supervision::AliveSupervisionCfg aliveConfigDegraded(*aliveCheckpoint_p, refFunctionGroupStateIdsDegraded,
                                                             refSingleProcess);
        aliveConfigDegraded.aliveReferenceCycle = 15U * 1000U * 1000U;  // 15ms
        aliveConfigDegraded.cfgName_p = "Alive_Supervision_Degraded";
        aliveConfigDegraded.failedCyclesTolerance = 1;
        aliveConfigDegraded.minAliveIndications = 1;
        aliveConfigDegraded.maxAliveIndications = 2;
        aliveConfigDegraded.isMinCheckDisabled = false;
        aliveConfigDegraded.isMaxCheckDisabled = false;
        aliveConfigDegraded.checkpointBufferSize = kAliveBufferSize;
        aliveConfig_degraded_p = std::make_unique<supervision::AliveSupervisionCfg>(aliveConfigDegraded);
        aliveSupervision_degraded_p = std::make_unique<supervision::Alive>(aliveConfigDegraded);
        // end_config_alive

        // start_config_deadline
        supervision::DeadlineSupervisionCfg deadlineConfig(*deadlineSource_p, *deadlineTarget_p,
                                                           refFunctionGroupStateIds, refSingleProcess);
        deadlineConfig.cfgName_p = "Deadline_Supervision";
        deadlineConfig.checkpointBufferSize = 20;
        deadlineConfig.maxDeadline = 10 * 1000U * 1000U;  // 10ms
        deadlineConfig.minDeadline = 4 * 1000U * 1000U;   // 4ms
        deadlineConfig.isMinCheckDisabled = false;
        deadlineConfig.isMaxCheckDisabled = false;
        deadlineConfig.checkpointBufferSize = kDeadlineBufferSize;
        deadlineSupervision_p = std::make_unique<supervision::Deadline>(deadlineConfig);

        supervision::DeadlineSupervisionCfg deadlineConfig2(*deadlineSource_p, *deadlineTarget_process2_p,
                                                            refFunctionGroupStateIds, refTwoProcesses);
        deadlineConfig2.cfgName_p = "Deadline_Supervision_2";
        deadlineConfig2.checkpointBufferSize = 20;
        deadlineConfig2.maxDeadline = 10 * 1000U * 1000U;  // 10ms
        deadlineConfig2.minDeadline = 4 * 1000U * 1000U;   // 4ms
        deadlineConfig2.isMinCheckDisabled = false;
        deadlineConfig2.isMaxCheckDisabled = false;
        deadlineConfig2.checkpointBufferSize = kDeadlineBufferSize;
        deadlineSupervision2_p = std::make_unique<supervision::Deadline>(deadlineConfig2);

        supervision::DeadlineSupervisionCfg deadlineConfigDegraded(*deadlineSource_p, *deadlineTarget_p,
                                                                   refFunctionGroupStateIdsDegraded, refSingleProcess);
        deadlineConfigDegraded.cfgName_p = "Deadline_Supervision_Degraded";
        deadlineConfigDegraded.checkpointBufferSize = 20;
        deadlineConfigDegraded.maxDeadline = 8 * 1000U * 1000U;  // 8ms
        deadlineConfigDegraded.minDeadline = 4 * 1000U * 1000U;  // 4ms
        deadlineConfigDegraded.isMinCheckDisabled = false;
        deadlineConfigDegraded.isMaxCheckDisabled = false;
        deadlineConfigDegraded.checkpointBufferSize = kDeadlineBufferSize;
        deadlineSupervision_degraded_p = std::make_unique<supervision::Deadline>(deadlineConfigDegraded);
        // end_config_deadline

        // start_config_logical
        ara::core::Vector<supervision::Logical::GraphElement> graph;
        ara::core::Vector<supervision::Logical::GraphElement*> entries;
        graph.emplace_back(*logicalInitial_p, false);
        graph.emplace_back(*logicalCheckpoint_p, false);
        graph.emplace_back(*logicalFinal_p, true);
        graph.at(0).addValidNextGraphElement(graph.at(1));
        graph.at(1).addValidNextGraphElement(graph.at(2));
        entries.push_back(&graph.at(0));
        supervision::LogicalSupervisionCfg logicalCfg(refFunctionGroupStateIds, refSingleProcess);
        logicalCfg.cfgName_p = "Logical_Supervision";
        logicalCfg.checkpointBufferSize = kLogicalBufferSize;
        logicalSupervision_p = std::make_unique<supervision::Logical>(logicalCfg);
        logicalSupervision_p->addGraph(entries, graph);
        // end_config_logical

        // start_config_local
        supervision::LocalSupervisionCfg localConfig;
        localConfig.cfgName_p = "Local_Supervision";
        localConfig.checkpointEventBufferSize = 50;
        localSupervision_p = std::make_unique<supervision::Local>(localConfig);

        aliveSupervision_p->attachObserver(*localSupervision_p);
        aliveSupervision_degraded_p->attachObserver(*localSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*aliveSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*aliveSupervision_degraded_p);

        deadlineSupervision_p->attachObserver(*localSupervision_p);
        deadlineSupervision2_p->attachObserver(*localSupervision_p);
        deadlineSupervision_degraded_p->attachObserver(*localSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*deadlineSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*deadlineSupervision2_p);
        localSupervision_p->registerCheckpointSupervision(*deadlineSupervision_degraded_p);

        logicalSupervision_p->attachObserver(*localSupervision_p);
        localSupervision_p->registerCheckpointSupervision(*logicalSupervision_p);
        // end_config_local

        // start_config_global
        auto mergedFgStates = refFunctionGroupStateIds;
        mergedFgStates.insert(mergedFgStates.end(), refFunctionGroupStateIdsDegraded.begin(),
                              refFunctionGroupStateIdsDegraded.end());
        ara::core::Vector<timers::NanoSecondType> tolerances{100 * 1000 * 1000 /*FGS 0*/, 0 /*FGS 5*/,
                                                             100 * 1000 * 1000 /*FGS 42*/,
                                                             60 * 1000 * 1000 * 1000UL /*FGS INT16_MAX*/, 0 /*FGS 70*/};

        supervision::GlobalSupervisionCfg globalConfig(mergedFgStates, tolerances);
        globalConfig.cfgName_p = "Global_Supervision";
        globalConfig.localEventBufferSize = kGlobalBufferSize;
        globalSupervision_p = std::make_unique<supervision::Global>(globalConfig);
        localSupervision_p->attachObserver(*globalSupervision_p);
        globalSupervision_p->registerLocalSupervision(*localSupervision_p);
        globalSupervision_p->registerRecoveryNotification(*recovery::s_mockNotification_p);

        supervision::GlobalSupervisionCfg globalConfig2(mergedFgStates, tolerances);
        globalConfig2.cfgName_p = "Global_Supervision_2";
        globalConfig2.localEventBufferSize = kGlobalBufferSize;
        globalSupervision2_p = std::make_unique<supervision::Global>(globalConfig2);
        localSupervision_p->attachObserver(*globalSupervision2_p);
        globalSupervision2_p->registerLocalSupervision(*localSupervision_p);
        // end_config_global
    }

    ifexm::ProcessCfg::ProcessExecutionError getExpectedProcessExecutionError(int16_t fgState)
    {
        const auto it = std::find(refFunctionGroupStateIds.begin(), refFunctionGroupStateIds.end(), fgState);
        if (it == refFunctionGroupStateIds.end())
        {
            return 0U;
        }
        const auto index = std::distance(refFunctionGroupStateIds.begin(), it);
        return refProcessExecutionErrors.at(index);
    }

    /// @page SupervisionCompTestConfig
    /// @{
    /// @verbatim embed:rst:leading-slashes
    ///
    ///     Process, Checkpoints and common ModeDependency configuration:
    ///
    ///     .. literalinclude:: ../supervision/Supervision_SCT.cpp
    ///        :language: cpp
    ///        :start-after: start_config_common
    ///        :end-before: end_config_common
    ///
    ///     Alive Supervision
    ///
    ///     .. literalinclude:: ../supervision/Supervision_SCT.cpp
    ///        :language: cpp
    ///        :start-after: start_config_alive
    ///        :end-before: end_config_alive
    ///
    ///     Deadline Supervision
    ///
    ///     .. literalinclude:: ../supervision/Supervision_SCT.cpp
    ///        :language: cpp
    ///        :start-after: start_config_deadline
    ///        :end-before: end_config_deadline
    ///
    ///     Logical Supervision
    ///
    ///     .. literalinclude:: ../supervision/Supervision_SCT.cpp
    ///        :language: cpp
    ///        :start-after: start_config_logical
    ///        :end-before: end_config_logical
    ///
    ///     Logical Supervision
    ///
    ///     .. uml::
    ///
    ///        object Initial_0 {
    ///            ID 0
    ///        }
    ///        object Checkpoint_1 {
    ///            ID 1
    ///        }
    ///        object Final_2 {
    ///            ID 2
    ///        }
    ///        Initial_0 --> Checkpoint_1
    ///        Checkpoint_1 --> Final_2
    ///
    ///     .. literalinclude:: ../supervision/Supervision_SCT.cpp
    ///        :language: cpp
    ///        :start-after: start_config_logical
    ///        :end-before: end_config_logical
    ///
    ///     Local Supervision
    ///
    ///     .. literalinclude:: ../supervision/Supervision_SCT.cpp
    ///        :language: cpp
    ///        :start-after: start_config_local
    ///        :end-before: end_config_local
    ///
    ///     Global Supervision
    ///
    ///     .. literalinclude:: ../supervision/Supervision_SCT.cpp
    ///        :language: cpp
    ///        :start-after: start_config_global
    ///        :end-before: end_config_global
    ///
    /// @endverbatim
    /// @}

    void TearDown() override
    {
        EXPECT_TRUE(::testing::Mock::VerifyAndClearExpectations(bosch::vrte::saf::recovery::s_mockNotification_p));
    }
    ~Supervision_SCT()
    {
    }

    static constexpr std::uint16_t kAliveBufferSize = 50;
    static constexpr std::uint16_t kDeadlineBufferSize = 20;
    static constexpr std::uint16_t kLogicalBufferSize = 20;
    static constexpr std::uint16_t kGlobalBufferSize = 50;

    timers::NanoSecondType monotonicClock;

    std::unique_ptr<ifappl::CheckpointObserver> aliveCheckpoint_p;
    std::unique_ptr<ifappl::CheckpointObserver> deadlineSource_p;
    std::unique_ptr<ifappl::CheckpointObserver> deadlineTarget_p;
    std::unique_ptr<ifappl::CheckpointObserver> deadlineTarget_process2_p;
    std::unique_ptr<ifappl::CheckpointObserver> logicalInitial_p;
    std::unique_ptr<ifappl::CheckpointObserver> logicalCheckpoint_p;
    std::unique_ptr<ifappl::CheckpointObserver> logicalFinal_p;

    ara::core::Vector<int16_t> refFunctionGroupStateIds, refFunctionGroupStateIdsDegraded;
    ara::core::Vector<ifexm::ProcessCfg::ProcessExecutionError> refProcessExecutionErrors;

    std::unique_ptr<ifexm::ProcessState> processState1_p, processState2_p;
    ara::core::Vector<ifexm::ProcessState*> refSingleProcess, refTwoProcesses;

    std::unique_ptr<supervision::AliveSupervisionCfg> aliveConfig_p, aliveConfig_degraded_p;
    std::unique_ptr<supervision::Alive> aliveSupervision_p, aliveSupervision_degraded_p;
    std::unique_ptr<supervision::Deadline> deadlineSupervision_p, deadlineSupervision2_p,
        deadlineSupervision_degraded_p;
    std::unique_ptr<supervision::Logical> logicalSupervision_p;
    std::unique_ptr<supervision::Local> localSupervision_p;
    std::unique_ptr<supervision::Global> globalSupervision_p, globalSupervision2_p;

    enum EStatus
    {
        ok,
        failed,
        expired,
        deactivated
    };

    void checkStatus(EStatus f_status, std::vector<supervision::ICheckpointSupervision*> f_supervisions,
                     std::vector<supervision::Local*> f_locals, std::vector<supervision::Global*> f_globals)
    {
        supervision::ICheckpointSupervision::EStatus elementaryStatus;
        ara::phm::LocalSupervisionStatus localStatus;
        ara::phm::GlobalSupervisionStatus globalStatus;

        switch (f_status)
        {
            case EStatus::ok:
                elementaryStatus = supervision::ICheckpointSupervision::EStatus::ok;
                localStatus = ara::phm::LocalSupervisionStatus::kOK;
                globalStatus = ara::phm::GlobalSupervisionStatus::kOK;
                break;
            case EStatus::failed:
                elementaryStatus = supervision::ICheckpointSupervision::EStatus::failed;
                localStatus = ara::phm::LocalSupervisionStatus::kFailed;
                globalStatus = ara::phm::GlobalSupervisionStatus::kFailed;
                break;
            case EStatus::expired:
                elementaryStatus = supervision::ICheckpointSupervision::EStatus::expired;
                localStatus = ara::phm::LocalSupervisionStatus::kExpired;
                globalStatus = ara::phm::GlobalSupervisionStatus::kExpired;
                break;
            case EStatus::deactivated:
                elementaryStatus = supervision::ICheckpointSupervision::EStatus::deactivated;
                localStatus = ara::phm::LocalSupervisionStatus::kDeactivated;
                globalStatus = ara::phm::GlobalSupervisionStatus::kDeactivated;
                break;
            default:
                break;
        }
        for (auto& supervision : f_supervisions)
        {
            ASSERT_EQ(supervision->getStatus(), elementaryStatus);
        }
        for (auto& local : f_locals)
        {
            ASSERT_EQ(local->getStatus(), localStatus);
        }
        for (auto& global : f_globals)
        {
            ASSERT_EQ(global->getStatus(), globalStatus);
        }
    }

    void setProcessInfo(ifexm::ProcessState& f_process_r, ifexm::ProcessState::EProcState f_state, int16_t f_funGrp,
                        timers::NanoSecondType f_timestamp)
    {
        f_process_r.setState(f_state);
        f_process_r.setFunctionGroupState(f_funGrp);
        f_process_r.setTimestamp(f_timestamp);
    }

    void triggerProcessUpdates(ifexm::ProcessState& f_process_r,
                               std::vector<supervision::ICheckpointSupervision*> f_supervisions,
                               std::vector<supervision::Global*> f_globals)
    {
        for (auto& supervision : f_supervisions)
        {
            supervision->updateData(f_process_r);
        }
        for (auto& global : f_globals)
        {
            global->updateData(f_process_r);
        }
    }

    void triggerEvaluation(timers::NanoSecondType f_nanoSec,
                           std::vector<supervision::ICheckpointSupervision*> f_supervisions,
                           std::vector<supervision::Local*> f_locals, std::vector<supervision::Global*> f_globals)
    {
        for (auto& supervision : f_supervisions)
        {
            supervision->evaluate(f_nanoSec);
        }
        for (auto& local : f_locals)
        {
            local->evaluate(f_nanoSec);
        }
        for (auto& global : f_globals)
        {
            global->evaluate(f_nanoSec);
        }
    }
};

class Supervision_SCT_StandardSetInDeactivated : public Supervision_SCT
{
public:
    Supervision_SCT_StandardSetInDeactivated() : Supervision_SCT()
    {
    }

    void SetUp() override
    {
        Supervision_SCT::SetUp();
        // Assign default set of Supervisions
        elementary.push_back(aliveSupervision_p.get());
        elementary.push_back(deadlineSupervision_p.get());
        elementary.push_back(logicalSupervision_p.get());
        locals.push_back(localSupervision_p.get());
        globals.push_back(globalSupervision_p.get());

        // Activate Default set of Supervisions
        checkStatus(EStatus::deactivated, elementary, locals, globals);
    }

    std::vector<supervision::ICheckpointSupervision*> elementary{};
    std::vector<supervision::Local*> locals{};
    std::vector<supervision::Global*> globals{};
};

class Supervision_SCT_StandardSetInOK : public Supervision_SCT_StandardSetInDeactivated
{
public:
    Supervision_SCT_StandardSetInOK() : Supervision_SCT_StandardSetInDeactivated()
    {
    }

    void SetUp() override
    {
        Supervision_SCT_StandardSetInDeactivated::SetUp();
        // Activate Default set of Supervisions
        monotonicClock = (10 * 1000 * 1000);  // 10ms
        setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 0, monotonicClock);
        triggerProcessUpdates(*processState1_p, elementary, globals);
        triggerEvaluation(monotonicClock, elementary, locals, globals);
        checkStatus(EStatus::ok, elementary, locals, globals);
    }
};

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ActivationViaFunctionGroup`
///
/// Tests:
///     - :need:`TPS_MANI_03513`
///     - :need:`TPS_MANI_03633`
///
/// ========= ======================================================================== ================================
/// Test Step Description                                                              Expected Result
/// ========= ======================================================================== ================================
///   Setup   | Check Supervision status after construction                            | Alive Status: Deactivated
///           |                                                                        | Deadline Status: Deactivated
///           |                                                                        | Logical Status: Deactivated
///           |                                                                        | Local Status: Deactivated
///           |                                                                        | Global Status: Deactivated
///    RUN    | For each of the following sets run the test 1-3:                       |
///           |    - FGS: 0, Process: idle => Expect status: Deactivated               |
///           |    - FGS: 0, Process: starting => Expect status: Deactivated           |
///           |    - FGS: 0, Process: init => Expect status: OK (except Alive)         |
///           |    - FGS: 0, Process: running => Expect status: OK                     |
///           |    - FGS: 42, Process: running => Expect status: OK                    |
///           |    - FGS: 99, Process: running => Expect status: Deactivated           |
///           |    - FGS: INT16_MAX, Process: idle => Expect status: Deactivated       |
///           |    - FGS: INT16_MAX, Process: starting => Expect status: Deactivated   |
///           |    - FGS: INT16_MAX, Process: init => Expect status: OK (except Alive) |
///           |    - FGS: INT16_MAX, Process: running => Expect status: OK             |
///     1     | Send FunctionGroupState (FGS) and Process state to Supervisions        | Alive Status: (see RUN)
///           |                                                                        | Deadline Status: (see RUN)
///           |                                                                        | Logical Status: (see RUN)
///           |                                                                        | Local Status: (see RUN)
///           |                                                                        | Global Status: (see RUN)
///     2     | Send FunctionGroupState (FGS) with Process state sigterm               | Alive Status: Deactivated
///           |                                                                        | Deadline Status: Deactivated
///           |                                                                        | Logical Status: Deactivated
///           |                                                                        | Local Status: Deactivated
///           |                                                                        | Global Status: Deactivated
///     3     | Send FunctionGroupState (FGS) with Process state off                   | Alive Status: Deactivated
///           |                                                                        | Deadline Status: Deactivated
///           |                                                                        | Logical Status: Deactivated
///           |                                                                        | Local Status: Deactivated
///           |                                                                        | Global Status: Deactivated
/// ========= ======================================================================== ================================
///
/// @endverbatim
/// @}

class Supervision_SCT_StandardSetInDeactivated_paramFG
    : public ::testing::WithParamInterface<
          std::tuple<int16_t, ifexm::ProcessState::EProcState, Supervision_SCT::EStatus>>,
      public Supervision_SCT_StandardSetInDeactivated
{
};

INSTANTIATE_TEST_SUITE_P(
    ProcessUpdateBoundaries, Supervision_SCT_StandardSetInDeactivated_paramFG,
    testing::Values(
        std::make_tuple(0, ifexm::ProcessState::EProcState::idle, Supervision_SCT::EStatus::deactivated),
        std::make_tuple(0, ifexm::ProcessState::EProcState::starting, Supervision_SCT::EStatus::deactivated),
        std::make_tuple(0, ifexm::ProcessState::EProcState::init, Supervision_SCT::EStatus::ok),
        std::make_tuple(0, ifexm::ProcessState::EProcState::running, Supervision_SCT::EStatus::ok),
        std::make_tuple(42, ifexm::ProcessState::EProcState::running, Supervision_SCT::EStatus::ok),
        std::make_tuple(99, ifexm::ProcessState::EProcState::running, Supervision_SCT::EStatus::deactivated),
        std::make_tuple(INT16_MAX, ifexm::ProcessState::EProcState::idle, Supervision_SCT::EStatus::deactivated),
        std::make_tuple(INT16_MAX, ifexm::ProcessState::EProcState::starting, Supervision_SCT::EStatus::deactivated),
        std::make_tuple(INT16_MAX, ifexm::ProcessState::EProcState::init, Supervision_SCT::EStatus::ok),
        std::make_tuple(INT16_MAX, ifexm::ProcessState::EProcState::running, Supervision_SCT::EStatus::ok)),
    [](const ::testing::TestParamInfo<Supervision_SCT_StandardSetInDeactivated_paramFG::ParamType>& info)
    {
        std::string name = std::to_string(std::get<0>(info.param));
        name += "_";
        name += std::to_string(static_cast<int>(std::get<1>(info.param)));
        return name;
    });

TEST_P(Supervision_SCT_StandardSetInDeactivated_paramFG, ActivationViaFunctionGroup)
{
    int16_t functionGroup{std::get<0>(GetParam())};
    ifexm::ProcessState::EProcState state{std::get<1>(GetParam())};
    Supervision_SCT::EStatus expectedStatus{std::get<2>(GetParam())};

    // 1
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    setProcessInfo(*processState1_p, state, functionGroup, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);

    monotonicClock += 1;
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    if (state == ifexm::ProcessState::EProcState::init)
    {
        // Only Deadline and Logical Supervision are activated
        checkStatus(expectedStatus, {deadlineSupervision_p.get(), logicalSupervision_p.get()}, locals, globals);
        ASSERT_EQ(aliveSupervision_p->getStatus(), supervision::ICheckpointSupervision::EStatus::deactivated);
    }
    else
    {
        checkStatus(expectedStatus, elementary, locals, globals);
    }

    // 2
    monotonicClock = (20 * 1000 * 1000);  // 20ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, functionGroup, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary, locals, globals);

    // 3
    monotonicClock = (30 * 1000 * 1000);  // 30ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::off, functionGroup, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ForwardStateFailed`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///   Setup   | Activate Supervisions                                           | All in status: OK
///           |    - Alive_Supervision_Degraded                                 |
///           |    - Local_Supervision                                          |
///           |    - Global_Supervision                                         |
///     1     | Trigger Supervision evaluation (timestamp: + alive cycle)       | All in status: Failed
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(Supervision_SCT_StandardSetInDeactivated, ForwardStateFailed)
{
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    elementary.insert(elementary.end(), aliveSupervision_degraded_p.get());
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 70, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::ok, {aliveSupervision_degraded_p.get()}, locals, globals);

    monotonicClock += aliveConfig_degraded_p->aliveReferenceCycle;
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::failed, {aliveSupervision_degraded_p.get()}, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CheckpointUpdateBoundaries`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///   Setup   | Activate Supervisions (FGS: 0, timestamp: 1ns)                  | All in status: OK
///           |    - Alive_Supervision                                          |
///           |    - Deadline_Supervision                                       |
///           |    - Logical_Supervision                                        |
///           |    - Local_Supervision                                          |
///           |    - Global_Supervision                                         |
///     1     | Report checkpoint data with timestamp: 1ns                      |
///           |    - Alive: Too many checkpoints                                |
///           |    - Deadline: 2x Source                                        |
///           |    - Logical: 2x Initial                                        |
///           | Trigger Supervision evaluation (timestamp: 1ns + alive cycle)   | All in status: Expired
///     2     | Deactivate Supervisions (timestamp: 1ns + alive cycle)          | All in status: Deactivated
///     3     | Activate Supervisions (FGS: 0, timestamp: UINT64_MAX-alive cy.) | All in status: OK
///     4     | Report checkpoint data with timestamp: UINT64_MAX-1 ns          | All in status: Expired
///           |    - Alive: Too many checkpoints                                |
///           |    - Deadline: 2x Source                                        |
///           |    - Logical: 2x Initial                                        |
///           | Trigger Supervision evaluation                                  |
///     5     | Deactivate Supervisions (timestamp:UINT64_MAX-1)                | All in status: Deactivated
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(Supervision_SCT_StandardSetInDeactivated, CheckpointUpdateBoundaries)
{
    timers::NanoSecondType aliveReferenceCycle{aliveConfig_p->aliveReferenceCycle};
    uint32_t tooManyIndications{aliveConfig_p->maxAliveIndications + 1};

    monotonicClock = 1;
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 1
    // Alive
    for (uint32_t i = 0; i < tooManyIndications; i++)
    {
        aliveCheckpoint_p->pushData(monotonicClock);
    }
    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    deadlineSource_p->pushData(monotonicClock);
    // Logical
    logicalInitial_p->pushData(monotonicClock);
    logicalInitial_p->pushData(monotonicClock);
    monotonicClock += aliveReferenceCycle;
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);

    // 2
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary, locals, globals);

    // 3
    monotonicClock = UINT64_MAX - aliveReferenceCycle - 1;
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 4
    monotonicClock = UINT64_MAX - 1;
    // Alive
    for (uint32_t i = 0; i < tooManyIndications; i++)
    {
        aliveCheckpoint_p->pushData(monotonicClock);
    }
    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    deadlineSource_p->pushData(monotonicClock);
    // Logical
    logicalInitial_p->pushData(monotonicClock);
    logicalInitial_p->pushData(monotonicClock);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);

    // 5
    monotonicClock = UINT64_MAX - 1;
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`DataLossCheckpoint`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///   Setup   | Activate Supervisions                                           | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     1     | Report valid checkpoint data for checkpoint based Supervisions  | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     2     | Report data loss to checkpoint based Supervisions               | Alive Status: Expired
///           |                                                                 | Deadline Status: Expired
///           |                                                                 | Logical Status: Expired
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Stopped
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT_StandardSetInOK, DataLossCheckpoint)
{
    // 1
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
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 2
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
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);

    monotonicClock = (129 * 1000 * 1000);  // 129 (first data loss event 29ms, expired tolerance 100ms)
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, {});
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`HistoryBufferOverflowProcessUpdates`
///
/// Tests:
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///   Setup   | Activate Supervisions                                           | All in status: OK
///           |    - Alive_Supervision                                          |
///           |    - Deadline_Supervision                                       |
///           |    - Logical_Supervision                                        |
///           |    - Local_Supervision                                          |
///           |    - Global_Supervision                                         |
///     1     | Report process updates to cause history buffer overflow         |
///           |    - Note Alive Supervision only pushes running, sigterm        |
///           |      off status changes into buffer.                            |
///           | Trigger Supervision evaluation                                  | All in status: Expired
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(Supervision_SCT_StandardSetInOK, HistoryBufferOverflowProcessUpdates)
{
    int bufferSize = std::max({kAliveBufferSize, kLogicalBufferSize, kDeadlineBufferSize, kGlobalBufferSize});
    // 1 update consists of 4 process state changes
    // Alive supervision will only push 3 of these in the buffer (running, sigterm and off)
    int numUpdatesOverflow = bufferSize / 3 + 1;
    for (int i = 0; i < numUpdatesOverflow; i++)
    {
        setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 0, monotonicClock);
        triggerProcessUpdates(*processState1_p, elementary, globals);
        setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 0, monotonicClock);
        triggerProcessUpdates(*processState1_p, elementary, globals);
        setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 0, monotonicClock);
        triggerProcessUpdates(*processState1_p, elementary, globals);
        setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::off, 0, monotonicClock);
        triggerProcessUpdates(*processState1_p, elementary, globals);
    }
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    EXPECT_EQ(aliveSupervision_p->getStatus(), supervision::ICheckpointSupervision::EStatus::expired);
    EXPECT_EQ(deadlineSupervision_p->getStatus(), supervision::ICheckpointSupervision::EStatus::expired);
    EXPECT_EQ(logicalSupervision_p->getStatus(), supervision::ICheckpointSupervision::EStatus::expired);
    checkStatus(EStatus::expired, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`IgnoresProcessDeactivation_IfHistoryBufferOverflown`
///
/// Tests:
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030`
///     - :need:`SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///   Setup   | Activate Supervisions                                           | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     1     | Report as many checkpoints to cause history buffer overflow     |
///           | for alive, deadline and logical supervision                     |
///           |                                                                 |
///           |                                                                 |
///           |                                                                 |
///     2     | Report process sigterm event, while buffers are overflown       |
///           |                                                                 |
///           |                                                                 |
///           |                                                                 |
///     3     | Evaluate supervisions                                           | Deactivation was ignored:
///           |                                                                 | Alive Status: Expired
///           |                                                                 | Deadline Status: Expired
///           |                                                                 | Logical Status: Expired
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Expired
///     4     | Report process sigterm event again                              | Deactivation is processed:
///           | and evaluate supervisions again                                 | Alive Status: Deactivated
///           |                                                                 | Deadline Status: Deactivated
///           |                                                                 | Logical Status: Deactivated
///           |                                                                 | Local Status: Deactivated
///           |                                                                 | Global Status: Deactivated
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(Supervision_SCT_StandardSetInOK, IgnoresProcessDeactivation_IfHistoryBufferOverflown)
{
    // 1
    // Make sure history buffer is overflown for all supervisions
    int overflowBufferSize = std::max(std::max(kAliveBufferSize, kLogicalBufferSize), kDeadlineBufferSize) + 1;
    for (int i = 0; i < overflowBufferSize; i++)
    {
        ++monotonicClock;
        aliveCheckpoint_p->pushData(monotonicClock);
        deadlineSource_p->pushData(monotonicClock);
        logicalCheckpoint_p->pushData(monotonicClock);
    }

    // 2
    // Process deactivation received when history buffer is already overflown
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);

    // 3
    // Deactivation event is not handled, process state stays running
    monotonicClock += 1;
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);

    // 4
    // Only a second process deactivation, after buffer overflow was healed, will be considered
    // by supervisions
    monotonicClock += 1;
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`DataLossEventClock`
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
///           | (Checkpoint with timestamp: 0ns)                                | Deadline Status: Expired
///           |                                                                 | Logical (no dependency to clock)
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Expired
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, DataLossEventClock)
{
    std::vector<supervision::ICheckpointSupervision*> elementary{};
    elementary.push_back(aliveSupervision_p.get());
    elementary.push_back(deadlineSupervision_p.get());
    std::vector<supervision::Local*> locals{};
    locals.push_back(localSupervision_p.get());
    std::vector<supervision::Global*> globals{};
    globals.push_back(globalSupervision_p.get());

    // 1
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 2.
    // Alive
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (12 * 1000 * 1000);  // 12ms
    aliveCheckpoint_p->pushData(0);       // error = 0ms
    monotonicClock = (15 * 1000 * 1000);  // 15ms

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    deadlineTarget_p->pushData(0);        // error = 0ms
    monotonicClock = (30 * 1000 * 1000);  // 30ms

    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ClockError`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///     1     | Activate Supervisions                                           | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     2     | Report checkpoint to trigger clock evaluation                   |
///           |    - Deadline Source checkpoint                                 |
///           |    - Logical valid graph (only to prove no clock dependency)    |
///     3     | Trigger Supervision evaluation with:                            | Alive Status: Expired
///           |    Fault Injection: clock error                                 | Deadline Status: Expired
///           |    Monotonic clock = 0                                          | Logical OK (no clock dependency)
///           |    (In this case evaluate call will be done with UINT64_MAX)    | Local Status: Expired
///           |                                                                 | Global Status: Expired
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, ClockError)
{
    std::vector<supervision::ICheckpointSupervision*> elementaryClockDependent{};
    elementaryClockDependent.push_back(aliveSupervision_p.get());
    elementaryClockDependent.push_back(deadlineSupervision_p.get());
    std::vector<supervision::ICheckpointSupervision*> elementary{elementaryClockDependent};
    elementary.insert(elementary.end(), logicalSupervision_p.get());
    std::vector<supervision::Local*> locals{localSupervision_p.get()};
    std::vector<supervision::Global*> globals{globalSupervision_p.get()};

    // 1
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 2
    // Alive not required (starts with OK)
    // Deadline (source)
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (19 * 1000 * 1000);  // 19ms
    // Logical (optional)
    logicalInitial_p->pushData(monotonicClock);
    monotonicClock = (21 * 1000 * 1000);  // 21ms
    logicalCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (22 * 1000 * 1000);  // 22ms
    logicalFinal_p->pushData(monotonicClock);

    // 3
    // Simulate clock error (monotonic clock 0)
    // In this case evaluation will be triggered with max value UINT64_MAX
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    monotonicClock = 0;
    triggerEvaluation(UINT64_MAX, elementary, locals, globals);
    checkStatus(EStatus::expired, elementaryClockDependent, locals, {});
    ASSERT_EQ(logicalSupervision_p->getStatus(), supervision::ICheckpointSupervision::EStatus::ok);
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`HealingCheckpointSupervisions`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///   Setup   | Activate Supervisions                                           | All in status: OK
///           |    - Alive_Supervision                                          |
///           |    - Deadline_Supervision                                       |
///           |    - Logical_Supervision                                        |
///           |    - Local_Supervision                                          |
///           |    - Global_Supervision                                         |
///     1     | Report valid checkpoint data for checkpoint based Supervisions  | All in status: OK
///     2     | Report checkpoint data that cause checkpoint based Supervision  | All in status: Expired
///           | to fail                                                         |
///     3     | Report valid checkpoint data for checkpoint based Supervisions  | All in status: Expired
///     4     | Deactivate elementary supervisions                              | All in status: Deactivated
///     5     | Activate elementary supervisions                                | All in status: OK
///     6     | Report valid checkpoint data for checkpoint based Supervisions  | All in status: OK
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT_StandardSetInOK, HealingCheckpointSupervisions)
{
    // 1. Report valid checkpoint data for checkpoint based Supervisions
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
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 2. Report checkpoint data that cause checkpoint based Supervision to fail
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

    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);

    // 3. Report valid checkpoint data to checkpoint based Supervisions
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
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);

    // 4. Deactivate elementary supervisions
    monotonicClock = (60 * 1000 * 1000);  // 60ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary, locals, globals);

    // 5. Activate elementary supervisions
    monotonicClock = (70 * 1000 * 1000);  // 70ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 6. Report valid checkpoint data to checkpoint based Supervisions
    // Alive (Started at 70ms cycles are: 70ms, 85ms, 100ms, 115ms)
    aliveCheckpoint_p->pushData(monotonicClock);

    // Deadline
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (75 * 1000 * 1000);  // 75ms
    deadlineTarget_p->pushData(monotonicClock);

    // Logical
    logicalInitial_p->pushData(monotonicClock);
    monotonicClock = (76 * 1000 * 1000);  // 76ms
    logicalCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (77 * 1000 * 1000);  // 77ms
    logicalFinal_p->pushData(monotonicClock);

    monotonicClock = (85 * 1000 * 1000);  // 85ms
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`EvaluationTrigger`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///   Setup   | Activate Supervisions                                           | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     1     | Report valid checkpoint data for checkpoint based Supervisions  | Alive Status: OK
///           |                                                                 | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     2     | Report checkpoint data that cause checkpoint based Supervision  | No change in status
///           | to fail without trigger of evaluation                           |
///     3     | Trigger evaluation                                              | Alive Status: Expired
///           |                                                                 | Deadline Status: Expired
///           |                                                                 | Logical Status: Expired
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Expired
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT_StandardSetInOK, EvaluationTrigger)
{
    // 1. Report valid checkpoint data for checkpoint based Supervisions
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
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 2. Report checkpoint data that cause checkpoint based Supervision to fail without trigger of evaluation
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
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 3. Trigger evaluation
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`TimeSortedElementarySupervisionEvents`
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

TEST_F(Supervision_SCT, TimeSortedElementarySupervisionEvents)
{
    std::vector<supervision::ICheckpointSupervision*> elementary42{};
    elementary42.push_back(aliveSupervision_p.get());
    elementary42.push_back(deadlineSupervision_p.get());
    std::vector<supervision::ICheckpointSupervision*> elementary70{};
    elementary70.push_back(aliveSupervision_degraded_p.get());
    elementary70.push_back(deadlineSupervision_degraded_p.get());
    std::vector<supervision::ICheckpointSupervision*> elementary{elementary42};
    elementary.insert(elementary.end(), elementary70.begin(), elementary70.end());
    std::vector<supervision::Local*> locals{localSupervision_p.get()};
    std::vector<supervision::Global*> globals{globalSupervision_p.get()};

    // 1. Initial state
    checkStatus(EStatus::deactivated, elementary, locals, globals);

    // 2. Activate function group 1 (42)
    monotonicClock = (10 * 1000 * 1000);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 42, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);

    monotonicClock = (12 * 1000 * 1000);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary42, locals, globals);
    checkStatus(EStatus::deactivated, elementary70, {}, {});

    // 3. Report incorrect alive and deadline supervision
    // Alive
    monotonicClock = (15 * 1000 * 1000);
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (16 * 1000 * 1000);
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (17 * 1000 * 1000);
    aliveCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (18 * 1000 * 1000);
    aliveCheckpoint_p->pushData(monotonicClock);

    // Deadline
    monotonicClock = (21 * 1000 * 1000);
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (33 * 1000 * 1000);
    deadlineTarget_p->pushData(monotonicClock);

    monotonicClock = (40 * 1000 * 1000);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary42, locals, globals);
    checkStatus(EStatus::deactivated, elementary70, {}, {});

    // 4. Deactivate function group 1 (42) and activate function group 2 (70)
    monotonicClock = (40 * 1000 * 1000);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 42, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);

    monotonicClock = (42 * 1000 * 1000);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 70, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);

    monotonicClock = (44 * 1000 * 1000);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary42, {}, {});
    checkStatus(EStatus::ok, elementary70, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`TimeSortedElementaryUpdateEvents_VerifyMultipleProcessesActivation`
///
/// ========= =================================================================== ====================================
/// Test Step Description                                                          Expected Result
/// ========= =================================================================== ====================================
///   Setup   | Supervision: deadline                                             |
///           | Configured processes: process 1, process 2                        |
///           | Configured function group: 42                                     |
///     1     | Initial state                                                     | deadline: deactivated
///     2     | Process event: Process 1, time: 52ms, state: init, funGrp: 42     |
///           | Process event: Process 2, time: 50ms, state: init, funGrp: 42     | Max error is not detected.
///           | Checkpoint event: source checkpoint, time: 30ms                   | Checkpoints are ignored.
///           | Checkpoint event: target checkpoint, time: 42ms                   | deadline: ok
///     3     | Process event: Process 1, time: 62ms, state: sigterm, funGrp: 42  |
///           | Process event: Process 2, time: 64ms, state: sigterm, funGrp: 42  | deadline: deactivated
///     4     | Process event: Process 1, time: 72ms, state: init, funGrp: 42     |
///           | Process event: Process 2, time: 70ms, state: init, funGrp: 42     | Max error is detected.
///           | Checkpoint event: target checkpoint, time: 92ms                   | Checkpoints are evaluated.
///           | Checkpoint event: source checkpoint, time: 80ms                   | deadline: expired
/// ========= =================================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, TimeSortedElementaryUpdateEvents_VerifyMultipleProcessesActivation)
{
    // 1
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::deactivated);

    // 2
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 42, (52 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 42, (50 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    deadlineSource_p->pushData((30 * 1000 * 1000));
    deadlineTarget_p->pushData((42 * 1000 * 1000));
    monotonicClock = 60 * 1000 * 1000;
    triggerEvaluation(monotonicClock, {deadlineSupervision2_p.get()}, {}, {});
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::ok);

    // 3
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 42, (62 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::sigterm, 42, (64 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    monotonicClock = 66 * 1000 * 1000;
    triggerEvaluation(monotonicClock, {deadlineSupervision2_p.get()}, {}, {});
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::deactivated);

    // 4
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 42, (72 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 42, (70 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    deadlineTarget_p->pushData((92 * 1000 * 1000));
    deadlineSource_p->pushData((80 * 1000 * 1000));
    monotonicClock = 100 * 1000 * 1000;
    triggerEvaluation(monotonicClock, {deadlineSupervision2_p.get()}, {}, {});
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::expired);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`TimeSortedElementaryUpdateEvents_VerifyActivationDeactivation`
///
/// ========= =================================================================== ====================================
/// Test Step Description                                                          Expected Result
/// ========= =================================================================== ====================================
///   Setup   | Elementary Supervision: Deadline_Supervision_2                    |
///           | Configured processes: process 1, process 2                        |
///           | Configured function group: 42                                     |
///           | Local Supervision: Local_Supervision                              |
///           | Global Supervision: Global_Supervision                            |
///     1     | Initial state                                                     | All in status: deactivated
///     2     | Process event: Process 2, time: 232ms, state: init, funGrp: 42    |
///           | Process event: Process 1, time: 228ms, state: init, funGrp: 42    |
///           | Process event: Process 2, time: 244ms, state: sigterm, funGrp: 42 |
///           | Process event: Process 1, time: 240ms, state: sigterm, funGrp: 42 | Max error is not detected.
///           | Checkpoint event: source checkpoint, time: 230ms                  | Checkpoints are ignored.
///           | Checkpoint event: target checkpoint, time: 242ms                  | All in status: deactivated
///     3     | Process event: Process 2, time: 352ms, state: sigterm, funGrp: 42 |
///           | Process event: Process 1, time: 351ms, state: sigterm, funGrp: 42 |
///           | Process event: Process 2, time: 312ms, state: init, funGrp: 42    | Max error is detected.
///           | Process event: Process 1, time: 311ms, state: init, funGrp: 42    | Checkpoints are evaluated.
///           | Checkpoint event: source checkpoint, time: 320ms                  | Recovery notification is send.
///           | Checkpoint event: target checkpoint, time: 332ms                  | All in status: deactivated
/// ========= =================================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, TimeSortedElementaryUpdateEvents_VerifyActivationDeactivation)
{
    std::vector<supervision::ICheckpointSupervision*> elementary{deadlineSupervision2_p.get()};
    std::vector<supervision::Local*> locals{localSupervision_p.get()};
    std::vector<supervision::Global*> globals{globalSupervision_p.get()};

    // 1
    checkStatus(EStatus::deactivated, elementary, locals, globals);

    // 2
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 5, (232 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, elementary, globals);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 5, (228 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, elementary, globals);
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::sigterm, 5, (244 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, elementary, globals);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 5, (240 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, elementary, globals);
    deadlineSource_p->pushData((230 * 1000 * 1000));
    deadlineTarget_p->pushData((242 * 1000 * 1000));

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(0);
    monotonicClock = 250 * 1000 * 1000;
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary, locals, globals);

    // 3
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::sigterm, 5, (352 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, elementary, globals);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 5, (351 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, elementary, globals);
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 5, (312 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, elementary, globals);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 5, (311 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, elementary, globals);
    deadlineSource_p->pushData((320 * 1000 * 1000));
    deadlineTarget_p->pushData((332 * 1000 * 1000));

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    monotonicClock = 355 * 1000 * 1000;
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary, locals, globals);
}

// clang-format off
/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`NotificationBoundaries`
///
/// ========= ======================================================================= ==========================================
/// Test Step Description                                                             Expected Result
/// ========= ======================================================================= ==========================================
///   Setup   | Run combinatorial tests using notification, supervision type and      |
///           | function group state.                                                 |
///           | Parameter 1: Notifications                                            |
///           |    - Attach 0 Notification to Global_Supervision_2                    |
///           |    - Attach 1 Notification to Global_Supervision_2                    |
///           |    - Attach 100 Notifications to Global_Supervision_2                 |
///           | Parameter 2: Supervision type                                         |
///           |    - alive supervision failure                                        |
///           |    - deadline supervision failure                                     |
///           |    - logical supervision failure                                      |
///           | Parameter 3: Function group state                                     |
///           |    - Start process1 in FG state 0 (ProcessExecutionError 0)           |
///           |    - Start process1 in FG state 42 (ProcessExecutionError UINT32_MAX) |
///           |    - Start process1 in FG state INT16_MAX (ProcessExecutionError 55)  |
///     1     | Activate Supervisions                                                 | All in status: OK
///           |    - Alive_Supervision                                                |
///           |    - Deadline_Supervision                                             |
///           |    - Logical_Supervision                                              |
///           |    - Local_Supervision                                                |
///           |    - Global_Supervision_2                                             |
///     2     | Report checkpoints to cause selected failure                          |
///     3     | Trigger evaluation after alive reference cycle                        | Local Status: Expired
///           |                                                                       | Global Status: Expired
///     4     | Trigger evaluation after expired supervision tolerance                | Global Status: Stopped
///           |                                                                       | Expected number of Notifications:
///           |                                                                       | - see RUN1
///           |                                                                       | Notification is sent with:
///           |                                                                       | - failedSupervisionType = see RUN2
///           |                                                                       | - failedProcessExecutionError = see RUN3
/// ========= ======================================================================= ==========================================
///
/// @endverbatim
/// @}
// clang-format on
class Supervision_SCT_StandardSetInDeactivated_paramSupType
    : public ::testing::WithParamInterface<
          std::tuple<uint16_t /*numNotifications*/,
                     supervision::ICheckpointSupervision::EType /*failedSupervisionType*/, int16_t /*fgState*/>>,
      public Supervision_SCT_StandardSetInDeactivated
{
};

INSTANTIATE_TEST_SUITE_P(
    NotificationBoundariesTest, Supervision_SCT_StandardSetInDeactivated_paramSupType,
    testing::Combine(
        testing::Values(0, 1, 100) /*numNotifications*/,
        testing::Values(supervision::ICheckpointSupervision::EType::aliveSupervision,
                        supervision::ICheckpointSupervision::EType::deadlineSupervision,
                        supervision::ICheckpointSupervision::EType::logicalSupervision) /*failedSupervisionType*/,
        testing::Values(0, 42, INT16_MAX) /*fgState*/),
    [](const ::testing::TestParamInfo<Supervision_SCT_StandardSetInDeactivated_paramSupType::ParamType>& info)
    {
        std::string name = "numNotifications_";
        name += std::to_string(std::get<0>(info.param));
        name += "_SupervisionType_";
        name += std::to_string(static_cast<uint32_t>(std::get<1>(info.param)));
        name += "_fgState_";
        name += std::to_string(static_cast<uint16_t>(std::get<2>(info.param)));
        return name;
    });

TEST_P(Supervision_SCT_StandardSetInDeactivated_paramSupType, NotificationBoundaries)
{
    // Get parameters
    uint16_t numNotifications = std::get<0>(GetParam());
    supervision::ICheckpointSupervision::EType supervisionType = std::get<1>(GetParam());
    int16_t fgState = std::get<2>(GetParam());

    // Activate Default set of Supervisions
    globals = {globalSupervision2_p.get()};
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, fgState, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // Attach parameterized amount of recovery::Notifications to Global_Supervision_2
    for (uint16_t i = 0; i < numNotifications; ++i)
    {
        globals.at(0)->registerRecoveryNotification(*recovery::s_mockNotification_p);
    }

    // 1
    uint32_t aliveIndications{aliveConfig_p->minAliveIndications};
    if (supervisionType == supervision::ICheckpointSupervision::EType::aliveSupervision)
    {
        aliveIndications = aliveConfig_p->maxAliveIndications + 1;
    }
    else if (supervisionType == supervision::ICheckpointSupervision::EType::deadlineSupervision)
    {
        deadlineSource_p->pushData(monotonicClock);
        deadlineSource_p->pushData(monotonicClock);
    }
    else if (supervisionType == supervision::ICheckpointSupervision::EType::logicalSupervision)
    {
        EXPECT_EQ(logicalSupervision_p->getStatus(), supervision::ICheckpointSupervision::EStatus::ok);
        logicalInitial_p->pushData(monotonicClock);
        logicalInitial_p->pushData(monotonicClock);
    }

    for (uint32_t i = 0; i < aliveIndications; ++i)
    {
        aliveCheckpoint_p->pushData(monotonicClock);
    }

    // 2
    monotonicClock += aliveConfig_p->aliveReferenceCycle;
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::expired, {}, locals, globals);

    // 3
    // wait for stopped global supervision
    monotonicClock += 60 * 1000 * 1000 * 1000UL;
    xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo expectedErrorInfo;
    expectedErrorInfo.failedProcessExecutionError = getExpectedProcessExecutionError(fgState);
    expectedErrorInfo.failedSupervisionType = static_cast<uint32_t>(supervisionType);
    if (numNotifications > 0)
    {
        EXPECT_CALL(*recovery::s_mockNotification_p, send(_))
            .Times(numNotifications)
            .WillRepeatedly(
                [&](const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_executionErrorInfo_r)
                {
                    EXPECT_EQ(f_executionErrorInfo_r.failedSupervisionType, expectedErrorInfo.failedSupervisionType);
                    EXPECT_EQ(f_executionErrorInfo_r.failedProcessExecutionError,
                              expectedErrorInfo.failedProcessExecutionError);
                    // Meta model identifier is set by recovery::Notification class
                    // It does not have a default value therefore it is not checked here
                });
    }
    else
    {
        EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(0);
    }
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    EXPECT_EQ(globals.at(0)->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`GlobalSupervisionUpdatesExpirationTime`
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
    std::vector<supervision::ICheckpointSupervision*> elementary42{deadlineSupervision_p.get()};
    std::vector<supervision::ICheckpointSupervision*> elementary70{deadlineSupervision_degraded_p.get()};
    std::vector<supervision::ICheckpointSupervision*> elementary{elementary42};
    elementary.insert(elementary.end(), elementary70.begin(), elementary70.end());
    std::vector<supervision::Local*> locals{localSupervision_p.get()};
    std::vector<supervision::Global*> globals{globalSupervision_p.get()};

    // 1. Initial state
    checkStatus(EStatus::deactivated, elementary, locals, globals);

    // 2. Activate function group 1 (42, 100ms expiration time)
    monotonicClock = (10 * 1000 * 1000);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 42, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);

    monotonicClock = (12 * 1000 * 1000);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary42, locals, globals);
    checkStatus(EStatus::deactivated, elementary70, {}, {});

    // 3. Report incorrect deadline supervision
    monotonicClock = (21 * 1000 * 1000);
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (33 * 1000 * 1000);
    deadlineTarget_p->pushData(monotonicClock);

    monotonicClock = (36 * 1000 * 1000);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary42, locals, globals);
    checkStatus(EStatus::deactivated, elementary70, {}, {});

    // 4. Deactivate function group 1 (42) and activate function group 2 (70, 0ms expiration time)
    monotonicClock = (40 * 1000 * 1000);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 42, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);

    monotonicClock = (42 * 1000 * 1000);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 70, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);

    monotonicClock = (44 * 1000 * 1000);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary42, {}, {});
    checkStatus(EStatus::ok, elementary70, locals, globals);

    // 5. Report incorrect deadline supervision
    monotonicClock = (45 * 1000 * 1000);
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (55 * 1000 * 1000);
    deadlineTarget_p->pushData(monotonicClock);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::deactivated, elementary42, {}, {});
    checkStatus(EStatus::expired, elementary70, locals, {});
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisionRemainActiveInCaseOffProcessCrash`
///
/// Tests:
///     - :need:`SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected reaction
/// ========= ================================================================= ====================================
///   Setup   | Activate Supervisions                                           | All in status: OK
///           |    - Alive_Supervision                                          |
///           |    - Deadline_Supervision                                       |
///           |    - Logical_Supervision                                        |
///           |    - Local_Supervision                                          |
///           |    - Global_Supervision                                         |
///     1     | Report checkpoint to activate deadline and logical supervision  |
///     2     | Report process crash (off state)                                |
///           | Trigger Supervision evaluation (timestamp: +5ms)                | All in status: OK
///     3     | Let all supervision expire                                      |
///           |    - Alive: Violate min indications                             |
///           |    - Deadline: Violate maxDeadline                              |
///           |    - Logical: Violate graph                                     |
///           | Trigger Supervision evaluation (timestamp: + alive cycle)       | All in status: Expired
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(Supervision_SCT_StandardSetInOK, SupervisionRemainActiveInCaseOffProcessCrash)
{
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    deadlineSource_p->pushData(monotonicClock);
    logicalInitial_p->pushData(monotonicClock);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    monotonicClock += (5 * 1000 * 1000);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::off, 0, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    monotonicClock += aliveConfig_p->aliveReferenceCycle;
    logicalInitial_p->pushData(monotonicClock);
    triggerEvaluation(monotonicClock, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyResetOfSupervisionsAfterProcessHasBeenRecoveredFromCrash`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///   Setup   | Check Supervision status after construction                     | Alive Status: Deactivated
///           |                                                                 | Deadline Status: Deactivated
///           |                                                                 | Logical Status: Deactivated
///           |                                                                 | Local Status: Deactivated
///           |                                                                 | Global Status: Deactivated
///     1     | Activate Supervisions for FunctionGroupState 5                  | Alive Status: OK
///           | Report running for process(es)                                  | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
///     2     | Report checkpoint data that cause checkpoint based Supervision  | Alive Status: Expired
///           | to expire and report off for process(es)                        | Deadline Status: Expired
///           |                                                                 | Logical Status: Expired
///           |                                                                 | Local Status: Expired
///           |                                                                 | Global Status: Stopped
///     3     | Restart process again                                           | Alive Status: OK
///           | Report running for process(es)                                  | Deadline Status: OK
///           |                                                                 | Logical Status: OK
///           |                                                                 | Local Status: OK
///           |                                                                 | Global Status: OK
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT_StandardSetInDeactivated, VerifyResetOfSupervisionsAfterProcessHasBeenRecoveredFromCrash)
{
    // 1
    monotonicClock = (10 * 1000 * 1000);  // 10ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 5, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);

    // 2
    // Let supervisions expire
    // Deadline
    monotonicClock = (11 * 1000 * 1000);  // 11ms
    deadlineSource_p->pushData(monotonicClock);
    monotonicClock = (22 * 1000 * 1000);  // 22ms
    deadlineTarget_p->pushData(monotonicClock);

    // Logical
    monotonicClock = (23 * 1000 * 1000);  // 23ms
    logicalCheckpoint_p->pushData(monotonicClock);
    monotonicClock = (24 * 1000 * 1000);  // 24ms
    logicalFinal_p->pushData(monotonicClock);
    monotonicClock = (25 * 1000 * 1000);  // 25ms

    // Alive: Timed out after 15ms reference cycle without reported checkpoint

    // Let process crash
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::off, 5, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::expired, elementary, locals, {});
    ASSERT_EQ(globalSupervision_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 3
    monotonicClock = (40 * 1000 * 1000);  // 40ms
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::running, 5, monotonicClock);
    triggerProcessUpdates(*processState1_p, elementary, globals);
    triggerEvaluation(monotonicClock + 1, elementary, locals, globals);
    checkStatus(EStatus::ok, elementary, locals, globals);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifySupervisionSwitchesToDeactivatedIfACrashedProcessRecoversAndAnotherIsDeactivatedAtTheSameTimestamp`
///
/// ========= ==================================================================== ====================================
/// Test Step Description                                                          Expected Result
/// ========= ==================================================================== ====================================
///   Setup   | Supervision: deadline                                              |
///           | Configured processes: process 1, process 2                         |
///           | Configured function group: 42                                      |
///     1     | Process event: Process 1, time: 52ms, state: init, funGrp: 42      |
///           | Process event: Process 2, time: 50ms, state: init, funGrp: 42      | deadline: ok
///     2     | Process 1 recovers from crash, Process 2 gets terminated           |
///           | | Process event: Process 1, time: 60ms, state: off, funGrp: 42     |
///           | | Process event: Process 1, time: 62ms, state: init, funGrp: 42    |
///           | | Process event: Process 2, time: 62ms, state: sigterm, funGrp: 42 | deadline: deactivated
/// ========= ==================================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT,
       VerifySupervisionSwitchesToDeactivatedIfACrashedProcessRecoversAndAnotherIsDeactivatedAtTheSameTimestamp)
{
    // 1
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 42, (52 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 42, (50 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    monotonicClock = (60 * 1000 * 1000);  // 60ms
    deadlineSupervision2_p->evaluate(monotonicClock);
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::ok);

    // 2
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::off, 42, (60 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 42, (62 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::sigterm, 42, (62 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    monotonicClock = (64 * 1000 * 1000);  // 64ms
    deadlineSupervision2_p->evaluate(monotonicClock);
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::deactivated);
}

/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifySupervisionSwitchesToDeactivatedIfACrashedProcessRecoversAndAnotherIsAlreadyDeactivated`
///
/// ========= ==================================================================== ====================================
/// Test Step Description                                                          Expected Result
/// ========= ==================================================================== ====================================
///   Setup   | Supervision: deadline                                              |
///           | Configured processes: process 1, process 2                         |
///           | Configured function group: 42                                      |
///     1     | Process event: Process 1, time: 52ms, state: init, funGrp: 42      |
///           | Process event: Process 2, time: 50ms, state: init, funGrp: 42      | deadline: ok
///     2     | Process 1 gets terminated, Process 2 recovers from crash,          |
///           |  Process event: Process 1, time: 60ms, state: sigterm, funGrp: 42  |
///           |  Process event: Process 2, time: 62ms, state: off, funGrp: 42      |
///           |  Process event: Process 2, time: 64ms, state: init, funGrp: 42     | deadline: deactivated
/// ========= ==================================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(Supervision_SCT, VerifySupervisionSwitchesToDeactivatedIfACrashedProcessRecoversAndAnotherIsAlreadyDeactivated)
{
    // 1
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 42, (52 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 42, (50 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    monotonicClock = (60 * 1000 * 1000);  // 60ms
    deadlineSupervision2_p->evaluate(monotonicClock);
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::ok);

    // 2
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::sigterm, 42, (60 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::off, 42, (62 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 42, (64 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    monotonicClock = (66 * 1000 * 1000);  // 66ms
    deadlineSupervision2_p->evaluate(monotonicClock);
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::deactivated);
}

// clang-format off
/// @page SupervisionCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifySupervisionSwitchesToOkIfACrashedProcessRecoversAndInThisTimespanAnotherProcessGetsTraditionallyRestarted`
///
/// ========= =================================================================================== ====================================
/// Test Step Description                                                                          Expected Result
/// ========= =================================================================================== ====================================
///   Setup   | Supervision: deadline                                                             |
///           | Configured processes: process 1, process 2                                        |
///           | Configured function group: 42                                                     |
///     1     | Process event: Process 1, time: 52ms, state: init, funGrp: 42                     |
///           | Process event: Process 2, time: 50ms, state: init, funGrp: 42                     | deadline: ok
///     2     | Only source checkpoint is reported at 61ms                                        |
///           | Deadline supervision is evaluated at 72ms                                         | deadline: expired
///     3     | Process 1 recovers from crash, Process 2 gets terminated and restarted in between |
///           |  Process event: Process 1, time: 73ms, state: off, funGrp: 42                     |
///           |  Process event: Process 2, time: 75ms, state: sigterm, funGrp: 42                 |
///           |  Process event: Process 2, time: 77ms, state: init, funGrp: 42                    |
///           |  Process event: Process 1, time: 79ms, state: init, funGrp: 42                    | deadline: ok
/// ========= =================================================================================== ====================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Supervision_SCT,
       VerifySupervisionSwitchesToOkIfACrashedProcessRecoversAndInThisTimespanAnotherProcessGetsTraditionallyRestarted)
{
    // 1
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 42, (52 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 42, (50 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    monotonicClock = (60 * 1000 * 1000);  // 60ms
    deadlineSupervision2_p->evaluate(monotonicClock);
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::ok);

    // 2
    deadlineSource_p->pushData((61 * 1000 * 1000));
    monotonicClock = (72 * 1000 * 1000);  // 72ms
    deadlineSupervision2_p->evaluate(monotonicClock);
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::expired);

    // 3
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::off, 42, (73 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::sigterm, 42, (75 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState2_p, ifexm::ProcessState::EProcState::init, 42, (77 * 1000 * 1000));
    triggerProcessUpdates(*processState2_p, {deadlineSupervision2_p.get()}, {});
    setProcessInfo(*processState1_p, ifexm::ProcessState::EProcState::init, 42, (79 * 1000 * 1000));
    triggerProcessUpdates(*processState1_p, {deadlineSupervision2_p.get()}, {});
    monotonicClock = (79 * 1000 * 1000);  // 79ms
    deadlineSupervision2_p->evaluate(monotonicClock);
    ASSERT_EQ(deadlineSupervision2_p->getStatus(), supervision::Deadline::EStatus::ok);
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    delete recovery::s_mockNotification_p;

    return result;
}
