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
#include "bosch/vrte/saf/supervision/Alive.hpp"
#undef private

#include <algorithm>
#include <chrono>
#include <utility>

#include "MockCheckpointObserver.hpp"
#include "MockLocal.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "MockProcessStateTracker.hpp"
#include "ara/core/map.h"
#include "ara/core/vector.h"
#include "bosch/vrte/saf/ifexm/ProcessCfg.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using namespace std::literals::chrono_literals;
using EStatus = bosch::vrte::saf::supervision::Alive::EStatus;
using ::testing::_;
using ::testing::Exactly;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Mock;
using ::testing::Return;
using ::testing::Sequence;

namespace
{
constexpr timers::NanoSecondType toNS(std::chrono::milliseconds millis)
{
    return std::chrono::nanoseconds(millis).count();
}

std::chrono::milliseconds toMS(timers::NanoSecondType nanos)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::nanoseconds(nanos));
}
constexpr const char* kCfgASCommon{"CfgASCommon"};
constexpr const char* kCfgWithFailedCyclesToleranceEquals9{"CfgWithFailedCyclesToleranceEquals9"};
constexpr const char* kCfgWithFailedCyclesToleranceEquals2{"CfgWithFailedCyclesToleranceEquals2"};
constexpr const char* kCfgWithFailedCyclesToleranceEquals1{"CfgWithFailedCyclesToleranceEquals1"};
constexpr const char* kCfgWithMinIndicationsCheckDisabled{"CfgWithMinIndicationsCheckDisabled"};
constexpr const char* kCfgWithMaxIndicationsCheckDisabled{"CfgWithMaxIndicationsCheckDisabled"};
constexpr const char* kBoundaryCfgWithReferenceCycleSetToMax{"BoundaryCfgWithReferenceCycleSetToMax"};
constexpr const char* kBoundaryCfgWithFailedCyclesToleranceSetToMax{"BoundaryCfgWithFailedCyclesToleranceSetToMax"};
constexpr const char* kBoundaryCfgWithAliveIndicationsSetToMax{"BoundaryCfgWithAliveIndicationsSetToMax"};
constexpr const char* kBoundaryCfgWithAliveIndicationsSetToMin{"BoundaryCfgWithAliveIndicationsSetToMin"};
constexpr const char* kBoundaryCfgWithReferenceCycleSetToMin{"BoundaryCfgWithReferenceCycleSetToMin"};
constexpr const char* kCfgDisabledMinAliveIndicationsByTooling{"CfgDisabledMinAliveIndicationsByTooling"};
constexpr const char* kCfgDisabledMaxAliveIndicationsByTooling{"CfgDisabledMaxAliveIndicationsByTooling"};
constexpr const char* kCfgASEmptyName{"CfgASEmptyName"};
constexpr const char* kCfgASLowerBoundaryBufferSize{"CfgASLowerBoundaryBufferSize"};
constexpr const char* kCfgASUpperBoundaryBufferSize{"CfgASUpperBoundaryBufferSize"};

}  // namespace

namespace tests
{

namespace unittests
{
// clang-format off
/// @brief Unit Test of class Alive
///
/// @page AliveUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Alive_UT
///     :id: TS_UT_SUPERVISION-ALIVE
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION,
///         DD_DATA_LOSS_EVENT,
///         ASWS_HM_00098
///     :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_fault_inj,
///         test_ASWS_HM_00074,
///         test_TPS_MANI_03508,
///         test_TPS_MANI_03515,
///         test_TPS_MANI_03575,
///         test_TPS_MANI_03576,
///         test_SWS_PHM_00240,
///         test_SWS_PHM_00241,
///         test_SWS_PHM_00242,
///         test_SWS_PHM_00243,
///         test_ASWS_HM_00075,
///         test_ASWS_HM_00079,
///         test_ASWS_HM_00098,
///         test_SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Alive Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a binary test level.
///
///     **Test Design**
///
///         Test design consists of:
///
///            * Equivalence classes for configuration parameters with boundary analysis
///            * Requirements-based tests
///            * State Transition Testing, covering each transition including the boundaries of transition conditions
///            * Interface has been tested by covering input arguments with equivalence classes and boundary analysis
///
///         An Alive supervision is configured by the following struct :cpp:class:`bosch::vrte::saf::supervision::AliveSupervisionCfg`.
///         For the configuration parameters, the following equivalence classes exist:
///
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | Parameter                           | Value        | Class                                         | Configuration                                                                    |
///        +=====================================+==============+===============================================+==================================================================================+
///        | f_aliveCfg_r.cfgName_p              | Valid        | [any string]                                  | | multi-char string: `CfgASCommon`_                                              |
///        |                                     |              |                                               | | empty string: `CfgASEmptyName`_                                                |
///        |                                     +--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        |                                     | Invalid      | [nullptr]                                     | Case covered by tooling, mandatory DSL value                                     |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.checkpointBufferSize   | Valid        | | [0 <= UINT16_MAX]                           | | 0: `CfgASLowerBoundaryBufferSize`_,                                            |
///        |                                     |              |                                               | | common: `CfgASCommon`_ and all other configurations                            |
///        |                                     |              |                                               | | UINT16_MAX: `CfgASUpperBoundaryBufferSize`_                                    |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.refProcesses_r         | Valid        | | [1 Process],                                | | 1: All configurations                                                          |
///        |                                     |              | | ProcessExecutionError [min, mid, max]       | | 0, 55, UINT32_MAX: `UpdatesProcessExecutionError_fromProcessState`_            |
///        |                                     +--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        |                                     | Invalid      | [!= 1 Process]                                | Case covered by tooling VRTE_AS_161                                              |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.refFuntionGroupStates_r| Valid        | [>= 1 function group states]                  | no equivalence classes, as behaviour is controlled via                           |
///        |                                     |              |                                               | ProcessTracker Mock object in unit test anyways                                  |
///        |                                     +--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        |                                     | Invalid      | [no FG State configured]                      | Case covered by tooling VRTE_AS_161                                              |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.aliveReferenceCycle    | Valid        | [1 <= n <= 600000000000]                      | | min: `BoundaryCfgWithReferenceCycleSetToMin`_                                  |
///        |                                     |              |                                               | | common: `CfgASCommon`_ and all other configurations                            |
///        |                                     |              |                                               | | max: `BoundaryCfgWithReferenceCycleSetToMax`_                                  |
///        |                                     +--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        |                                     | Invalid      | | [0]                                         | | Case covered by tooling, mandatory DSL value                                   |
///        |                                     |              | | [n > 600000000000]                          | | Case covered by :need:`CONSTR_SAF_ALIVE_SUPERVISION_REF_CYCLE_RANGE`           |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.minAliveIndications    | Valid        | | [0 (min check disabled)]                    | | 0: `CfgDisabledMinAliveIndicationsByTooling`_                                  |
///        |                                     |              | | [0 < n < UINT32_MAX]                        | | 1: `BoundaryCfgWithAliveIndicationsSetToMin`_                                  |
///        |                                     |              |                                               | | common: `CfgASCommon`_ and other configurations                                |
///        |                                     |              |                                               | | max: `BoundaryCfgWithAliveIndicationsSetToMax`_                                |
///        |                                     +--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        |                                     | Invalid      | | [0 (!(min check disabled))]                 | | Case covered by tooling, mandatory DSL value                                   |
///        |                                     |              | | [minAliveIndications > maxAliveIndications] | |                                                                                |
///        |                                     |              | | [minAliveIndications > UINT32_MAX]          | | :need:`CONSTR_SAF_ALIVE_SUPERVISION_MIN_INDICATION_RANGE`                      |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.maxAliveIndications    | Valid        | | [UINT32_MAX (max check disabled)]           | | UINT32_MAX: `CfgDisabledMaxAliveIndicationsByTooling`_                         |
///        |                                     |              | | [1 <= n < UINT32_MAX]                       | | min: `BoundaryCfgWithAliveIndicationsSetToMin`_                                |
///        |                                     |              |                                               | | common: `CfgASCommon`_ and all other configurations                            |
///        |                                     |              |                                               | | max: `BoundaryCfgWithAliveIndicationsSetToMax`_                                |
///        |                                     +--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        |                                     | Invalid      | | [UINT32_MAX (!(max check disabled))]        | | Case covered by tooling, mandatory DSL value                                   |
///        |                                     |              | | [maxAliveIndications < minAliveIndications] | | Case covered by tooling VRTE_AS_047                                            |
///        |                                     |              | | [0]                                         | | Case covered by tooling VRTE_AS_047                                            |
///        |                                     |              | | [maxAliveIndications > UINT32_MAX]          | | :need:`CONSTR_SAF_ALIVE_SUPERVISION_MAX_INDICATION_RANGE`                      |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.isMinCheckDisabled     | Valid        | | [true],                                     | | true: `CfgWithMinIndicationsCheckDisabled`_,                                   |
///        |                                     |              | | [false]                                     | | `CfgDisabledMinAliveIndicationsByTooling`_                                     |
///        |                                     |              |                                               | | false: All other configurations                                                |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.isMaxCheckDisabled     | Valid        | | [true],                                     | | true: `CfgWithMaxIndicationsCheckDisabled`_                                    |
///        |                                     |              | | [false]                                     | | false: All other configurations                                                |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///        | f_aliveCfg_r.failedCyclesTolerance  | Valid        | [0 <= n <= UINT32_MAX]                        | | min: `CfgASCommon`_ ,                                                          |
///        |                                     |              |                                               | | common: `CfgWithFailedCyclesToleranceEquals1`_,                                |
///        |                                     |              |                                               | | common: `CfgWithFailedCyclesToleranceEquals2`_ ,                               |
///        |                                     |              |                                               | | common: `CfgWithFailedCyclesToleranceEquals9`_ ,                               |
///        |                                     |              |                                               | | max: `BoundaryCfgWithFailedCyclesToleranceSetToMax`_                           |
///        +-------------------------------------+--------------+-----------------------------------------------+----------------------------------------------------------------------------------+
///
///         Each configuration is covered with at least one test case and is stored in aliveSupervisionCfgs:
///
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | Cfg Id                                                     |  Parameters                                                            |  Test Case                                                                                                        |
///        +============================================================+========================================================================+===================================================================================================================+
///        | _`CfgASCommon`                                             | | cfgName_p: "CfgASCommon"                                             | | `ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_under_boundary_lead_to_expired_status`_              |
///        |                                                            | | checkpointBufferSize: 50                                             | | `ReqBasedTest_ASWS_HM_00074_indicationCount_on_min_boundary_stays_in_ok_status`_                                |
///        |                                                            | | aliveReferenceCycle: 100000000                                       | | `ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_on_max_boundary_stays_in_ok_status`_                 |
///        |                                                            | | minAliveIndications: 6                                               | | `ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_over_boundary_lead_to_expired_status`_               |
///        |                                                            | | maxAliveIndications: 11                                              | | `ASConfigNameIsCorrectlyCopied`_                                                                                |
///        |                                                            | | isMinCheckDisabled: false                                            | | `ReqBasedTest_SWS_PHM_00240_00241_00242_00243_verify_process_start_termination_transitions`_                    |
///        |                                                            | | isMaxCheckDisabled: false                                            | | `VerifyASDataCorruption`_                                                                                       |
///        |                                                            | | failedCyclesTolerance: 0                                             | | `VerifyLoggingInUnknownDataLossCase`_                                                                           |
///        |                                                            | | refFunctionGroupStates: [10]                                         | | `Process_restart_after_crash_leads_from_expired_to_ok_status`_                                                  |
///        |                                                            | | refProcesses_r: [1 Process]                                          | | `Process_restart_after_crash_leads_to_ok_status`_                                                               |
///        |                                                            |                                                                        | | [...]                                                                                                           |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgWithFailedCyclesToleranceEquals9`                     | | cfgName_p: "CfgWithFailedCyclesToleranceEquals9"                     | | `ReqBasedTest_TPS_MANI_03515_ASWS_HM_00075_00079_increment_and_decrement_failed_supervision_cycles_counter`_    |
///        |                                                            | | checkpointBufferSize: 50                                             | | `ReportDataLossEventForCheckpointLeadToExpiredStatus`_                                                          |
///        |                                                            | | aliveReferenceCycle: 100000000                                       | | `ReportOfInvalidTimestampLeadToExpiredStatus`_                                                                  |
///        |                                                            | | minAliveIndications: 6                                               | | `ReportDataLossEventForCheckpointOfFailedSupervisionLeadToExpiredStatus`_                                       |
///        |                                                            | | maxAliveIndications: 11                                              | | `VerifyASDataLossEventHistoryBufferOverflow`_                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            | | `VerifyTimeSortedEvents`_                                                                                       |
///        |                                                            | | isMaxCheckDisabled: false                                            | | `VerifyASTransitions`_                                                                                          |
///        |                                                            | | failedCyclesTolerance: 9                                             | | `Process_restart_after_crash_leads_from_failed_to_ok_status`_                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgWithFailedCyclesToleranceEquals2`                     | | cfgName_p: "CfgWithFailedCyclesToleranceEquals2"                     | | `ReqBasedTest_SWS_PHM_00240_00241_00242_00243_verify_process_start_termination_transitions_extended`_           |
///        |                                                            | | checkpointBufferSize: 50                                             | | `ReqBasedTest_ASWS_HM_00098_MultipleReferenceCycle`_                                                            |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 6                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 11                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 2                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgWithFailedCyclesToleranceEquals1`                     | | cfgName_p: "CfgWithFailedCyclesToleranceEquals1"                     | | `ReqBasedTest_ASWS_HM_00098_HalfReferenceCycle`_                                                                |
///        |                                                            | | checkpointBufferSize: 50                                             |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 6                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 11                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 1                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgWithMinIndicationsCheckDisabled`                      | | cfgName_p: "CfgWithMinIndicationsCheckDisabled"                      | | `ReqBasedTest_TPS_MANI_03575_indiciationCount_under_min_boundary_with_disabled_min_check_stays_in_ok_status`_   |
///        |                                                            | | checkpointBufferSize: 20                                             |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 10                                              |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 11                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: true                                             |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [0]                                          |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgWithMaxIndicationsCheckDisabled`                      | | cfgName_p: "CfgWithMaxIndicationsCheckDisabled"                      | | `ReqBasedTest_TPS_MANI_03576_indiciationCount_over_max_boundary_with_disabled_max_check_stays_in_ok_status`_    |
///        |                                                            | | checkpointBufferSize: 30                                             |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 3                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 10                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: true                                             |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [0]                                          |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`BoundaryCfgWithReferenceCycleSetToMax`                   | | cfgName_p: "BoundaryCfgWithReferenceCycleSetToMax"                   | | `Setting_checkpoints_correctly_in_max_alive_reference_cycle_length_stays_in_ok_status`_                         |
///        |                                                            | | checkpointBufferSize: 50                                             |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 600000000000                                    |                                                                                                                   |
///        |                                                            | | minAliveIndications: 6                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 11                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`BoundaryCfgWithFailedCyclesToleranceSetToMax`            | | cfgName_p: "BoundaryCfgWithFailedCyclesToleranceSetToMax"            | | `Verify_that_overflowing_failed_supervision_cycles_leads_to_expired_status`_                                    |
///        |                                                            | | checkpointBufferSize: 50                                             |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 6                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 11                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: UINT32_MAX                                    |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`BoundaryCfgWithAliveIndicationsSetToMax`                 | | cfgName_p: "BoundaryCfgWithAliveIndicationsSetToMax"                 | | `IndicationCount_on_max_indications_with_max_value_configuration_stays_in_ok_status`_                           |
///        |                                                            | | checkpointBufferSize: 50                                             | | `IndicationCount_over_max_indications_with_max_value_configuration_leads_to_expired_status`_                    |
///        |                                                            | | aliveReferenceCycle: 100000000                                       | | `IndicationCount_under_min_indications_with_max_value_configuration_leads_to_expired_status`_                   |
///        |                                                            | | minAliveIndications: UINT32_MAX -1                                   |                                                                                                                   |
///        |                                                            | | maxAliveIndications: UINT32_MAX -1                                   |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgDisabledMinAliveIndicationsByTooling`                 | | cfgName_p: "CfgDisabledMinAliveIndicationsByTooling"                 | | `Reporting_no_indications_with_disabled_min_check_stays_in_ok_status`_                                          |
///        |                                                            | | checkpointBufferSize: 50                                             | | `Verify_that_overflowing_referenceCycleEnd_leads_to_expired_status`_ Run 1 & 2                                  |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 0                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 20                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: true                                             |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgDisabledMaxAliveIndicationsByTooling`                 | | cfgName_p: "CfgDisabledMaxAliveIndicationsByTooling"                 | | `IndicationCount_over_max_indications_with_max_value_configuration_leads_to_expired_status`_                    |
///        |                                                            | | checkpointBufferSize: 50                                             |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 10                                              |                                                                                                                   |
///        |                                                            | | maxAliveIndications: UINT32_MAX                                      |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: true                                             |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 1                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`BoundaryCfgWithAliveIndicationsSetToMin`                 | | cfgName_p: "BoundaryCfgWithAliveIndicationsSetToMin"                 | | `IndicationCount_on_min_indications_stays_in_ok_status`_                                                        |
///        |                                                            | | checkpointBufferSize: 50                                             | | `IndicationCount_under_min_indications_with_min_configuration_leads_to_expired_status`_                         |
///        |                                                            | | aliveReferenceCycle: 100000000                                       | | `IndicationCount_over_max_indications_with_min_configuration_leads_to_expired_status`_                          |
///        |                                                            | | minAliveIndications: 1                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 1                                               |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`BoundaryCfgWithReferenceCycleSetToMin`                   | | cfgName_p: "BoundaryCfgWithReferenceCycleSetToMin"                   | | `Setting_checkpoints_correctly_for_supervision_with_min_aliveReferenceCycle_stays_in_ok_status`_                |
///        |                                                            | | checkpointBufferSize: 50                                             |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 1                                               |                                                                                                                   |
///        |                                                            | | minAliveIndications: 1                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 1                                               |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgASEmptyName`                                          | | cfgName_p = "";                                                      | | `ASConfigNameIsCorrectlyCopied`_                                                                                |
///        |                                                            | | checkpointBufferSize: 50                                             |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle = 100000000                                      |                                                                                                                   |
///        |                                                            | | minAliveIndications = 10                                             |                                                                                                                   |
///        |                                                            | | maxAliveIndications = 16                                             |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled = false                                           |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled = true                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance = 0                                            |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgASLowerBoundaryBufferSize`                            | | cfgName_p: "CfgASLowerBoundaryBufferSize"                            | | `VerifyASHistoryBufferOverflow_WithMinimalBufferSize`_                                                          |
///        |                                                            | | checkpointBufferSize: 0                                              |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 6                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 11                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///        | _`CfgASUpperBoundaryBufferSize`                            | | cfgName_p: "CfgASUpperBoundaryBufferSize"                            | | `VerifyASHistoryBufferOverflow_WithMaximalBufferSize`_                                                          |
///        |                                                            | | checkpointBufferSize: UINT16_MAX                                     |                                                                                                                   |
///        |                                                            | | aliveReferenceCycle: 100000000                                       |                                                                                                                   |
///        |                                                            | | minAliveIndications: 6                                               |                                                                                                                   |
///        |                                                            | | maxAliveIndications: 11                                              |                                                                                                                   |
///        |                                                            | | isMinCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | isMaxCheckDisabled: false                                            |                                                                                                                   |
///        |                                                            | | failedCyclesTolerance: 0                                             |                                                                                                                   |
///        |                                                            | | refFunctionGroupStates: [10, 42]                                     |                                                                                                                   |
///        |                                                            | | refProcesses_r: [1 Process]                                          |                                                                                                                   |
///        |                                                            |                                                                        |                                                                                                                   |
///        +------------------------------------------------------------+------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
///
///        The core logic of Alive Supervision can be modeled as a state transition table based on the state machine from detailed design :ref:`Alive Supervision state machine<supervision-state-machine-overview>`:
///
///        .. uml:: alive-supervision-state-machine.puml
///
///        Each transition is covered by at least one test.
///
///        Note: Not testing with every ProcessState exhaustively, because the Process Activation/Deactivation/RecoveredFromCrash/NoChange is determined by ProcessStateTracker class, which is mocked here.
///        Alive is only passing the states along without any processing. Therefore, the result from ProcessStateTracker, which is either Process Activation/Deactivation/NoChange are treated as
///        individual equivalence classes instead of the ProcessState values.
///
///     **Common transitions valid for any state**
///
///        +-------------+---------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        | State       | Input                                 | Action                              | Target State |  TestCase (Parameterized with each state)                                                    |
///        +=============+=======================================+=====================================+==============+==============================================================================================+
///        | Any state   | None                                  | None                                | Same state   | `VerifyASNoopOperation`_                                                                     |
///        |             +---------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | Checkpoint: Data Loss Shared Memory   | [state!=Expired]                    | Expired      | `VerifyASSharedMemoryOverflow`_                                                              |
///        |             |                                       | timestamp=lastSyncTimestamp         |              |                                                                                              |
///        |             |                                       | ProcessExecutionError=              |              |                                                                                              |
///        |             |                                       | kDefaultProcessExecutionError       |              |                                                                                              |
///        |             +---------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | Checkpoint: Data Loss HistoryBuffer   | [state!=Expired]                    | Expired      | `VerifyASHistoryBufferOverflow_viaCheckpointReport`_                                         |
///        |             |                                       | timestamp=lastSyncTimestamp         |              |                                                                                              |
///        |             |                                       | ProcessExecutionError=              |              |                                                                                              |
///        |             |                                       | kDefaultProcessExecutionError       |              |                                                                                              |
///        |             +---------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | ProcessState: Data Loss HistoryBuffer | [state!=Expired]                    | Expired      | `VerifyASHistoryBufferOverflow_viaProcessStateReport`_                                       |
///        |             |                                       | timestamp=lastSyncTimestamp         |              |                                                                                              |
///        |             |                                       | ProcessExecutionError=              |              |                                                                                              |
///        |             |                                       | kDefaultProcessExecutionError       |              |                                                                                              |
///        |             +---------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | Overflow of reference cycle counter   | timestamp=UINT64_MAX                | Expired      | `Verify_that_overflowing_referenceCycleEnd_leads_to_expired_status`_                         |
///        |             |                                       | ProcessExecutionError=              |              |                                                                                              |
///        |             |                                       | kDefaultProcessExecutionError       |              |                                                                                              |
///        |             +---------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///        |             | Overflow of indication counter        | timestamp=lastCheckpointTimestamp,  | Expired      | `IndicationCount_over_max_indications_with_max_value_configuration_leads_to_expired_status`_ |
///        |             | (not valid for source state           | ProcessExecutionError=              |              |                                                                                              |
///        |             | deactivated and expired)              | kDefaultProcessExecutionError       |              |                                                                                              |
///        +-------------+---------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------------------------+
///
///     **State transitions from Deactivated state**
///
///        +-------------+---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------+
///        | State       | Input                                       | Action                              | Target State |  TestCase                                                  |
///        +=============+=============================================+=====================================+==============+============================================================+
///        | Deactivated | ProcessState: running                       | timestamp=running timestamp         | OK           | `VerifyASTransitions`_                                     |
///        |             | with active fgstate                         |                                     |              |                                                            |
///        |             | (Process Activation event)                  |                                     |              |                                                            |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------+
///        |             | ProcessState: any state                     | None                                | Deactivated  | `VerifyASTransitions`_                                     |
///        |             | with inactive fgstate                       |                                     |              |                                                            |
///        |             | (No Activation/Deactivation event)          |                                     |              |                                                            |
///        +-------------+---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------+
///
///     **State transitions from OK state**
///
///        +-------------+---------------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------------+
///        | State       | Input                                       | Action                              | Target State |  TestCase                                                                                               |
///        +=============+=============================================+=====================================+==============+=========================================================================================================+
///        | OK          | kRecoveredFromCrash event                   | timestamp=running timestamp         | Deactivated  | | `Process_restart_after_crash_leads_to_ok_status`_                                                     |
///        |             |                                             |                                     | -> OK        |                                                                                                         |
///        |             +---------------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------------+
///        |             | Correct indications                         |                                     | OK           | | `ReqBasedTest_ASWS_HM_00074_indicationCount_on_min_boundary_stays_in_ok_status`_                      |
///        |             | | [minAliveIndications<=indications]        |                                     |              | | `ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_on_max_boundary_stays_in_ok_status`_       |
///        |             | | && [indications<=maxAliveIndications]     |                                     |              |                                                                                                         |
///        |             +---------------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------------+
///        |             | Debouncing with too few indications         | timestamp=refCycleEnd,              | Failed       | | `VerifyASTransitions`_ Run 1                                                                          |
///        |             | | [indications<minAliveIndications] &&      | ++failedSupervisionCycles           |              |                                                                                                         |
///        |             | | [k_failedSupervisionCyclesTolerance >= 0] |                                     |              |                                                                                                         |
///        |             +---------------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------------+
///        |             | Debouncing lapsed with too few indications  | timestamp=refCycleEnd,              | Expired      | | `ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_under_boundary_lead_to_expired_status`_    |
///        |             | | [indications<minAliveIndications] &&      | ++failedSupervisionCycles,          |              |                                                                                                         |
///        |             | | [k_failedSupervisionCyclesTolerance == 0] | ProcessExecutionError(PEE) =        |              |                                                                                                         |
///        |             |                                             | PEE of the processState             |              |                                                                                                         |
///        |             +---------------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------------+
///        |             | Debouncing with too many indications        | timestamp=refCycleEnd,              | Failed       | | `VerifyASTransitions`_ Run 2                                                                          |
///        |             | | [maxAliveIndications<indications] &&      | ++failedSupervisionCycles           |              |                                                                                                         |
///        |             | | [k_failedSupervisionCyclesTolerance >= 0] |                                     |              |                                                                                                         |
///        |             +---------------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------------+
///        |             | Debouncing lapsed with too many indications | timestamp=refCycleEnd,              | Expired      | | `ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_over_boundary_lead_to_expired_status`_     |
///        |             | | [maxAliveIndications<indications] &&      | ++failedSupervisionCycles,          |              |                                                                                                         |
///        |             | | [k_failedSupervisionCyclesTolerance == 0] | ProcessExecutionError(PEE) =        |              |                                                                                                         |
///        |             |                                             | PEE of the processState             |              |                                                                                                         |
///        |             +---------------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------------+
///        |             | ProcessState: sigterm                       | timestamp=process state timestamp   | Deactivated  | | `ReqBasedTest_SWS_PHM_00240_00241_00242_00243_verify_process_start_termination_transitions_extended`_ |
///        |             | with active fgstate OR any state            |                                     |              |                                                                                                         |
///        |             | with inactive fgstate                       |                                     |              |                                                                                                         |
///        |             | (Process Deactivation event)                |                                     |              |                                                                                                         |
///        +-------------+---------------------------------------------+-------------------------------------+--------------+---------------------------------------------------------------------------------------------------------+
///
///     **State transitions from Failed state**
///
///        +-------------+---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        | State       | Input                                       | Action                              | Target State |  TestCase                                                                                                        |
///        +=============+=============================================+=====================================+==============+==================================================================================================================+
///        | Failed      | kRecoveredFromCrash event                   | timestamp=running timestamp         | Deactivated  | | `Process_restart_after_crash_leads_from_failed_to_ok_status`_                                                  |
///        |             |                                             |                                     | -> OK        |                                                                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        |             | Debouncing with too few indications         | ++failedSupervisionCycles           | Failed       | | `VerifyASTransitions`_ Run 1                                                                                   |
///        |             | | [indications<minAliveIndications]         |                                     |              |                                                                                                                  |
///        |             | | && [failedSupervisionCycles + 1 <=        |                                     |              |                                                                                                                  |
///        |             | | k_failedSupervisionCyclesTolerance]       |                                     |              |                                                                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        |             | Debouncing lapsed with too few indications  | timestamp=refCycleEnd,              | Expired      | | `VerifyASTransitions`_ Run 1                                                                                   |
///        |             | | [indications<minAliveIndications]         | ++failedSupervisionCycles,          |              |                                                                                                                  |
///        |             | | && [failedSupervisionCycles  ==           | ProcessExecutionError(PEE) =        |              |                                                                                                                  |
///        |             | | k_failedSupervisionCyclesTolerance]       | PEE of the processState             |              |                                                                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        |             | Debouncing with too many indications        | ++failedSupervisionCycles           | Failed       | | `VerifyASTransitions`_ Run 2                                                                                   |
///        |             | | [indications>maxAliveIndications]         |                                     |              |                                                                                                                  |
///        |             | | && [failedSupervisionCycles + 1 <=        |                                     |              |                                                                                                                  |
///        |             | | k_failedSupervisionCyclesTolerance]       |                                     |              |                                                                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        |             | Debouncing lapsed with too many indications | timestamp=refCycleEnd,              | Expired      | | `VerifyASTransitions`_ Run 2                                                                                   |
///        |             | | [indications>maxAliveIndications]         | ++failedSupervisionCycles,          |              |                                                                                                                  |
///        |             | | && [failedSupervisionCycles  ==           | ProcessExecutionError(PEE) =        |              |                                                                                                                  |
///        |             | | k_failedSupervisionCyclesTolerance]       | PEE of the processState             |              |                                                                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        |             | Debouncing with correct indications         | timestamp=refCycleEnd,              | Ok           | | `ReqBasedTest_TPS_MANI_03515_ASWS_HM_00075_00079_increment_and_decrement_failed_supervision_cycles_counter`_   |
///        |             | | [indications>=minAliveIndications]        | --failedSupervisionCycles           |              |                                                                                                                  |
///        |             | | && [indications<=maxAliveIndications]     |                                     |              |                                                                                                                  |
///        |             | | && [failedSupervisionCycles == 1]         |                                     |              |                                                                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        |             | Debouncing with correct indications         | --failedSupervisionCycles           | Failed       | | `ReqBasedTest_TPS_MANI_03515_ASWS_HM_00075_00079_increment_and_decrement_failed_supervision_cycles_counter`_   |
///        |             | | [indications>=minAliveIndications]        |                                     |              |                                                                                                                  |
///        |             | | && [indications<=maxAliveIndications]     |                                     |              |                                                                                                                  |
///        |             | | && [failedSupervisionCycles > 1]          |                                     |              |                                                                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        |             | Overflow of failed supervision cycle        | timestamp=refCycleEnd,              | Expired      | | `Verify_that_overflowing_failed_supervision_cycles_leads_to_expired_status`_                                   |
///        |             | counter                                     | ProcessExecutionError(PEE) =        |              |                                                                                                                  |
///        |             | | ![[minAliveIndications<=indications]      | kDefaultProcessExecutionError       |              |                                                                                                                  |
///        |             | | && [indications<=maxAliveIndications]] && |                                     |              |                                                                                                                  |
///        |             | | [failedSupervisionCycles == UINT32_MAX    |                                     |              |                                                                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///        |             | ProcessState: sigterm                       | timestamp=process state timestamp   | Deactivated  | | `VerifyASTransitions`_ Run 1 & 2                                                                               |
///        |             | with active fgstate OR any state            |                                     |              |                                                                                                                  |
///        |             | with inactive fgstate                       |                                     |              |                                                                                                                  |
///        |             | (Process Deactivation event)                |                                     |              |                                                                                                                  |
///        +-------------+---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------------------------------------------------------+
///
///     **State transitions from Expired state**
///
///        +-------------+---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        | State       | Input                                       | Action                              | Target State |  TestCase                                                        |
///        +=============+=============================================+=====================================+==============+==================================================================+
///        | Expired     | kRecoveredFromCrash event                   | timestamp=running timestamp         | Deactivated  | | `Process_restart_after_crash_leads_from_expired_to_ok_status`_ |
///        |             |                                             |                                     | -> OK        |                                                                  |
///        |             +---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///        |             | ProcessState: sigterm                       | timestamp=process state timestamp   | Deactivated  | | `VerifyASTransitions`_ Run 1 & 2                               |
///        |             | with active fgstate OR any state            |                                     |              |                                                                  |
///        |             | with inactive fgstate                       |                                     |              |                                                                  |
///        |             | (Process Deactivation event)                |                                     |              |                                                                  |
///        +-------------+---------------------------------------------+-------------------------------------+--------------+------------------------------------------------------------------+
///
///
///     **Requirements-based tests**
///
///         The requirements-based tests are prefixed with "ReqBasedTest" followed by the requirement(s) ID(s).
///
///     .. doxygenpage:: AliveUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

constexpr timers::NanoSecondType kDefaultARCycleDuration = toNS(100ms);
constexpr uint32_t kDefaultMinAliveIndications = 6;
constexpr uint32_t kDefaultMaxAliveIndications = 11;

/// @brief Fixture for testing transitions from deactivated to any other status
template <class T = supervision::Alive>
class Alive_UT_base_ : public ::testing::Test
{
public:
    Alive_UT_base_()
    {
        refProcesses.push_back(ifexm::s_mockProcessState_p);
        supervision::AliveSupervisionCfg aliveSupervisionCfg0(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateId, refProcesses);
        aliveSupervisionCfg0.cfgName_p = kCfgASCommon;
        aliveSupervisionCfg0.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg0.minAliveIndications = kDefaultMinAliveIndications;
        aliveSupervisionCfg0.maxAliveIndications = kDefaultMaxAliveIndications;
        aliveSupervisionCfg0.isMinCheckDisabled = false;
        aliveSupervisionCfg0.isMaxCheckDisabled = false;
        aliveSupervisionCfg0.failedCyclesTolerance = 0;
        aliveSupervisionCfg0.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg0.cfgName_p, aliveSupervisionCfg0});

        supervision::AliveSupervisionCfg aliveSupervisionCfg1(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg1.cfgName_p = kCfgWithFailedCyclesToleranceEquals9;
        aliveSupervisionCfg1.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg1.minAliveIndications = kDefaultMinAliveIndications;
        aliveSupervisionCfg1.maxAliveIndications = kDefaultMaxAliveIndications;
        aliveSupervisionCfg1.isMinCheckDisabled = false;
        aliveSupervisionCfg1.isMaxCheckDisabled = false;
        aliveSupervisionCfg1.failedCyclesTolerance = 9;
        aliveSupervisionCfg1.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg1.cfgName_p, aliveSupervisionCfg1});

        supervision::AliveSupervisionCfg aliveSupervisionCfg2(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg2.cfgName_p = kCfgWithFailedCyclesToleranceEquals2;
        aliveSupervisionCfg2.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg2.minAliveIndications = kDefaultMinAliveIndications;
        aliveSupervisionCfg2.maxAliveIndications = kDefaultMaxAliveIndications;
        aliveSupervisionCfg2.isMinCheckDisabled = false;
        aliveSupervisionCfg2.isMaxCheckDisabled = false;
        aliveSupervisionCfg2.failedCyclesTolerance = 2;
        aliveSupervisionCfg2.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg2.cfgName_p, aliveSupervisionCfg2});

        supervision::AliveSupervisionCfg aliveSupervisionCfg3(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg3.cfgName_p = kCfgWithFailedCyclesToleranceEquals1;
        aliveSupervisionCfg3.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg3.minAliveIndications = kDefaultMinAliveIndications;
        aliveSupervisionCfg3.maxAliveIndications = kDefaultMaxAliveIndications;
        aliveSupervisionCfg3.isMinCheckDisabled = false;
        aliveSupervisionCfg3.isMaxCheckDisabled = false;
        aliveSupervisionCfg3.failedCyclesTolerance = 1;
        aliveSupervisionCfg3.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg3.cfgName_p, aliveSupervisionCfg3});

        supervision::AliveSupervisionCfg aliveSupervisionCfg4(ifappl::s_mockCheckpointObserverArray_p[0],
                                                              noActiveFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg4.cfgName_p = kCfgWithMinIndicationsCheckDisabled;
        aliveSupervisionCfg4.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg4.minAliveIndications = 10;
        aliveSupervisionCfg4.maxAliveIndications = kDefaultMaxAliveIndications;
        aliveSupervisionCfg4.isMinCheckDisabled = true;
        aliveSupervisionCfg4.isMaxCheckDisabled = false;
        aliveSupervisionCfg4.failedCyclesTolerance = 0;
        aliveSupervisionCfg4.checkpointBufferSize = 20;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg4.cfgName_p, aliveSupervisionCfg4});

        supervision::AliveSupervisionCfg aliveSupervisionCfg5(ifappl::s_mockCheckpointObserverArray_p[0],
                                                              noActiveFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg5.cfgName_p = kCfgWithMaxIndicationsCheckDisabled;
        aliveSupervisionCfg5.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg5.minAliveIndications = 3;
        aliveSupervisionCfg5.maxAliveIndications = 10;
        aliveSupervisionCfg5.isMinCheckDisabled = false;
        aliveSupervisionCfg5.isMaxCheckDisabled = true;
        aliveSupervisionCfg5.failedCyclesTolerance = 0;
        aliveSupervisionCfg5.checkpointBufferSize = 30;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg5.cfgName_p, aliveSupervisionCfg5});

        supervision::AliveSupervisionCfg aliveSupervisionCfg6(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg6.cfgName_p = kBoundaryCfgWithReferenceCycleSetToMax;
        aliveSupervisionCfg6.aliveReferenceCycle = toNS(600s);
        aliveSupervisionCfg6.minAliveIndications = kDefaultMinAliveIndications;
        aliveSupervisionCfg6.maxAliveIndications = kDefaultMaxAliveIndications;
        aliveSupervisionCfg6.isMinCheckDisabled = false;
        aliveSupervisionCfg6.isMaxCheckDisabled = false;
        aliveSupervisionCfg6.failedCyclesTolerance = 0;
        aliveSupervisionCfg6.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg6.cfgName_p, aliveSupervisionCfg6});

        supervision::AliveSupervisionCfg aliveSupervisionCfg7(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg7.cfgName_p = kBoundaryCfgWithFailedCyclesToleranceSetToMax;
        aliveSupervisionCfg7.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg7.minAliveIndications = kDefaultMinAliveIndications;
        aliveSupervisionCfg7.maxAliveIndications = kDefaultMaxAliveIndications;
        aliveSupervisionCfg7.isMinCheckDisabled = false;
        aliveSupervisionCfg7.isMaxCheckDisabled = false;
        aliveSupervisionCfg7.failedCyclesTolerance = UINT32_MAX;
        aliveSupervisionCfg7.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg7.cfgName_p, aliveSupervisionCfg7});

        supervision::AliveSupervisionCfg aliveSupervisionCfg8(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg8.cfgName_p = kBoundaryCfgWithAliveIndicationsSetToMax;
        aliveSupervisionCfg8.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg8.minAliveIndications = UINT32_MAX - 1;
        aliveSupervisionCfg8.maxAliveIndications = UINT32_MAX - 1;
        aliveSupervisionCfg8.isMinCheckDisabled = false;
        aliveSupervisionCfg8.isMaxCheckDisabled = false;
        aliveSupervisionCfg8.failedCyclesTolerance = 0;
        aliveSupervisionCfg8.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg8.cfgName_p, aliveSupervisionCfg8});

        supervision::AliveSupervisionCfg aliveSupervisionCfg9(ifappl::s_mockCheckpointObserverArray_p[4],
                                                              activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg9.cfgName_p = kBoundaryCfgWithAliveIndicationsSetToMin;
        aliveSupervisionCfg9.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg9.minAliveIndications = 1;
        aliveSupervisionCfg9.maxAliveIndications = 1;
        aliveSupervisionCfg9.isMinCheckDisabled = false;
        aliveSupervisionCfg9.isMaxCheckDisabled = false;
        aliveSupervisionCfg9.failedCyclesTolerance = 0;
        aliveSupervisionCfg9.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg9.cfgName_p, aliveSupervisionCfg9});

        supervision::AliveSupervisionCfg aliveSupervisionCfg10(ifappl::s_mockCheckpointObserverArray_p[4],
                                                               activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg10.cfgName_p = kBoundaryCfgWithReferenceCycleSetToMin;
        aliveSupervisionCfg10.aliveReferenceCycle = 1;  // 1ns
        aliveSupervisionCfg10.minAliveIndications = 1;
        aliveSupervisionCfg10.maxAliveIndications = 1;
        aliveSupervisionCfg10.isMinCheckDisabled = false;
        aliveSupervisionCfg10.isMaxCheckDisabled = false;
        aliveSupervisionCfg10.failedCyclesTolerance = 0;
        aliveSupervisionCfg10.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg10.cfgName_p, aliveSupervisionCfg10});

        supervision::AliveSupervisionCfg aliveSupervisionCfg12(ifappl::s_mockCheckpointObserverArray_p[4],
                                                               activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg12.cfgName_p = kCfgDisabledMinAliveIndicationsByTooling;
        aliveSupervisionCfg12.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg12.minAliveIndications = 0;
        aliveSupervisionCfg12.maxAliveIndications = 20;
        aliveSupervisionCfg12.isMinCheckDisabled = true;
        aliveSupervisionCfg12.isMaxCheckDisabled = false;
        aliveSupervisionCfg12.failedCyclesTolerance = 0;
        aliveSupervisionCfg12.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg12.cfgName_p, aliveSupervisionCfg12});

        supervision::AliveSupervisionCfg aliveSupervisionCfg13(ifappl::s_mockCheckpointObserverArray_p[4],
                                                               activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg13.cfgName_p = kCfgDisabledMaxAliveIndicationsByTooling;
        aliveSupervisionCfg13.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg13.minAliveIndications = 10;
        aliveSupervisionCfg13.maxAliveIndications = UINT32_MAX;
        aliveSupervisionCfg13.isMinCheckDisabled = false;
        aliveSupervisionCfg13.isMaxCheckDisabled = true;
        aliveSupervisionCfg13.failedCyclesTolerance = 1;
        aliveSupervisionCfg13.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({aliveSupervisionCfg13.cfgName_p, aliveSupervisionCfg13});

        supervision::AliveSupervisionCfg aliveSupervisionCfg14(ifappl::s_mockCheckpointObserverArray_p[4],
                                                               activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg14.cfgName_p = "";
        aliveSupervisionCfg14.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg14.minAliveIndications = 10;
        aliveSupervisionCfg14.maxAliveIndications = 16;
        aliveSupervisionCfg14.isMinCheckDisabled = false;
        aliveSupervisionCfg14.isMaxCheckDisabled = true;
        aliveSupervisionCfg14.failedCyclesTolerance = 0;
        aliveSupervisionCfg14.checkpointBufferSize = 50;

        aliveSupervisionCfgs.insert({kCfgASEmptyName, aliveSupervisionCfg14});

        supervision::AliveSupervisionCfg aliveSupervisionCfg15(ifappl::s_mockCheckpointObserverArray_p[4],
                                                               activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg15.cfgName_p = kCfgASLowerBoundaryBufferSize;
        aliveSupervisionCfg15.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg15.minAliveIndications = 10;
        aliveSupervisionCfg15.maxAliveIndications = 16;
        aliveSupervisionCfg15.isMinCheckDisabled = false;
        aliveSupervisionCfg15.isMaxCheckDisabled = true;
        aliveSupervisionCfg15.failedCyclesTolerance = 0;
        aliveSupervisionCfg15.checkpointBufferSize = 0;

        aliveSupervisionCfgs.insert({kCfgASLowerBoundaryBufferSize, aliveSupervisionCfg15});

        supervision::AliveSupervisionCfg aliveSupervisionCfg16(ifappl::s_mockCheckpointObserverArray_p[4],
                                                               activeFunctionGroupStateIds, refProcesses);
        aliveSupervisionCfg16.cfgName_p = kCfgASUpperBoundaryBufferSize;
        aliveSupervisionCfg16.aliveReferenceCycle = kDefaultARCycleDuration;
        aliveSupervisionCfg16.minAliveIndications = 10;
        aliveSupervisionCfg16.maxAliveIndications = 16;
        aliveSupervisionCfg16.isMinCheckDisabled = false;
        aliveSupervisionCfg16.isMaxCheckDisabled = true;
        aliveSupervisionCfg16.failedCyclesTolerance = 0;
        aliveSupervisionCfg16.checkpointBufferSize = UINT16_MAX;

        aliveSupervisionCfgs.insert({kCfgASUpperBoundaryBufferSize, aliveSupervisionCfg16});
    }
    void SetUp() override
    {
        EXPECT_CALL(*supervision::s_mockProcessStateTracker_p,
                    setMarkProcessActiveAt(ifexm::ProcessState::EProcState::running))
            .Times(::testing::AtLeast(1));
    }
    void TearDown() override
    {
        ASSERT_TRUE(testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
        ASSERT_TRUE(testing::Mock::VerifyAndClearExpectations(supervision::s_mockLocal_p));
        ASSERT_TRUE(testing::Mock::VerifyAndClearExpectations(supervision::s_mockProcessStateTracker_p));
        // s_mockCheckpointObserverArray_p is unused
    }
    ~Alive_UT_base_()
    {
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

    void expectProcessActivation(supervision::Alive& f_alive_r, std::chrono::milliseconds f_milliSec,
                                 ifexm::ProcessCfg::ProcessExecutionError f_processExecutionError =
                                     ifexm::ProcessCfg::kDefaultProcessExecutionError)
    {
        expectProcessActivation(f_alive_r, toNS(f_milliSec), f_processExecutionError);
    }

    void expectProcessActivation(supervision::Alive& f_alive_r, timers::NanoSecondType f_timestampNanoSec,
                                 ifexm::ProcessCfg::ProcessExecutionError f_processExecutionError =
                                     ifexm::ProcessCfg::kDefaultProcessExecutionError)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kActivation});
        expectProcessChange(f_alive_r, ifexm::ProcessState::EProcState::running, 10, f_timestampNanoSec,
                            f_processExecutionError);
    }

    void expectProcessDeactivation(supervision::Alive& f_alive_r, std::chrono::milliseconds f_milliSec)
    {
        expectProcessDeactivation(f_alive_r, toNS(f_milliSec));
    }

    void expectProcessDeactivation(supervision::Alive& f_alive_r, timers::NanoSecondType f_timestampNanoSec)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kDeactivation});
        expectProcessChange(f_alive_r, ifexm::ProcessState::EProcState::sigterm, 99, f_timestampNanoSec);
    }

    void expectProcessCrashAndRestart(supervision::Alive& f_alive_r, std::chrono::milliseconds f_milliSec)
    {
        sortedProcessEvents.push_back(
            {toNS(f_milliSec), supervision::ProcessStateTracker::EProcessChangeType::kNoChange});
        // In a productive system the crash and restart takes place in a different moment in time.
        // However for testing purposes current solution is sufficient, as timestamp is completely ignored anyways
        expectProcessChange(f_alive_r, ifexm::ProcessState::EProcState::off, 99, toNS(f_milliSec));

        sortedProcessEvents.push_back(
            {toNS(f_milliSec), supervision::ProcessStateTracker::EProcessChangeType::kRecoveredFromCrash});
        expectProcessChange(f_alive_r, ifexm::ProcessState::EProcState::running, 99, toNS(f_milliSec));
    }

    void expectProcessNoChange(supervision::Alive& f_alive_r, std::chrono::milliseconds f_milliSec)
    {
        expectProcessNoChange(f_alive_r, toNS(f_milliSec));
    }

    void expectProcessNoChange(supervision::Alive& f_alive_r, timers::NanoSecondType f_timestampNanoSec)
    {
        sortedProcessEvents.push_back(
            {f_timestampNanoSec, supervision::ProcessStateTracker::EProcessChangeType::kNoChange});
        expectProcessChange(f_alive_r, ifexm::ProcessState::EProcState::running, 10, f_timestampNanoSec);
    }

    void expectIgnoredProcessChange(supervision::Alive& f_alive_r)
    {
        expectProcessChange(f_alive_r, ifexm::ProcessState::EProcState::idle, 0, 0U);
    }

    void expectProcessChange(supervision::Alive& f_alive_r, ifexm::ProcessState::EProcState f_state, int16_t f_funGrpId,
                             std::chrono::milliseconds f_milliSec)
    {
        expectProcessChange(f_alive_r, f_state, f_funGrpId, toNS(f_milliSec));
    }

    void expectProcessChange(supervision::Alive& f_alive_r, ifexm::ProcessState::EProcState f_state, int16_t f_funGrpId,
                             timers::NanoSecondType f_timestampNanoSec,
                             ifexm::ProcessCfg::ProcessExecutionError f_processExecutionError =
                                 ifexm::ProcessCfg::kDefaultProcessExecutionError)
    {
        // Processes which are stopped, initiate it with sigterm, crashing processes send only off
        const auto isRelevant = ((f_state == ifexm::ProcessState::EProcState::running) ||
                                 (f_state == ifexm::ProcessState::EProcState::sigterm) ||
                                 (f_state == ifexm::ProcessState::EProcState::off));
        EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).Times(1).WillOnce(Return(f_state));
        if (isRelevant)
        {
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(1).WillOnce(Return(f_funGrpId));
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getProcessExecutionError())
                .Times(1)
                .WillOnce(Return(f_processExecutionError));
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(1).WillOnce(Return(f_timestampNanoSec));
        }
        EXPECT_CALL(*supervision::s_mockProcessStateTracker_p, isProcessStateRelevant(_)).WillOnce(Return(isRelevant));

        f_alive_r.updateData(*ifexm::s_mockProcessState_p);
    }

    void expectCheckpointUpdate(supervision::Alive& f_alive_r, uint32_t f_amount, EData f_data,
                                std::chrono::milliseconds f_startMilliSec, std::chrono::milliseconds f_delayMilliSec)
    {
        expectCheckpointUpdate(f_alive_r, f_amount, f_data, toNS(f_startMilliSec), toNS(f_delayMilliSec));
    }

    void expectCheckpointUpdate(supervision::Alive& f_alive_r, uint32_t f_amount, EData f_data, uint64_t f_startNanoSec,
                                uint64_t f_delayNanoSec)
    {
        timers::mockReturnValueGetMonotonicSystemClock = f_startNanoSec;
        uint64_t currentTimestamp = f_startNanoSec;

        EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getDataLossEvent())
            .Times(f_amount)
            .WillRepeatedly(Return(f_data == EData::data_loss));

        for (uint32_t repeat{0}; repeat < f_amount; repeat++)
        {
            EXPECT_CALL(ifappl::s_mockCheckpointObserverArray_p[0], getTimestamp())
                .WillRepeatedly(Return(currentTimestamp));

            f_alive_r.updateData(ifappl::s_mockCheckpointObserverArray_p[0]);
            currentTimestamp += f_delayNanoSec;
        }
    }

    void expectEvaluation(std::chrono::milliseconds f_milliseconds, EData f_data = EData::no_data_loss)
    {
        expectEvaluation(toNS(f_milliseconds), f_data);
    }

    void expectEvaluation(timers::NanoSecondType f_timestampNanoSec, EData f_data = EData::no_data_loss)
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

        timers::mockReturnValueGetMonotonicSystemClock = f_timestampNanoSec;
    }

    // This method separates updateData expectations for looped failures
    void expectUpdateData(uint16_t f_numUpdateData)
    {
        if (f_numUpdateData > 0)
        {
            EXPECT_CALL(*supervision::s_mockLocal_p, updateData(_)).Times(f_numUpdateData);
        }
    }

    std::vector<std::string> convertToLogMessage(EStatus f_status)
    {
        switch (f_status)
        {
            case EStatus::deactivated:
                return {"DEBUG", "DEACTIVATED"};
            case EStatus::failed:
                return {"WARNING", "FAILED"};
            case EStatus::expired:
                return {"EXPIRED"};  // Switch to expired could be an error case, logged with ERROR priority or a valid
                                     // case, logged with WARNING priority, so logging priority is not checked here
            case EStatus::ok:
                return {"INFO", "OK"};
            default:
                throw std::runtime_error("Unknown status");
        }
    }

    std::size_t countStatusChanges(ara::core::Vector<EStatus> f_statusList)
    {
        std::size_t previousStatus = -1;
        std::size_t count{0};

        for (auto& status : f_statusList)
        {
            if (previousStatus != static_cast<std::size_t>(status))
            {
                ++count;
            }
            else if (status != EStatus::failed)
            {
                // This should be only needed to be checked for EStatus::failed
                // because of failed cycle tolerance, resp. "switched to FAILED" and "next cycle FAILED".
                // For other status types, this is an error in the test itself
                throw std::runtime_error("Invalid status list given");
            }
            previousStatus = static_cast<std::size_t>(status);
        }
        return count;
    }

    void evaluateSupervisionStatus(supervision::Alive& f_alive_r, ara::core::Vector<EStatus> f_statusList,
                                   timers::NanoSecondType f_timestampNanoSec, bool newStatus = true)
    {
        std::vector<std::vector<std::string>> stringList = {};
        for (auto& status : f_statusList)
        {
            stringList.push_back(convertToLogMessage(status));
        }

        if ((f_statusList.size() > 0) &&
            !(f_statusList.size() == 1 && !newStatus))  // if supervision remains in same state no updateData is called
        {
            expectUpdateData(static_cast<uint16_t>(countStatusChanges(f_statusList)));
        }

        logCheck.capture();
        f_alive_r.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        if (newStatus)
        {
            logCheck.expectLogs(__LINE__, stringList, true);
        }
        else
        {
            logCheck.expectLogs(__LINE__, {});
        }
        const EStatus lastStatus = f_statusList.back();
        ASSERT_EQ(f_alive_r.getStatus(), lastStatus);
        ASSERT_EQ(f_alive_r.getTimestamp(), f_timestampNanoSec);

        ASSERT_TRUE(testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
        ASSERT_TRUE(testing::Mock::VerifyAndClearExpectations(supervision::s_mockLocal_p));
        ASSERT_TRUE(testing::Mock::VerifyAndClearExpectations(supervision::s_mockProcessStateTracker_p));
    }

    void evaluateSupervisionStatus(supervision::Alive& f_alive_r, ara::core::Vector<EStatus> f_statusList,
                                   std::chrono::milliseconds f_millis, bool newStatus = true)
    {
        evaluateSupervisionStatus(f_alive_r, f_statusList, toNS(f_millis), newStatus);
    }

    std::unique_ptr<ifexm::MockProcessState> processState_p;
    ara::core::Vector<ifexm::ProcessState*> refProcesses;
    ara::core::Vector<int16_t> activeFunctionGroupStateId{10};
    ara::core::Vector<int16_t> activeFunctionGroupStateIds{10, 42};
    ara::core::Vector<int16_t> noActiveFunctionGroupStateIds{};
    ara::core::Map<std::string, supervision::AliveSupervisionCfg> aliveSupervisionCfgs;

    // Process event vector contains pairs of <timestamp, process_change_type>
    ara::core::Vector<std::pair<timers::NanoSecondType, supervision::ProcessStateTracker::EProcessChangeType>>
        sortedProcessEvents;

    test::LogCheck logCheck;
};
using Alive_UT_base = Alive_UT_base_<supervision::Alive>;

template <class T = supervision::Alive>
struct AliveSupervisionWrapper
{
    T as;
    const bosch::vrte::saf::timers::NanoSecondType refCycleInNs{};
    const std::chrono::milliseconds refCycleInMs{};
    const uint16_t checkpointBufferSize{};
    const uint32_t failedCyclesTolerance{};
    bosch::vrte::saf::timers::NanoSecondType lastEvaluationTS{0U};
};

/// @brief Fixture for testing transitions from deactivated to any other status
template <class T = supervision::Alive>
class Alive_UT_Status_deactivated_ : public Alive_UT_base_<T>
{
public:
    Alive_UT_Status_deactivated_() : Alive_UT_base_<T>()
    {
    }

    AliveSupervisionWrapper<T> SetUp(const char* f_configName)
    {
        auto cfg = Alive_UT_base_<T>::aliveSupervisionCfgs.at(f_configName);
        T aliveSupervision(cfg);
        aliveSupervision.attachObserver(*supervision::s_mockLocal_p);
        return {std::move(aliveSupervision), cfg.aliveReferenceCycle,   toMS(cfg.aliveReferenceCycle),
                cfg.checkpointBufferSize,    cfg.failedCyclesTolerance, 0U};
    }
};
using Alive_UT_Status_deactivated = Alive_UT_Status_deactivated_<supervision::Alive>;

/// @brief Fixture for testing transitions from ok to any other status
template <class T = supervision::Alive>
class Alive_UT_Status_ok_ : public Alive_UT_Status_deactivated_<T>
{
public:
    Alive_UT_Status_ok_() : Alive_UT_Status_deactivated_<T>()
    {
    }

    bosch::vrte::saf::timers::NanoSecondType evaluateCurrentState(
        supervision::Alive& f_alive_r, std::chrono::milliseconds f_timestampOfProcessActivation)
    {
        bosch::vrte::saf::timers::NanoSecondType evaluationTs = toNS(f_timestampOfProcessActivation);
        Alive_UT_base_<T>::expectEvaluation(evaluationTs + 1);
        Alive_UT_base_<T>::evaluateSupervisionStatus(f_alive_r, {EStatus::ok}, evaluationTs);
        return evaluationTs;
    }

    AliveSupervisionWrapper<T> SetUp(const char* f_configName, std::chrono::milliseconds f_timestampOfProcessActivation,
                                     ifexm::ProcessCfg::ProcessExecutionError f_processExecutionError =
                                         ifexm::ProcessCfg::kDefaultProcessExecutionError,
                                     bool f_evaluateCurrentState = false)
    {
        AliveSupervisionWrapper<T> asWrapper = Alive_UT_Status_deactivated_<T>::SetUp(f_configName);
        Alive_UT_base_<T>::expectProcessActivation(asWrapper.as, f_timestampOfProcessActivation,
                                                   f_processExecutionError);

        if (f_evaluateCurrentState)  // if enabled, it eases parameterized tests
        {
            asWrapper.lastEvaluationTS = evaluateCurrentState(asWrapper.as, f_timestampOfProcessActivation);
        }
        return asWrapper;
    }
};
using Alive_UT_Status_ok = Alive_UT_Status_ok_<supervision::Alive>;

/// @brief Fixture for testing transitions from expired to any other status
template <class T = supervision::Alive>
class Alive_UT_Status_expired_or_failed_ : public Alive_UT_Status_ok_<T>
{
public:
    Alive_UT_Status_expired_or_failed_() : Alive_UT_Status_ok_<T>()
    {
    }

    bosch::vrte::saf::timers::NanoSecondType evaluateCurrentState(
        supervision::Alive& f_alive_r, std::chrono::milliseconds f_timestampOfProcessActivation,
        std::chrono::milliseconds f_aliveReferenceCycle, EStatus f_status)
    {
        bosch::vrte::saf::timers::NanoSecondType evaluationTs =
            toNS(f_timestampOfProcessActivation + f_aliveReferenceCycle);
        Alive_UT_base_<T>::expectEvaluation((evaluationTs + 1));
        Alive_UT_base_<T>::evaluateSupervisionStatus(f_alive_r, {f_status}, evaluationTs);
        return evaluationTs;
    }

    AliveSupervisionWrapper<T> SetUp(const char* f_configName, std::chrono::milliseconds f_timestampOfProcessActivation,
                                     bool f_evaluateCurrentState = false)
    {
        AliveSupervisionWrapper<T> asWrapper =
            Alive_UT_Status_ok_<T>::SetUp(f_configName, f_timestampOfProcessActivation,
                                          ifexm::ProcessCfg::kDefaultProcessExecutionError, f_evaluateCurrentState);

        // Sending no checkpoints in first reference cycle leads to switch to failed or expired, depending on
        // failedCyclesTolerance in the configuration
        // if f_evaluateCurrentState is false, this has to be evaluated in test itself

        if (f_evaluateCurrentState)
        {
            EStatus status = (asWrapper.failedCyclesTolerance > 0) ? EStatus::failed : EStatus::expired;
            asWrapper.lastEvaluationTS =
                evaluateCurrentState(asWrapper.as, f_timestampOfProcessActivation, asWrapper.refCycleInMs, status);
        }
        else
        {
            // evaluate former state
            asWrapper.lastEvaluationTS =
                Alive_UT_Status_ok_<T>::evaluateCurrentState(asWrapper.as, f_timestampOfProcessActivation);
        }
        return asWrapper;
    }
};
using Alive_UT_Status_expired_or_failed = Alive_UT_Status_expired_or_failed_<supervision::Alive>;

constexpr std::chrono::milliseconds kDefaultTSOfProcessActivation = 9ms;
constexpr timers::NanoSecondType kDefaultTSOfProcessActivationInNs = toNS(kDefaultTSOfProcessActivation);

template <class T = supervision::Alive>
class Alive_UT_ParameterizedState_
    : public Alive_UT_Status_expired_or_failed_<T>,
      public ::testing::WithParamInterface<std::tuple<supervision::Alive::EStatus, const char*, timers::NanoSecondType>>
{
public:
    AliveSupervisionWrapper<T> SetUpInState(
        supervision::Alive::EStatus startState, const char* f_configName,
        std::chrono::milliseconds f_timestampOfProcessActivation = kDefaultTSOfProcessActivation,
        bool f_evaluateCurrentState = false,
        ifexm::ProcessCfg::ProcessExecutionError f_processExecutionError =
            ifexm::ProcessCfg::kDefaultProcessExecutionError)
    {
        switch (startState)
        {
            case supervision::Alive::EStatus::deactivated:
                // Evaluation of current state makes no sense when in status deactivated, as it is the initial state
                // anyways - ignore parameter
                return Alive_UT_Status_deactivated_<T>::SetUp(f_configName);
            case supervision::Alive::EStatus::ok:
                return Alive_UT_Status_ok_<T>::SetUp(f_configName, f_timestampOfProcessActivation,
                                                     f_processExecutionError, f_evaluateCurrentState);
            case supervision::Alive::EStatus::expired:
            case supervision::Alive::EStatus::failed:
                return Alive_UT_Status_expired_or_failed_<T>::SetUp(f_configName, f_timestampOfProcessActivation,
                                                                    f_evaluateCurrentState);
            default:
                throw std::runtime_error("Unknown status");
        }
    }

    void evaluateSupervisionStatus(supervision::Alive& f_alive_r, EStatus status,
                                   timers::NanoSecondType f_timestampNanoSec)
    {
        Alive_UT_base_<T>::evaluateSupervisionStatus(f_alive_r, {status}, f_timestampNanoSec,
                                                     status != supervision::Alive::EStatus::deactivated);
    }
};

using Alive_UT_ParameterizedState = Alive_UT_ParameterizedState_<supervision::Alive>;

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify alive supervision stays in same state for subsequent evaluations without data**
///
/// _`VerifyASNoopOperation`
///
/// ========= ================================================== ============== ======================
/// Test Step Description                                        Initial Status Expected final status
/// ========= ================================================== ============== ======================
///   Setup   Used configuration `CfgASCommon`_, only in
///           third run `CfgWithFailedCyclesToleranceEquals9`_
///           is used
///     1     Move alive supervision to start state
///     2     Evaluate alive supervision at two timestamps
///           within one alive reference cycle
///           without reporting any data:
///           Test Run 1                                          Deactivated    Deactivated
///           Test Run 2                                          Ok             Ok
///           Test Run 3                                          Failed         Failed
///           Test Run 4                                          Expired        Expired
/// ========= ================================================== ============== ======================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(Alive_UT_ParameterizedState, VerifyASNoopOperation)
{
    // #1
    EStatus startState = std::get<0>(GetParam());
    auto asWrapper = SetUpInState(startState, std::get<1>(GetParam()));
    const timers::NanoSecondType kTimestampOffset = std::get<2>(GetParam());
    expectEvaluation(kTimestampOffset);
    evaluateSupervisionStatus(asWrapper.as, startState, kTimestampOffset);
    // #2
    ASSERT_THAT(asWrapper.as.getStatus(), ::testing::Eq(startState));
    asWrapper.as.evaluate(kTimestampOffset + 1000);
    ASSERT_THAT(asWrapper.as.getStatus(), ::testing::Eq(startState));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify shared memory overflow in all supervision states**
///
/// _`VerifyASSharedMemoryOverflow`
///
/// ========= ================================================== ============== ================================
/// Test Step Description                                        Initial Status Expected final status
/// ========= ================================================== ============== ================================
///   Setup   Used configuration `CfgASCommon`_, only in
///           third run `CfgWithFailedCyclesToleranceEquals9`_
///           is used
///     1     Move alive supervision to start state
///     2     Report shared memory overflow event
///     3     Evaluate alive supervision:
///           Test Run 1                                          Deactivated    Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 2                                          Ok             Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 3                                          Failed         Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 4                                          Expired        Expired
/// ========= ================================================== ============== ================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(Alive_UT_ParameterizedState, VerifySharedMemoryOverflow)
{
    // #1
    EStatus startState = std::get<0>(GetParam());
    auto asWrapper = SetUpInState(startState, std::get<1>(GetParam()));
    const timers::NanoSecondType kTimestampOffset = std::get<2>(GetParam());
    expectEvaluation(kTimestampOffset);
    evaluateSupervisionStatus(asWrapper.as, startState, kTimestampOffset);

    // #2
    expectCheckpointUpdate(asWrapper.as, 1, EData::data_loss, toMS(kTimestampOffset) + 1ms, 0ms);
    const timers::NanoSecondType kEvaluationTimestamp = kTimestampOffset + toNS(1ms);
    expectEvaluation(kEvaluationTimestamp, EData::data_loss);

    // #3
    if (startState != EStatus::expired)
    {
        expectUpdateData(1U);
        logCheck.capture();
        asWrapper.as.evaluate(kEvaluationTimestamp);
        logCheck.expectLog(__LINE__, {"ERROR", "EXPIRED", "shared memory overflow"});
        ASSERT_THAT(asWrapper.as.getProcessExecutionError(),
                    ::testing::Eq(ifexm::ProcessCfg::kDefaultProcessExecutionError));
    }
    else  // No log entries when already in state expired
    {
        asWrapper.as.evaluate(kEvaluationTimestamp);
    }

    ASSERT_THAT(asWrapper.as.getStatus(), ::testing::Eq(EStatus::expired));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify history buffer overflow via checkpoint report in all supervision states**
///
/// _`VerifyASHistoryBufferOverflow_viaCheckpointReport`
///
/// ========= ================================================== ============== ======================
/// Test Step Description                                        Initial Status Expected final status
/// ========= ================================================== ============== ======================
///   Setup   Used configuration `CfgASCommon`_, only in
///           third run `CfgWithFailedCyclesToleranceEquals9`_
///           is used
///     1     Move alive supervision to start state
///     2     Report more checkpoints than history buffer
///           size
///     3     Evaluate alive supervision:
///           Test Run 1                                          Deactivated    Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 2                                          Ok             Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 3                                          Failed         Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 4                                          Expired        Expired
/// ========= ================================================== ============== ======================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(Alive_UT_ParameterizedState, VerifyHistoryBufferOverflow_viaCheckpointReport)
{
    // #1
    EStatus startState = std::get<0>(GetParam());
    auto asWrapper = SetUpInState(startState, std::get<1>(GetParam()));
    const timers::NanoSecondType kTimestampOffset = std::get<2>(GetParam());
    expectEvaluation(kTimestampOffset);
    evaluateSupervisionStatus(asWrapper.as, {startState}, kTimestampOffset);

    // #2
    expectCheckpointUpdate(asWrapper.as, asWrapper.checkpointBufferSize + 1, EData::no_data_loss,
                           toMS(kTimestampOffset) + 1ms, 1ms);
    const timers::NanoSecondType kEvaluationTimestamp =
        kTimestampOffset + (asWrapper.checkpointBufferSize + 1) * toNS(1ms);
    expectEvaluation(kEvaluationTimestamp, EData::data_loss);

    // #3
    if (startState != EStatus::expired)
    {
        expectUpdateData(1U);
        logCheck.capture();
        asWrapper.as.evaluate(kEvaluationTimestamp);
        logCheck.expectLog(__LINE__, {"ERROR", "EXPIRED", "due to buffer overflow"}, true);
        ASSERT_THAT(asWrapper.as.getProcessExecutionError(),
                    ::testing::Eq(ifexm::ProcessCfg::kDefaultProcessExecutionError));
    }
    else  // No log entries when already in state expired
    {
        asWrapper.as.evaluate(kEvaluationTimestamp);
    }
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify history buffer overflow via process state report in all supervision states**
///
/// _`VerifyASHistoryBufferOverflow_viaProcessStateReport`
///
/// ========= ================================================== ============== ======================
/// Test Step Description                                        Initial Status Expected final status
/// ========= ================================================== ============== ======================
///   Setup   Used configuration `CfgCommon`_
///     1     Move alive supervision to start state
///     2     Report more process states than history buffer
///           size
///     3     Evaluate alive supervision:
///           Test Run 1                                          Deactivated    Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 2                                          Ok             Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 3                                          Failed         Expired,
///                                                                              ProcessExecutionError=
///                                                                              kDefaultProcessExecutionError
///           Test Run 4                                          Expired        Expired
/// ========= ================================================== ============== ======================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(Alive_UT_ParameterizedState, VerifyHistoryBufferOverflow_viaProcessStateReport)
{
    // #1
    EStatus startState = std::get<0>(GetParam());
    auto asWrapper = SetUpInState(startState, std::get<1>(GetParam()));
    const timers::NanoSecondType kTimestampOffset = std::get<2>(GetParam());
    expectEvaluation(kTimestampOffset);
    evaluateSupervisionStatus(asWrapper.as, startState, kTimestampOffset);
    timers::NanoSecondType timestamp = kTimestampOffset;

    // #2
    for (int i = 0; i < asWrapper.checkpointBufferSize + 1; i++)
    {
        timestamp += 1;
        expectProcessActivation(asWrapper.as, timestamp);
    }
    timestamp += 1;
    expectEvaluation(timestamp, EData::data_loss);

    // #3
    if (startState != EStatus::expired)
    {
        expectUpdateData(1U);
        logCheck.capture();
        asWrapper.as.evaluate(timestamp);
        logCheck.expectLog(__LINE__, {"ERROR", "EXPIRED", "due to buffer overflow"}, true);
        ASSERT_THAT(asWrapper.as.getProcessExecutionError(),
                    ::testing::Eq(ifexm::ProcessCfg::kDefaultProcessExecutionError));
    }
    else  // No log entries when already in state expired
    {
        asWrapper.as.evaluate(timestamp);
    }
}

const std::vector<std::tuple<supervision::Alive::EStatus, const char*, timers::NanoSecondType>>
    s_kTestTuples_for_various_overflow_tests{
        {{/*status*/ supervision::Alive::EStatus::deactivated,
          /*config name*/ kCfgASCommon,
          /*evaluation timestamp offset*/ 0U},
         {/*status*/ supervision::Alive::EStatus::ok,
          /*config name*/ kCfgDisabledMinAliveIndicationsByTooling,
          /*evaluation timestamp offset*/ kDefaultTSOfProcessActivationInNs},
         {/*status*/ supervision::Alive::EStatus::failed,
          /*config name*/ kCfgWithFailedCyclesToleranceEquals9,
          /*evaluation timestamp offset*/ kDefaultTSOfProcessActivationInNs + kDefaultARCycleDuration},
         {/*status*/ supervision::Alive::EStatus::expired,
          /*config name*/ kCfgASCommon,
          /*evaluation timestamp offset*/ kDefaultTSOfProcessActivationInNs + kDefaultARCycleDuration}}};

INSTANTIATE_TEST_CASE_P(TestingForAllAliveStates, Alive_UT_ParameterizedState,
                        ::testing::ValuesIn(s_kTestTuples_for_various_overflow_tests),
                        [](const ::testing::TestParamInfo<Alive_UT_ParameterizedState::ParamType>& info)
                        {
                            const std::string name =
                                "InitialState_" + std::to_string(static_cast<int>(std::get<0>(info.param)));
                            return name;
                        });

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the config name is correctly copied**
///
/// _`ASConfigNameIsCorrectlyCopied`
///
/// ========= ================================================================= ===================
/// Test Step         Description                                               Expected value
///                                                                             of getConfigName()
/// ========= ================================================================= ===================
///     1      Alive supervision created with config `CfgASCommon`_               "CfgASCommon"
///     2      Alive supervision created with config `CfgASEmptyName`_            ""
/// ========= ================================================================= ===================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, ASConfigNameIsCorrectlyCopied)
{
    // #1
    auto cfg0 = aliveSupervisionCfgs.at(kCfgASCommon);
    supervision::Alive aliveSupervision0(cfg0);
    ASSERT_THAT(aliveSupervision0.getConfigName(), ::testing::StrEq("CfgASCommon"));

    // #2
    auto cfg1 = aliveSupervisionCfgs.at(kCfgASEmptyName);
    supervision::Alive aliveSupervision1(cfg1);
    ASSERT_THAT(aliveSupervision1.getConfigName(), ::testing::StrEq(""));
}

class Alive_UT_Param_ProcessExecutionError
    : public Alive_UT_Status_deactivated,
      public ::testing::WithParamInterface<ifexm::ProcessCfg::ProcessExecutionError>
{
};

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that the processExecutionError is correctly retrieved from the ProcessState**
///
/// _`UpdatesProcessExecutionError_fromProcessState`
///
/// ========= ================================================================= ==============================
/// Test Step Description                                                       Expected value of
///                                                                             getProcessExecutionError()
/// ========= ================================================================= ==============================
///   Setup   Alive supervision created with config `CfgASCommon`_
///     1     Verify initial value of ProcessExecutionError                     kDefaultProcessExecutionError
///     2     Send process activation with different processExecutionErrors
///           {0, 1, 55, UINT32_MAX-1, UINT32_MAX} (parameterized test)         kDefaultProcessExecutionError
///     3     Make the supervision move to EXPIRED state                        The processExecutionError
///                                                                             that was set in step 2
/// ========= ================================================================= ==============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(Alive_UT_Param_ProcessExecutionError, UpdatesProcessExecutionError_fromProcessState)
{
    // #Setup
    auto cfg0 = aliveSupervisionCfgs.at(kCfgASCommon);
    supervision::Alive aliveSupervision(cfg0);
    aliveSupervision.attachObserver(*supervision::s_mockLocal_p);
    const auto processExecutionError = GetParam();

    // Step 1: Verify initial state
    ASSERT_EQ(aliveSupervision.getStatus(), EStatus::deactivated);
    ASSERT_EQ(aliveSupervision.getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // Step 2: Supervised Process activeFG[0] kRunning
    expectProcessActivation(aliveSupervision, 9ms, processExecutionError);
    expectEvaluation(10ms);
    evaluateSupervisionStatus(aliveSupervision, {EStatus::ok}, 9ms);
    ASSERT_EQ(aliveSupervision.getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // Step 3: Supervision moves to Expired, process execution error is set
    expectEvaluation(110ms);
    evaluateSupervisionStatus(aliveSupervision, {EStatus::expired}, 109ms);
    ASSERT_EQ(aliveSupervision.getProcessExecutionError(), processExecutionError);
}

INSTANTIATE_TEST_CASE_P(TestingMinMaxProcessExecutionError, Alive_UT_Param_ProcessExecutionError,
                        ::testing::Values(0, 1, 55, UINT32_MAX - 1, UINT32_MAX),
                        [](const ::testing::TestParamInfo<Alive_UT_Param_ProcessExecutionError::ParamType>& info)
                        {
                            const std::string name = "ProcessExecutionError_" + std::to_string(info.param);
                            return name;
                        });

class AliveWithAbilityToCallSwitchToExpired : public supervision::Alive
{
public:
    AliveWithAbilityToCallSwitchToExpired(supervision::AliveSupervisionCfg& f_config) : Alive(f_config)
    {
    }

    void switchToExpiredWrapper() noexcept(true)
    {
        switchToExpired(supervision::Alive::EReason::kDataLoss);
    }
};

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss logging in unknown data loss case**
///
/// _`VerifyLoggingInUnknownDataLossCase`
///
/// ========= ================================================================= =============================
/// Test Step         Description                                               Expected log
/// ========= ================================================================= =============================
///   Setup   Use configuration `CfgASCommon`_                                  Deactivated
///     1      Alive supervision set to expired via call to private method      logs "unknown data loss case"
/// ========= ================================================================= =============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, VerifyLoggingInUnknownDataLossCase)
{
    auto cfg0 = aliveSupervisionCfgs.at(kCfgASCommon);
    AliveWithAbilityToCallSwitchToExpired aliveSupervision0(cfg0);

    logCheck.capture();
    aliveSupervision0.switchToExpiredWrapper();
    logCheck.expectLogs(__LINE__, {{"ERROR", "EXPIRED", "unknown data loss case"}}, false);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss event from history buffer overflow with minimal buffer size**
///
/// | _`VerifyASHistoryBufferOverflow_WithMinimalBufferSize`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027`
///
/// ========= ==================================================================== ====================
/// Test Step Description                                                          Expectation
/// ========= ==================================================================== ====================
///   Setup   Use configuration `CfgASLowerBoundaryBufferSize`_ (buffer size = 0)     Deactivated
///     1     Report activation event
///     2     Evaluate()                                                            EXPIRED, History
///                                                                                 Buffer overflow
/// ========= ==================================================================== ====================
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, VerifyASHistoryBufferOverflow_WithMinimalBufferSize)
{
    // # 1
    constexpr auto k_ProcessActivationTs = 9ms;
    // Supervision will move to expired immediately in SetUp function, as no place to store
    // process activation event is available. So no ok status as the name of the fixture suggests
    auto asWrapper = SetUp(kCfgASLowerBoundaryBufferSize, k_ProcessActivationTs);

    expectCheckpointUpdate(asWrapper.as, 1, EData::data_loss, 10ms, 10ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs + 1), EData::data_loss);
    expectUpdateData(1U);

    // # 2
    logCheck.capture();
    asWrapper.as.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLog(__LINE__, {"ERROR", "EXPIRED", "buffer overflow"}, false);

    ASSERT_EQ(asWrapper.as.getStatus(), EStatus::expired);
    ASSERT_EQ(asWrapper.as.getTimestamp(), 0);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss event from history buffer overflow with maximal buffer size**
///
/// | _`VerifyASHistoryBufferOverflow_WithMaximalBufferSize`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027`
///
/// ========= ======================================================================== ====================
/// Test Step Description                                                              Expectation
/// ========= ======================================================================== ====================
///   Setup   Use configuration `CfgASUpperBoundaryBufferSize`_                          OK
///           (buffer size = UINT16_MAX)
///     1     Report activation event
///     2     Report UINT16_MAX checkpoints
///     3     Evaluate()                                                               EXPIRED, History
///                                                                                    Buffer overflow
/// ========= ======================================================================== ====================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, VerifyASHistoryBufferOverflow_WithMaximalBufferSize)
{
    // Setup & #1
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgASUpperBoundaryBufferSize, k_ProcessActivationTs);
    const std::uint16_t bufferSize = aliveSupervisionCfgs.at(kCfgASUpperBoundaryBufferSize).checkpointBufferSize;
    expectEvaluation(k_ProcessActivationTs);
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, k_ProcessActivationTs);

    // #2
    expectCheckpointUpdate(asWrapper.as, bufferSize, EData::no_data_loss, 10ms, 0ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs + 1), EData::data_loss);
    expectUpdateData(1U);

    // #3
    logCheck.capture();
    asWrapper.as.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLog(__LINE__, {"ERROR", "EXPIRED", "buffer overflow"});
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting no indications stays in ok status, while the min boundary check is disabled**
///
/// | _`Reporting_no_indications_with_disabled_min_check_stays_in_ok_status`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///   Setup    Used configuration `CfgDisabledMinAliveIndicationsByTooling`_         Ok
///    1       Report no indications                         ,                       Ok             refCycleEnd:109ms
///            while minimum check is disabled
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, Reporting_no_indications_with_disabled_min_check_stays_in_ok_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgDisabledMinAliveIndicationsByTooling, k_ProcessActivationTs);

    // No min boundary check enabled in configurationReport min boundary - 1 indications (5 < minAliveIndications
    // (==6))
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs + 1));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, k_ProcessActivationTs + asWrapper.refCycleInMs);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting min boundary - 1 indications lead to expired status**
///
/// | _`ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_under_boundary_lead_to_expired_status`
/// | :need:`ASWS_HM_00074`
/// | :need:`TPS_MANI_03508`
///
/// ========== ===================================================================== ============== ================= ==========================
/// Test Step  Description                                                           Expected value Expected value    Expected value of
///                                                                                  of getStatus() of getTimestamp() getProcessExecutionError()
/// ========== ===================================================================== ============== ================= ==========================
///  Setup     Used configuration `CfgASCommon`_                                     OK
///     1      Report min boundary - 1 indications within the reference cycle        Expired        refCycleEnd:109ms 55
///            (process activation:9ms, process state processExecutionError 55)
/// ========== ===================================================================== ============== ================= ==========================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok,
       ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_under_boundary_lead_to_expired_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    constexpr ifexm::ProcessCfg::ProcessExecutionError processExecError = 55U;
    auto asWrapper = SetUp(kCfgASCommon, k_ProcessActivationTs, processExecError);

    // Report min boundary - 1 indications (5 < minAliveIndications (==6))
    expectCheckpointUpdate(asWrapper.as, 5, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs + 1));

    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok, EStatus::expired},
                              k_ProcessActivationTs + asWrapper.refCycleInMs);
    ASSERT_THAT(asWrapper.as.getProcessExecutionError(), ::testing::Eq(processExecError));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify crash recovering out of expired state**
///
/// | _`Process_restart_after_crash_leads_from_expired_to_ok_status`
/// | :need:`ASWS_HM_00074`
/// | :need:`TPS_MANI_03508`
///
/// ========== ===================================================================== ================= =================
/// Test Step  Description                                                           Expected value    Expected value
///                                                                                  of getStatus()    of getTimestamp()
/// ========== ===================================================================== ================= =================
///  Setup     Used configuration `CfgASCommon`_                                     Expired
///     1      Crash and restart process                                             Deactivated -> OK refCycleEnd:110ms
///            (process activation:9ms)
/// ========== ===================================================================== ================= =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_expired_or_failed, Process_restart_after_crash_leads_from_expired_to_ok_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgASCommon, k_ProcessActivationTs);
    // Let process crash in second reference cycle
    expectProcessCrashAndRestart(asWrapper.as, asWrapper.refCycleInMs + k_ProcessActivationTs + 1ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + 2 * asWrapper.refCycleInNs + 1));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::expired, EStatus::deactivated, EStatus::ok},
                              asWrapper.refCycleInMs + k_ProcessActivationTs + 1ms);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify crash recovering out of failed state**
///
/// | _`Process_restart_after_crash_leads_from_failed_to_ok_status`
/// | :need:`ASWS_HM_00074`
/// | :need:`TPS_MANI_03508`
///
/// ========== ===================================================================== ================= =================
/// Test Step  Description                                                           Expected value    Expected value
///                                                                                  of getStatus()    of getTimestamp()
/// ========== ===================================================================== ================= =================
///  Setup     Used configuration `CfgWithFailedCyclesToleranceEquals9`_             Failed
///     1      Crash and restart process                                             Deactivated -> OK refCycleEnd:110ms
///            (process activation:9ms)
/// ========== ===================================================================== ================= =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_expired_or_failed, Process_restart_after_crash_leads_from_failed_to_ok_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgWithFailedCyclesToleranceEquals9, k_ProcessActivationTs);
    // Let process crash in second reference cycle
    expectProcessCrashAndRestart(asWrapper.as, asWrapper.refCycleInMs + 10ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + 2 * asWrapper.refCycleInNs + 1));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::failed, EStatus::deactivated, EStatus::ok},
                              asWrapper.refCycleInMs + 10ms);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify crash recovering out of ok state**
///
/// | _`Process_restart_after_crash_leads_to_ok_status`
/// | :need:`ASWS_HM_00074`
/// | :need:`TPS_MANI_03508`
///
/// ========== ===================================================================== ================= =================
/// Test Step  Description                                                           Expected value    Expected value
///                                                                                  of getStatus()    of getTimestamp()
/// ========== ===================================================================== ================= =================
///  Setup     Used configuration `CfgASCommon`_                                     Ok
///     1      Crash and restart process                                             Deactivated -> OK refCycleEnd:110ms
///            (process activation:9ms)
/// ========== ===================================================================== ================= =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, Process_restart_after_crash_leads_to_ok_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgASCommon, k_ProcessActivationTs);

    // Report min boundary
    expectCheckpointUpdate(asWrapper.as, 6, EData::no_data_loss, 10ms, 10ms);

    // Let process crash in second reference cycle
    expectProcessCrashAndRestart(asWrapper.as, asWrapper.refCycleInMs + 10ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + 2 * asWrapper.refCycleInNs + 1));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok, EStatus::deactivated, EStatus::ok},
                              asWrapper.refCycleInMs + 10ms);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting min indications stays in ok status**
///
/// | _`ReqBasedTest_ASWS_HM_00074_indicationCount_on_min_boundary_stays_in_ok_status`
/// | :need:`ASWS_HM_00074`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///  Setup     Used configuration `CfgASCommon`_                                     OK
///     1      Report minimum allowed indications within the reference cycle
///            (process activation:9ms)                                              OK             refCycleEnd:109ms
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, ReqBasedTest_ASWS_HM_00074_indicationCount_on_min_boundary_stays_in_ok_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgASCommon, k_ProcessActivationTs);

    // Report minimum allowed indications (6 = minAliveIndications)
    expectCheckpointUpdate(asWrapper.as, 5, EData::no_data_loss, 10ms, 10ms);
    // Report last checkpoint exactly at alive reference cycle.
    expectCheckpointUpdate(asWrapper.as, 1, EData::no_data_loss, k_ProcessActivationTs + asWrapper.refCycleInMs, 10ms);
    expectEvaluation(k_ProcessActivationTs + asWrapper.refCycleInMs);

    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, k_ProcessActivationTs + asWrapper.refCycleInMs);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting max indications stays in ok status**
///
/// | _`ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_on_max_boundary_stays_in_ok_status`
/// | :need:`ASWS_HM_00074`
/// | :need:`TPS_MANI_03508`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///  Setup     Used configuration `CfgASCommon`_                                     OK
///     1      Report maximum allowed indications within the reference cycle         OK             refCycleEnd:109ms
///            (process activation:9ms)
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_on_max_boundary_stays_in_ok_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgASCommon, k_ProcessActivationTs);

    // Report maximum allowed indications (11 = maxAliveIndications)
    // First report 10 indications
    expectCheckpointUpdate(asWrapper.as, 10, EData::no_data_loss, 10ms, 8ms);
    // Report last checkpoint exactly at alive reference cycle.
    expectCheckpointUpdate(asWrapper.as, 1, EData::no_data_loss, k_ProcessActivationTs + asWrapper.refCycleInMs, 8ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs));

    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, k_ProcessActivationTs + asWrapper.refCycleInMs);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting too many indications leads to expired status**
///
/// | _`ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_over_boundary_lead_to_expired_status`
/// | :need:`ASWS_HM_00074`
/// | :need:`TPS_MANI_03508`
///
/// ========== ===================================================================== ============== ================= ==========================
/// Test Step  Description                                                           Expected value Expected value    Expected value of
///                                                                                  of getStatus() of getTimestamp() getProcessExecutionError()
/// ========== ===================================================================== ============== ================= ==========================
///  Setup     Used configuration `CfgASCommon`_                                     OK
///     1      Report too many indications within the reference cycle                Expired        refCycleEnd:109ms 55
///            (process activation:9ms, process state ProcessExecutionError 55)
/// ========== ===================================================================== ============== ================= ==========================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok,
       ReqBasedTest_ASWS_HM_00074_TPS_MANI_03508_indicationCount_over_boundary_lead_to_expired_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    constexpr ifexm::ProcessCfg::ProcessExecutionError processExecutionError = 55;
    auto asWrapper = SetUp(kCfgASCommon, k_ProcessActivationTs, processExecutionError);

    // Report too many indications (12 > maxAliveIndications)
    expectCheckpointUpdate(asWrapper.as, 12, EData::no_data_loss, 10ms, 8ms);
    expectEvaluation(9ms + asWrapper.refCycleInMs);

    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok, EStatus::expired},
                              k_ProcessActivationTs + asWrapper.refCycleInMs);
    ASSERT_THAT(asWrapper.as.getProcessExecutionError(), ::testing::Eq(processExecutionError));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting min boundary - 1 indications stays in ok status, while the min boundary check
/// is disabled**
///
/// | _`ReqBasedTest_TPS_MANI_03575_indiciationCount_under_min_boundary_with_disabled_min_check_stays_in_ok_status`
/// | :need:`TPS_MANI_03575`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///   Setup    Used configuration `CfgWithMinIndicationsCheckDisabled`_              Ok
///    1       Report under minimum alive indication boundary,                       Ok             refCycleEnd:109ms
///            while minimum check is disabled
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok,
       ReqBasedTest_TPS_MANI_03575_indiciationCount_under_min_boundary_with_disabled_min_check_stays_in_ok_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgWithMinIndicationsCheckDisabled, k_ProcessActivationTs);

    // TPS_MANI_03575: No minimum alive supervision (min alive indications = 10)
    expectCheckpointUpdate(asWrapper.as, 5, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs + 1));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, k_ProcessActivationTs + asWrapper.refCycleInMs);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting too many indications stays in ok status, while the max boundary check is disabled**
///
/// | _`ReqBasedTest_TPS_MANI_03576_indiciationCount_over_max_boundary_with_disabled_max_check_stays_in_ok_status`
/// | :need:`TPS_MANI_03576`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///   Setup    Used configuration `CfgWithMaxIndicationsCheckDisabled`_              Ok
///     1      Report over maximum alive indication boundary,                        Ok             refCycleEnd:109ms
///            while maximum check is disabled
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok,
       ReqBasedTest_TPS_MANI_03576_indiciationCount_over_max_boundary_with_disabled_max_check_stays_in_ok_status)
{
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kCfgWithMaxIndicationsCheckDisabled, k_ProcessActivationTs);

    // TPS_MANI_03576: No maximum alive supervision (max alive indications = 10)
    expectCheckpointUpdate(asWrapper.as, 20, EData::no_data_loss, 10ms, 4ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs + 1));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, k_ProcessActivationTs + asWrapper.refCycleInMs);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that supervision works correctly while alive reference cycle is set to maximum valid value**
///
/// _`Setting_checkpoints_correctly_in_max_alive_reference_cycle_length_stays_in_ok_status`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///   Setup    Used configuration `BoundaryCfgWithReferenceCycleSetToMax`_           Ok
///     1      Verify that supervision works as expected with maximum valid          Ok             refCycleEnd:600s
///            alive reference cycle
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, Setting_checkpoints_correctly_in_max_alive_reference_cycle_length_stays_in_ok_status)
{
    // Construct
    constexpr auto k_ProcessActivationTs = 0ms;
    auto asWrapper = SetUp(kBoundaryCfgWithReferenceCycleSetToMax, k_ProcessActivationTs);

    // Report maximum allowed indication (max alive indications = 11)
    expectCheckpointUpdate(asWrapper.as, 11, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, asWrapper.refCycleInMs);
}

class AliveWithAbilityToSetRefcycleCounter : public supervision::Alive
{
public:
    AliveWithAbilityToSetRefcycleCounter(supervision::AliveSupervisionCfg& f_config) : Alive(f_config)
    {
    }

    void setRefCycleCounter(uint64_t f_refCycleCountStart)
    {
        referenceCycleStart = f_refCycleCountStart;
        referenceCycleEnd = referenceCycleStart + k_aliveReferenceCycle;
    }
};

using Alive_UT_ParameterizedState_WithAbilityToSetRefcycleCounter =
    Alive_UT_ParameterizedState_<AliveWithAbilityToSetRefcycleCounter>;

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that overflow of reference cycle counter lead to expired status**
///
/// _`Verify_that_overflowing_referenceCycleEnd_leads_to_expired_status`
///
/// ========== ===================================================================== ============== ====================== ==============================
/// Test Step  Description                                                           Expected value Expected value         Expected value of
///                                                                                  of getStatus() of getTimestamp()      getProcessExecutionError()
/// ========== ===================================================================== ============== ====================== ==============================
///   Setup    Start state and configuration dependent on test run:
///            - Run 1: `CfgDisabledMinAliveIndicationsByTooling`_                   DEACTIVATED
///            - Run 2: `CfgDisabledMinAliveIndicationsByTooling`_                   OK
///            - Run 3: `CfgWithFailedCyclesToleranceEquals9`_                       FAILED
///            - Run 4: `CfgASCommon`_                                               EXPIRED
///     1      Verify that supervision moves to expired status, when overflow        EXPIRED        refCycleEnd:UINT64_MAX kDefaultProcessExecutionError
///            in reference cycle counter appears
/// ========== ===================================================================== ============== ====================== ==============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(Alive_UT_ParameterizedState_WithAbilityToSetRefcycleCounter,
       Verify_that_overflowing_referenceCycleEnd_leads_to_expired_status)
{
    EStatus startState = std::get<0>(GetParam());
    const timers::NanoSecondType k_ProcessActivationTs = std::get<2>(GetParam());

    auto asWrapper = SetUpInState(startState, std::get<1>(GetParam()), toMS(k_ProcessActivationTs));

    if (startState ==
        EStatus::deactivated)  // When start state is deactivated, process needs to be activated in test itself
    {
        const uint64_t k_ProcessActivationTs = UINT64_MAX - asWrapper.refCycleInNs;
        expectProcessActivation(asWrapper.as, toMS(k_ProcessActivationTs));
        asWrapper.as.setRefCycleCounter(UINT64_MAX - 1);
    }
    else
    {
        asWrapper.as.setRefCycleCounter(UINT64_MAX - asWrapper.refCycleInNs - 1);
        expectCheckpointUpdate(asWrapper.as, 6, EData::no_data_loss, UINT64_MAX - asWrapper.refCycleInNs - 1,
                               toNS(10ms));
    }
    expectEvaluation(UINT64_MAX);
    expectUpdateData(startState == EStatus::ok ? 2U : 1U);

    logCheck.capture();
    asWrapper.as.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    logCheck.expectLogs(
        __LINE__, {{"ERROR", "overflow appeared during increase of reference cycle timestamps"}, {"ERROR", "EXPIRED"}},
        true);

    ASSERT_EQ(asWrapper.as.getStatus(), EStatus::expired);
    ASSERT_EQ(asWrapper.as.getTimestamp(), UINT64_MAX);
    ASSERT_EQ(asWrapper.as.getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

class AliveWithAbilityToSetFailedSupervisionCycles : public supervision::Alive
{
public:
    AliveWithAbilityToSetFailedSupervisionCycles(supervision::AliveSupervisionCfg& f_config) : Alive(f_config)
    {
    }

    void setFailedSupervisionCycles(uint32_t f_failedSupervisionCycles)
    {
        failedSupervisionCycles = f_failedSupervisionCycles;
    }
};

const std::vector<std::tuple<supervision::Alive::EStatus, const char*, timers::NanoSecondType>>
    s_kTestTuples_to_overflow_referenceCycleEnd{
        {{/*status*/ supervision::Alive::EStatus::deactivated,
          /*config name*/ kCfgDisabledMinAliveIndicationsByTooling,
          /*process activation timestamp*/ UINT64_MAX - kDefaultARCycleDuration},
         {/*status*/ supervision::Alive::EStatus::ok,
          /*config name*/ kCfgDisabledMinAliveIndicationsByTooling,
          /*process activation timestamp*/ UINT64_MAX - 2 * kDefaultARCycleDuration},
         {/*status*/ supervision::Alive::EStatus::failed,
          /*config name*/ kCfgWithFailedCyclesToleranceEquals9,
          /*process activation timestamp*/ UINT64_MAX - 2 * kDefaultARCycleDuration},
         {/*status*/ supervision::Alive::EStatus::expired,
          /*config name*/ kCfgASCommon,
          /*process activation timestamp*/ UINT64_MAX - 2 * kDefaultARCycleDuration}}};

INSTANTIATE_TEST_CASE_P(
    TestingForAllAliveStates, Alive_UT_ParameterizedState_WithAbilityToSetRefcycleCounter,
    ::testing::ValuesIn(s_kTestTuples_to_overflow_referenceCycleEnd),
    [](const ::testing::TestParamInfo<Alive_UT_ParameterizedState_WithAbilityToSetRefcycleCounter::ParamType>& info)
    {
        const std::string name = "InitialState_" + std::to_string(static_cast<int>(std::get<0>(info.param)));
        return name;
    });

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that overflow of failed supervision cycles lead to expired status**
///
/// _`Verify_that_overflowing_failed_supervision_cycles_leads_to_expired_status`
///
/// ========= ========================================================== ============== =================== =============================
/// Test Step         Description                                        Expected value  Expected value     Expected value of
///                                                                      of getStatus()  getTimestamp()     getProcessExecutionError()
/// ========= ========================================================== ============== =================== =============================
///   Setup   Used configuration
///           `BoundaryCfgWithFailedCyclesToleranceSetToMax`_
///     1     Correct amount of indication (no debouncing)
///           (process activation:9ms, ProcessExecutionError 55)         OK              refCycleEnd:109ms
///     2     Send no indications                                        Failed          refCycleEnd:209ms
///     3     Set supervision cycle counter to UINT32_MAX                Expired         refCycleEnd:309ms  kDefaultProcessExecutionError
///           send no indications
/// ========= ========================================================== ============== =================== =============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, Verify_that_overflowing_failed_supervision_cycles_leads_to_expired_status)
{
    auto cfg = aliveSupervisionCfgs.at(kBoundaryCfgWithFailedCyclesToleranceSetToMax);
    AliveWithAbilityToSetFailedSupervisionCycles aliveSupervision0(cfg);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};
    const ifexm::ProcessCfg::ProcessExecutionError processExecutionError = 55U;

    expectProcessActivation(aliveSupervision0, 9ms, processExecutionError);

    // Step 1: kOK - Correct amount of indication (no debouncing)
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(9ms) + refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 109ms);

    // Step 2: No checkpoints updated, supervision moves to failed state
    expectEvaluation((toNS(109ms) + refCycle));
    evaluateSupervisionStatus(aliveSupervision0, {EStatus::failed}, toNS(109ms) + refCycle);

    // Step 3: failed supervision cycle counter is manipulated, and no checkpoints updated
    aliveSupervision0.setFailedSupervisionCycles(UINT32_MAX);
    logCheck.capture();
    expectEvaluation(toNS(109ms) + (2 * refCycle));
    expectUpdateData(1U);
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__,
                        {{"ERROR", "overflow appeared during incrementation of failed supervision cycles"},
                         {"ERROR", "switched to EXPIRED, due to overflow."}},
                        true /*permissive*/);

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), (toNS(109ms) + (2 * refCycle)));
    ASSERT_EQ(aliveSupervision0.getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that minimum value for alive supervision reference cycle works correctly**
///
/// _`Setting_checkpoints_correctly_for_supervision_with_min_aliveReferenceCycle_stays_in_ok_status`
///
/// ========= ========================================================== ============== ================
/// Test Step         Description                                        Expected value  Expected value
///                                                                      of getStatus()  getTimestamp()
/// ========= ========================================================== ============== ================
///   Setup   Used configuration
///           `BoundaryCfgWithReferenceCycleSetToMin`_
///     1     Verify that supervision works as expected with minimum     Ok             refCycleEnd:1ns
///           alive reference cycle
/// ========= ========================================================== ============== ================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok,
       Setting_checkpoints_correctly_for_supervision_with_min_aliveReferenceCycle_stays_in_ok_status)
{
    // Construct
    constexpr auto k_ProcessActivationTs = 0;
    auto asWrapper = SetUp(kBoundaryCfgWithReferenceCycleSetToMin, toMS(k_ProcessActivationTs));

    expectCheckpointUpdate(asWrapper.as, 1, EData::no_data_loss, 1, 0);
    expectEvaluation((k_ProcessActivationTs + asWrapper.refCycleInNs));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, k_ProcessActivationTs + asWrapper.refCycleInNs);
}

class AliveWithAbilityToSetIndicationCount : public supervision::Alive
{
public:
    AliveWithAbilityToSetIndicationCount(supervision::AliveSupervisionCfg& f_config) : Alive(f_config)
    {
    }

    void setIndicationCount(uint32_t f_indicationCount)
    {
        indicationCount = f_indicationCount;
    }
};
using Alive_UT_ParameterizedState_WithAbilityToSetIndicationCount =
    Alive_UT_ParameterizedState_<AliveWithAbilityToSetIndicationCount>;

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting maximum indications on configuration with maximum values for min and max
/// indications stays in ok status**
///
/// _`IndicationCount_on_max_indications_with_max_value_configuration_stays_in_ok_status`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///  Setup     Used configuration `BoundaryCfgWithAliveIndicationsSetToMax`_         OK
///     1      Check for maximum alive indication                                    OK             refCycleEnd:100ms
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, IndicationCount_on_max_indications_with_max_value_configuration_stays_in_ok_status)
{
    constexpr auto k_ProcessActivationTs = 0ms;
    // Step 1: Construct
    auto cfg = aliveSupervisionCfgs.at(kBoundaryCfgWithAliveIndicationsSetToMax);
    AliveWithAbilityToSetIndicationCount aliveSupervision0(cfg);
    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::deactivated);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    expectProcessActivation(aliveSupervision0, k_ProcessActivationTs);
    aliveSupervision0.setIndicationCount(UINT32_MAX - 2);

    // Report one checkpoint exactly at alive reference cycle.
    expectCheckpointUpdate(aliveSupervision0, 1, EData::no_data_loss,
                           k_ProcessActivationTs + toMS(cfg.aliveReferenceCycle), 10ms);
    expectEvaluation(k_ProcessActivationTs + toMS(cfg.aliveReferenceCycle));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, k_ProcessActivationTs + toMS(cfg.aliveReferenceCycle));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting too many indications on configuration with maximum values for min and max
/// indications leads to expired status because of overflow**
///
/// _`IndicationCount_over_max_indications_with_max_value_configuration_leads_to_expired_status`
///
/// ========== ===================================================================== ============== ====================== ===============================
/// Test Step  Description                                                           Initial Status Expected final status  Expected ProcessExecutionError
/// ========== ===================================================================== ============== ====================== ===============================
///  Setup     Used configuration `CfgDisabledMaxAliveIndicationsByTooling`_
///     1      Move alive supervision to start state
///     2      Check for maximum + 1 alive indication (overflow appears)
///     3      Evaluate alive supervision:
///            Test Run 1                                                             Ok             Expired               kDefaultProcessExecutionError
///            Test Run 2                                                             Failed         Expired               kDefaultProcessExecutionError
///            Test Run 3                                                             Expired        Expired
/// ========== ===================================================================== ============== ====================== ===============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(Alive_UT_ParameterizedState_WithAbilityToSetIndicationCount,
       IndicationCount_over_max_indications_with_max_value_configuration_leads_to_expired_status)
{
    // Step 1: Construct
    EStatus startState = std::get<0>(GetParam());
    const timers::NanoSecondType k_ProcessActivationTs = std::get<2>(GetParam());
    ifexm::ProcessCfg::ProcessExecutionError processExecError = 55U;
    auto asWrapper =
        SetUpInState(startState, std::get<1>(GetParam()), toMS(k_ProcessActivationTs), true, processExecError);

    // Step 2: Check for maximum + 1 alive indication (overflow appears)
    // First set to UINT32_MAX - 1, then report two checkpoints
    asWrapper.as.setIndicationCount(UINT32_MAX - 1);
    constexpr size_t kCheckpointCount = 2;
    expectCheckpointUpdate(asWrapper.as, kCheckpointCount, EData::no_data_loss, toMS(asWrapper.lastEvaluationTS) + 10ms,
                           10ms);
    expectEvaluation(asWrapper.lastEvaluationTS + asWrapper.refCycleInNs + 1);
    expectUpdateData(1U);

    // Step 3: Evaluate alive supervision
    logCheck.capture();
    asWrapper.as.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(
        __LINE__, {{"ERROR", "overflow appeared during incrementation of indication count"}, {"ERROR", "EXPIRED"}},
        true);

    ASSERT_EQ(asWrapper.as.getStatus(), EStatus::expired);
    // Timestamp of latest update event
    ASSERT_EQ(asWrapper.as.getTimestamp(), asWrapper.lastEvaluationTS + kCheckpointCount * toNS(10ms));
    if (startState != EStatus::expired)
    {
        ASSERT_EQ(asWrapper.as.getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);
    }
}

const std::vector<std::tuple<supervision::Alive::EStatus, const char*, timers::NanoSecondType>>
    s_kTestTuples_to_overflow_indicationCount{{{/*status*/ supervision::Alive::EStatus::ok,
                                                /*config name*/ kCfgDisabledMaxAliveIndicationsByTooling,
                                                /*process activation timestamp*/ kDefaultTSOfProcessActivationInNs},
                                               {/*status*/ supervision::Alive::EStatus::failed,
                                                /*config name*/ kCfgDisabledMaxAliveIndicationsByTooling,
                                                /*process activation timestamp*/ kDefaultTSOfProcessActivationInNs}}};

INSTANTIATE_TEST_CASE_P(
    TestingForAllSuitableAliveStates, Alive_UT_ParameterizedState_WithAbilityToSetIndicationCount,
    ::testing::ValuesIn(s_kTestTuples_to_overflow_indicationCount),
    [](const ::testing::TestParamInfo<Alive_UT_ParameterizedState_WithAbilityToSetIndicationCount::ParamType>& info)
    {
        const std::string name = "InitialState_" + std::to_string(static_cast<int>(std::get<0>(info.param)));
        return name;
    });

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting min boundary - 1 indications on configuration with maximum values for min and max
/// indications leads to expired status**
///
/// _`IndicationCount_under_min_indications_with_max_value_configuration_leads_to_expired_status`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///  Setup     Used configuration `BoundaryCfgWithAliveIndicationsSetToMax`_         OK
///     1      Check for minimum alive indication                                    EXPIRED        refCycleEnd:100ms
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, IndicationCount_under_min_indications_with_max_value_configuration_leads_to_expired_status)
{
    // Construct
    constexpr auto k_ProcessActivationTs = 0ms;
    // Step 1: Construct
    auto cfg = aliveSupervisionCfgs.at(kBoundaryCfgWithAliveIndicationsSetToMax);
    AliveWithAbilityToSetIndicationCount aliveSupervision0(cfg);
    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::deactivated);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    expectProcessActivation(aliveSupervision0, k_ProcessActivationTs);
    aliveSupervision0.setIndicationCount(UINT32_MAX - 2);

    expectEvaluation(k_ProcessActivationTs + toMS(cfg.aliveReferenceCycle));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok, EStatus::expired},
                              k_ProcessActivationTs + toMS(cfg.aliveReferenceCycle));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that reporting valid indication count on configuration with minimum values for min and max
/// indications stays in ok status**
///
/// _`IndicationCount_on_min_indications_stays_in_ok_status`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///  Setup     Used configuration `BoundaryCfgWithAliveIndicationsSetToMin`_         OK
///    1       Report minimum allowed indications within the reference cycle
///            with minimum and maximum alive indication count set to 1
///            (process activation:9ms)                                              Ok             refCycleEnd:109ms
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, IndicationCount_on_min_indications_stays_in_ok_status)
{
    // Construct
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kBoundaryCfgWithAliveIndicationsSetToMin, k_ProcessActivationTs);

    // Report minimum allowed indications (1 = minAliveIndications)
    expectCheckpointUpdate(asWrapper.as, 1, EData::no_data_loss, 10ms, 90ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok}, k_ProcessActivationTs + asWrapper.refCycleInMs);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify min boundary - 1 indications on configuration with minimum values for min and max
/// indications leads to expired status**
///
/// _`IndicationCount_under_min_indications_with_min_configuration_leads_to_expired_status`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///  Setup     Used configuration `BoundaryCfgWithAliveIndicationsSetToMin`_         OK
///      1     Report min boundary - 1 allowed indications within the reference
///            cycle with minimum and maximum alive indication count set to 1
///            (process activation:9ms)                                              EXPIRED        refCycleEnd:109ms
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, IndicationCount_under_min_indications_with_min_configuration_leads_to_expired_status)
{
    // Construct
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kBoundaryCfgWithAliveIndicationsSetToMin, k_ProcessActivationTs);

    // Report no indications (1 = minAliveIndications)
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok, EStatus::expired},
                              k_ProcessActivationTs + asWrapper.refCycleInMs);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify too many indications on configuration with minimum values for min and max
/// indications leads to expired status**
///
/// _`IndicationCount_over_max_indications_with_min_configuration_leads_to_expired_status`
///
/// ========== ===================================================================== ============== =================
/// Test Step  Description                                                           Expected value Expected value
///                                                                                  of getStatus() of getTimestamp()
/// ========== ===================================================================== ============== =================
///  Setup     Used configuration `BoundaryCfgWithAliveIndicationsSetToMin`_         OK
///     1      Report too many allowed indications within the reference cycle
///            with minimum and maximum alive indication count set to 1
///            (process activation:9ms)                                              Ok             refCycleEnd:109ms
/// ========== ===================================================================== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_ok, IndicationCount_over_max_indications_with_min_configuration_leads_to_expired_status)
{
    // Construct
    constexpr auto k_ProcessActivationTs = 9ms;
    auto asWrapper = SetUp(kBoundaryCfgWithAliveIndicationsSetToMin, k_ProcessActivationTs);

    // Report more than allowed indications (1 = minAliveIndications)
    expectCheckpointUpdate(asWrapper.as, 2, EData::no_data_loss, 10ms, 40ms);
    expectEvaluation((toNS(k_ProcessActivationTs) + asWrapper.refCycleInNs));
    evaluateSupervisionStatus(asWrapper.as, {EStatus::ok, EStatus::expired},
                              k_ProcessActivationTs + asWrapper.refCycleInMs);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify De-/Activation based on Process start / termination**
///
/// | _`ReqBasedTest_SWS_PHM_00240_00241_00242_00243_verify_process_start_termination_transitions`
/// | :need:`SWS_PHM_00240`
/// | :need:`SWS_PHM_00241`
/// | :need:`SWS_PHM_00242`
/// | :need:`SWS_PHM_00243`
///
/// ========= ====================================================== =============== ============== =================
/// Test Step         Description                                     Expected       Expected value Expected value
///                                                                                  getStatus()    getTimestamp()
/// ========= ====================================================== =============== ============== =================
///   Setup   Used configuration `CfgASCommon`_                                      Deactivated
///     1     Construct Alive supervision class                                      Deactivated
///     2     Supervised Process activeFG[0] Initializing                            Deactivated    construction:0ms
///     3     Supervised Process activeFG[0] kRunning                                Ok             activation:11ms
///     4     Supervised Process activeFG[1] kRunning                                Ok             11ms
///     5     Supervised Process activeFG[0] Terminating                             Deactivated    deactivation:15ms
///     6     Sending Checkpoint updates                             Data is ignored Deactivated    15ms
///     7     Supervised Process activeFG[1] kRunning                                Ok             activation:22ms
/// ========= ====================================================== =============== ============== =================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated,
       ReqBasedTest_SWS_PHM_00240_00241_00242_00243_verify_process_start_termination_transitions)
{
    // Step 1: Construct
    auto cfg = aliveSupervisionCfgs.at(kCfgASCommon);
    supervision::Alive aliveSupervision0(cfg);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::deactivated);

    // Step 2: Supervised Process activeFG[0] Initializing
    expectIgnoredProcessChange(aliveSupervision0);
    expectEvaluation(10ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::deactivated}, 0ms, false);

    // Step 3: Supervised Process activeFG[0] kRunning
    expectProcessActivation(aliveSupervision0, 11ms);
    expectEvaluation(12ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 11ms);

    // Step 4: Supervised Process activeFG[1] kRunning
    expectProcessNoChange(aliveSupervision0, 13ms);
    expectEvaluation(14ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 11ms, false);

    // Step 5: Supervised Process activeFG[0] Terminating
    expectProcessDeactivation(aliveSupervision0, 15ms);
    expectEvaluation(16ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::deactivated}, 15ms);

    // Step 6: Sending Checkpoint updates
    expectCheckpointUpdate(aliveSupervision0, 20, EData::no_data_loss, toNS(17ms), 1000);
    expectEvaluation(20ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::deactivated}, 15ms, false);

    // Step 7: Supervised Process activeFG[1] kRunning
    expectProcessActivation(aliveSupervision0, 22ms);
    expectEvaluation(23ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 22ms);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify activation and deactivation in same cycle and adjacent cycle**
///
/// | _`ReqBasedTest_SWS_PHM_00240_00241_00242_00243_verify_process_start_termination_transitions_extended`
/// | :need:`SWS_PHM_00240`
/// | :need:`SWS_PHM_00241`
/// | :need:`SWS_PHM_00242`
/// | :need:`SWS_PHM_00243`
///
/// ========= ================================================================== =========================
/// Test Step         Description                                                Expected value of
///                                                                              Status and Timestamp
/// ========= ================================================================== =========================
///   Setup   Used configuration
///           `CfgWithFailedCyclesToleranceEquals2`_                             Deactivated
///     1     Report less indications: Activation and deactivation in same cycle OK, Deactivated,
///           (reference cycle is not reached)                                   deactivation:70ms
///     2     Report less indications: Activation and deactivation in same cycle OK, Failed, Deactivated,
///           (reference cycle is reached)                                       deactivation:230ms
///     3     Report less indications: Activation in last cycle and deactivation OK, Failed, Deactivated,
///           current cycle (reference cycle is reached)                         deactivation:370ms
///     4     Report less indications: Multiple activation and deactivation in   OK, Failed, Deactivated,
///           same cycle (reference cycle is reached)                            OK, Failed, Deactivated,
///                                                                              deactivation:670ms
/// ========= ================================================================== =========================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated,
       ReqBasedTest_SWS_PHM_00240_00241_00242_00243_verify_process_start_termination_transitions_extended)
{
    // Construct
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals2);
    supervision::Alive aliveSupervision0(cfg);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::deactivated);

    // Step 1: Report less indications: Activation and deactivation in same cycle (without alive assessment)
    expectProcessActivation(aliveSupervision0, 10ms);
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 20ms, 5ms);
    expectProcessDeactivation(aliveSupervision0, 70ms);
    expectEvaluation(toNS(0ms) + refCycle + 1);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok, EStatus::deactivated}, 70ms);

    // Step 2: Report less indications: Activation and deactivation in same cycle (with alive assessment)
    // Consider checkpoints after deactivation event.
    expectProcessActivation(aliveSupervision0, 110ms);
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 120ms, 10ms);
    expectProcessDeactivation(aliveSupervision0, 230ms);
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 190ms, 10ms);
    expectEvaluation(toNS(120ms) + refCycle + toNS(20ms));
    expectUpdateData(3U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "FAILED", "4 reported"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), toNS(230ms));

    // Step 3: Report less indications: Activation in last cycle and deactivation in current cycle (with alive
    // assessment) Consider checkpoints after deactivation event.
    expectProcessActivation(aliveSupervision0, 240ms);
    expectEvaluation(250ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 240ms);

    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 260ms, 10ms);
    expectProcessDeactivation(aliveSupervision0, 370ms);
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 300ms, 10ms);
    expectEvaluation((toNS(260ms) + refCycle + toNS(20ms)));
    expectUpdateData(2U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "4 reported"}, {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), toNS(370ms));

    // Step 4: Report less indications: Multiple Activation and deactivation events in same cycle (with alive
    // assessment)
    expectProcessActivation(aliveSupervision0, 410ms);
    expectCheckpointUpdate(aliveSupervision0, 3, EData::no_data_loss, 420ms, 10ms);
    expectProcessDeactivation(aliveSupervision0, 530ms);
    expectProcessActivation(aliveSupervision0, 550ms);
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 560ms, 10ms);
    expectProcessDeactivation(aliveSupervision0, 670ms);

    expectEvaluation(680ms);
    expectUpdateData(6U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"},
                                   {"WARNING", "FAILED", "3 reported"},
                                   {"DEBUG", "DEACTIVATED"},
                                   {"INFO", "OK"},
                                   {"WARNING", "FAILED", "4 reported"},
                                   {"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::deactivated);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), toNS(670ms));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify debouncing**
///
/// | _`ReqBasedTest_TPS_MANI_03515_ASWS_HM_00075_00079_increment_and_decrement_failed_supervision_cycles_counter`
/// | :need:`ASWS_HM_00075`
/// | :need:`ASWS_HM_00079`
/// | :need:`TPS_MANI_03515`
///
/// ========= ========================================================== ============== ===============================
/// Test Step         Description                                        Expected value  Expected value
///                                                                      of getStatus()  getTimestamp()
/// ========= ========================================================== ============== ===============================
///   Setup   Used configuration
///           `CfgWithFailedCyclesToleranceEquals9`_                     Deactivated
///     1     Correct amount of indication (no debouncing)
///           (process activation:9ms)                                   OK              refCycleEnd:109ms
///     2     Debounce up to limit with too less (no) indications.       Failed          refCycleEnd:
///                                                                                      109ms+refcycle,+refcycle,...
///     3     Decrease debouncing down to 1                              Failed          refCycleEnd:
///                                                                                      1009ms+refcycle,+refcycle,...
///     4     Decrease debouncing down to 0 (switch to kOK)              OK              refCycleEnd:1910ms
///     5     Debounce up to limit with too less (no) indications.       Failed          refCycleEnd:
///                                                                                      1909ms+refcycle,+refcycle,...
///     6     Go above debouncing limit with too less (no) indications.  Expired         refCycleEnd:2909ms
///     7     Report checkpoint that should theoretically decrease       Expired
///           debouncing down to 0.                                      (No Healing)    refCycleEnd:2909ms
/// ========= ========================================================== ============== ===============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated,
       ReqBasedTest_TPS_MANI_03515_ASWS_HM_00075_00079_increment_and_decrement_failed_supervision_cycles_counter)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals9);
    supervision::Alive aliveSupervision0(cfg);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};

    expectProcessActivation(aliveSupervision0, 9ms);

    // Step 1: kOK - Correct amount of indication (no debouncing)
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(9ms) + refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 109ms);

    // Step 2: kFailed - Debounce up to limit with too less (no) indications.
    expectUpdateData(1U);
    logCheck.capture();
    for (uint16_t cycles{0}; cycles < 9; cycles++)
    {
        expectEvaluation((toNS(109ms) + ((cycles + 1) * refCycle) + 1));
        aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::failed);
        ASSERT_EQ(aliveSupervision0.getTimestamp(), (toNS(109ms) + ((cycles + 1) * refCycle)));
    }
    logCheck.expectLog(__LINE__, {"WARNING", "FAILED"}, true /*permissive*/);

    // Step 3: kFailed - Decrease debouncing down to 1
    logCheck.capture();
    for (uint16_t cycles{8}, counter{0U}; cycles > 0; cycles--, counter++)
    {
        expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, toNS(1009ms) + (counter * refCycle),
                               toNS(10ms));
        expectEvaluation((toNS(1009ms) + ((counter + 1) * refCycle) + 1));
        aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::failed);
        ASSERT_EQ(aliveSupervision0.getTimestamp(), (toNS(1009ms) + ((counter + 1) * refCycle)));
    }
    logCheck.expectLogs(__LINE__, {});

    // Step 4: kOK - Decrease debouncing down to 0 (switch to kOK)
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 1809ms, 10ms);
    expectEvaluation(toNS(1809ms) + refCycle + 1);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 1909ms);

    // Step 5: kFailed - Debounce up to limit with too less (no) indications.
    expectUpdateData(1U);
    logCheck.capture();
    for (uint16_t cycles{0}; cycles < 9; cycles++)
    {
        expectEvaluation((toNS(1909ms) + ((cycles + 1) * refCycle) + 1));
        aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::failed);
        ASSERT_EQ(aliveSupervision0.getTimestamp(), (toNS(1909ms) + ((cycles + 1) * refCycle)));
    }
    logCheck.expectLog(__LINE__, {"WARNING", "FAILED"}, true /*permissive*/);

    // Step 6: kExpired - Go above debouncing limit with too less (no) indications.
    expectEvaluation((toNS(2809ms) + refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::expired}, 2809ms + toMS(refCycle));

    // Step 7: kExpired - No Healing, only possible via DEACTIVATED
    for (uint16_t cycles{9}, counter{0U}; cycles > 0; cycles--, counter++)
    {
        expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, (toNS(2909ms) + (counter * refCycle)),
                               toNS(10ms));
        expectEvaluation((toNS(2909ms) + ((counter + 1) * refCycle) + 1));
        aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);

        ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::expired);
        ASSERT_EQ(aliveSupervision0.getTimestamp(), toNS(2809ms) + refCycle);
    }
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify state machine for multiple alive reference cycle in every evaluation cycle**
///
/// | _`ReqBasedTest_ASWS_HM_00098_MultipleReferenceCycle`
/// | :need:`ASWS_HM_00098`
///
/// ========= =========================================================== ===================== ==================
/// Test Step         Description                                         Expected value         Expected value
///                                                                       of getStatus()         getTimestamp()
/// ========= =========================================================== ===================== ==================
///   Setup   Used configuration
///           `CfgWithFailedCyclesToleranceEquals2`_                      Deactivated
///           Reference cycle = 100 ms, Evaluation cycle = 250 ms
///     1     Report indications (8, 8, 4) for 2.5 reference cycle
///           (process activation:9ms)                                    OK,OK                 refCycleEnd:209ms
///     2     Report indications (4, 5, 5) for 2.5 reference cycle        OK,FAILED,FAILED      refCycleEnd:509ms
///     3     Report indications (8, 8, 4) for 2.5 reference cycle        OK,OK                 refCycleEnd:709ms
///     4     Report indications (1, 5, 5) for 2.5 reference cycle        FAILED,FAILED,EXPIRED refCycleEnd:1009ms
///     5     Report only one alive indication for 1 reference cycle      DEACTIVATED,OK,
///           (process activation:1020ms)                                 FAILED,FAILED,EXPIRED refCycleEnd:1420ms
/// ========= =========================================================== ===================== ==================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, ReqBasedTest_ASWS_HM_00098_MultipleReferenceCycle)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals2);
    supervision::Alive aliveSupervision0(cfg);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};

    expectProcessActivation(aliveSupervision0, 9ms);

    // Step 1: Report alive indications for 2.5 reference cycles: OK, OK
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 10ms, 10ms);
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, toNS(10ms) + refCycle, toNS(10ms));
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, toNS(10ms) + (2 * refCycle), toNS(10ms));
    expectEvaluation(toNS(259ms) + 1);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 9ms + toMS(2 * refCycle));

    // Step 2: Report alive indications for 2.5 reference cycles: OK, FAILED, FAILED
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 260ms, 10ms);
    expectCheckpointUpdate(aliveSupervision0, 5, EData::no_data_loss, 310ms, 10ms);
    expectCheckpointUpdate(aliveSupervision0, 5, EData::no_data_loss, toNS(310ms) + refCycle, toNS(10ms));
    expectEvaluation((toNS(509ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::failed, EStatus::failed}, 9ms + toMS(5 * refCycle));

    // Step 3: Report alive indications for 2.5 reference cycles: OK, OK
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 510ms, 10ms);
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, toNS(510ms) + refCycle, toNS(10ms));
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, toNS(510ms) + (2 * refCycle), toNS(10ms));
    expectEvaluation((toNS(759ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 9ms + toMS(7 * refCycle));

    // Step 4: Report alive indications for 2.5 reference cycles: FAILED, FAILED, EXPIRED
    expectCheckpointUpdate(aliveSupervision0, 1, EData::no_data_loss, 760ms, 10ms);
    expectCheckpointUpdate(aliveSupervision0, 5, EData::no_data_loss, 810ms, 10ms);
    expectCheckpointUpdate(aliveSupervision0, 5, EData::no_data_loss, toNS(810ms) + refCycle, toNS(10ms));
    expectEvaluation((toNS(1009ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::failed, EStatus::failed, EStatus::expired},
                              9ms + toMS(10 * refCycle));

    // Step 5: Report only one alive indication for 1 reference cycle
    expectProcessDeactivation(aliveSupervision0, 1020ms);
    expectProcessActivation(aliveSupervision0, 1020ms);

    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 1030ms, 10ms);
    expectEvaluation(1125ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::deactivated, EStatus::ok}, 1020ms + toMS(refCycle));

    expectCheckpointUpdate(aliveSupervision0, 1, EData::no_data_loss, 1130ms, 10ms);
    expectEvaluation((toNS(1440ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::failed, EStatus::failed, EStatus::expired},
                              1120ms + toMS(3 * refCycle));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify state machine for half alive reference cycle in every evaluation cycle**
///
/// | _`ReqBasedTest_ASWS_HM_00098_HalfReferenceCycle`
/// | :need:`ASWS_HM_00098`
///
/// ========= =========================================================== ================ ==================
/// Test Step         Description                                         Expected value    Expected value
///                                                                       of getStatus()    getTimestamp()
/// ========= =========================================================== ================ ==================
///   Setup   Used configuration
///           `CfgWithFailedCyclesToleranceEquals1`_                      Deactivated
///           Reference cycle = 100 ms, Evaluation cycle = 50 ms
///     1     Report indications (4) for 0.5 reference cycle
///           (process activation:9ms)                                    OK               activation:9ms
///     2     Report indications (4) for 0.5 reference cycle              OK               refCycleEnd:109ms
///     3     Report indications (2) for 0.5 reference cycle              FAILED           refCycleEnd:109ms
///     4     Report indications (2) for 0.5 reference cycle              FAILED           refCycleEnd:209ms
///     5     Report indications (4) for 0.5 reference cycle              OK               refCycleEnd:209ms
///     6     Report indications (4) for 0.5 reference cycle              OK               refCycleEnd:309ms
///     7     Report indications (2) for 0.5 reference cycle              FAILED           refCycleEnd:309ms
///     8     Report indications (2) for 0.5 reference cycle              FAILED           refCycleEnd:409ms
///     9     Report indications (2) for 0.5 reference cycle              EXPIRED          refCycleEnd:409ms
///    10     Report indications (2) for 0.5 reference cycle              EXPIRED          refCycleEnd:509ms
/// ========= =========================================================== ================ ==================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, ReqBasedTest_ASWS_HM_00098_HalfReferenceCycle)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals1);
    supervision::Alive aliveSupervision0(cfg);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);

    expectProcessActivation(aliveSupervision0, 9ms);

    // Step 1: Report alive indications for 0.5 reference cycles: OK
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation(toNS(60ms) + 1);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 9ms);

    // Step 2: Report alive indications for 0.5 reference cycles: OK
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 60ms, 10ms);
    expectEvaluation(toNS(109ms) + 1);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 109ms, false);

    // Step 3: Report alive indications for 0.5 reference cycles: -
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 109ms, 10ms);
    expectEvaluation(toNS(160ms) + 1);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 109ms, false);

    // Step 4: Report alive indications for 0.5 reference cycles: FAILED
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 160ms, 10ms);
    expectEvaluation(209ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::failed}, 209ms);

    // Step 5: Report alive indications for 0.5 reference cycles: -
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 209ms, 10ms);
    expectEvaluation((toNS(260ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::failed}, 209ms, false);

    // Step 6: Report alive indications for 0.5 reference cycles: OK
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 260ms, 10ms);
    expectEvaluation((toNS(309ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 309ms);

    // Step 7: Report alive indications for 0.5 reference cycles: -
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 309ms, 10ms);
    expectEvaluation((toNS(360ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 309ms, false);

    // Step 8: Report alive indications for 0.5 reference cycles: FAILED
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 360ms, 10ms);
    expectEvaluation((toNS(409ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::failed}, 409ms);

    // Step 9: Report alive indications for 0.5 reference cycles: -
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 409ms, 10ms);
    expectEvaluation((toNS(460ms) + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::failed}, 409ms, false);

    // Step 10: Report alive indications for 0.5 reference cycles: EXPIRED
    expectCheckpointUpdate(aliveSupervision0, 2, EData::no_data_loss, 460ms, 10ms);
    expectEvaluation(509ms);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::expired}, 509ms);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Data Loss reaction: Report Data loss event for checkpoint**
///
/// _`ReportDataLossEventForCheckpointLeadToExpiredStatus`
///
/// ========= =========================================================== ================ ==================
/// Test Step         Description                                         Expected value    Expected value
///                                                                       of getStatus()    getTimestamp()
/// ========= =========================================================== ================ ==================
///   Setup   Use config 
///           `CfgWithFailedCyclesToleranceEquals9`_                      Deactivated
///     1     Correct amount of indication
///           (process activation:9ms)                                    OK                refCycleEnd:109ms
///     2     Report Data loss event for checkpoint                       Expired           data_loss:120ms
///     3     State expired does not ignore new checkpoint data           Expired           data_loss:229ms
/// ========= =========================================================== ================ ==================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, ReportDataLossEventForCheckpointLeadToExpiredStatus)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals9);
    supervision::Alive aliveSupervision0(cfg);

    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};

    // Step 1: kOK - Correct amount of indication
    expectProcessActivation(aliveSupervision0, 9ms);
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(9ms) + refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 109ms);

    // Step 2: Report Data loss event for checkpoint
    expectCheckpointUpdate(aliveSupervision0, 1, EData::data_loss, 120ms, 10ms);
    expectEvaluation((toNS(109ms) + refCycle + 1), EData::data_loss);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::expired}, 120ms);

    // Step 3: State expired does not ignore new checkpoint data
    expectCheckpointUpdate(aliveSupervision0, 3, EData::data_loss, 209ms, 10ms);
    expectEvaluation((toNS(209ms) + refCycle + 1), EData::data_loss);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::expired}, 229ms, false);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Data Loss reaction: Report of invalid timestamp**
///
/// _`ReportOfInvalidTimestampLeadToExpiredStatus`
///
/// ========= =========================================================== ================ ==================
/// Test Step         Description                                         Expected value    Expected value
///                                                                       of getStatus()    getTimestamp()
/// ========= =========================================================== ================ ==================
///   Setup   Use config 
///           `CfgWithFailedCyclesToleranceEquals9`_
///     1     Correct amount of indication
///           (process activation:9ms)                                    OK               refCycleEnd:109ms
///     2     Simulate of invalid system clock                            Expired          data_loss:109ms
/// ========= =========================================================== ================ ==================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, ReportOfInvalidTimestampLeadToExpiredStatus)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals9);
    supervision::Alive aliveSupervision(cfg);
    aliveSupervision.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};
    // Step 4: kOK - Correct amount of indication
    expectProcessActivation(aliveSupervision, 9ms);
    expectCheckpointUpdate(aliveSupervision, 8, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(9ms) + refCycle));

    evaluateSupervisionStatus(aliveSupervision, {EStatus::ok}, 109ms);

    // Step 5: Simulate invalid monotonic system clock
    expectCheckpointUpdate(aliveSupervision, 1, EData::data_loss, (0), (0));
    expectEvaluation((toNS(109ms) + refCycle + 1), EData::data_loss);

    evaluateSupervisionStatus(aliveSupervision, {EStatus::expired}, 9ms + toMS(refCycle));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Data Loss reaction: Report Data loss event for checkpoint on a supervision in failed status**
///
/// _`ReportDataLossEventForCheckpointOfFailedSupervisionLeadToExpiredStatus`
///
/// ========= =========================================================== ================ ==================
/// Test Step         Description                                         Expected value    Expected value
///                                                                       of getStatus()    getTimestamp()
/// ========= =========================================================== ================ ==================
///   Setup   Use config 
///           `CfgWithFailedCyclesToleranceEquals9`_                      Deactivated
///     1     Incorrect amount of indication
///           (process activation:9ms)                                    Failed           refCycleEnd:109ms
///     2     Report Data loss event for checkpoint                       Expired          data_loss:120ms
/// ========= =========================================================== ================ ==================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, ReportDataLossEventForCheckpointOfFailedSupervisionLeadToExpiredStatus)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals9);
    supervision::Alive aliveSupervision(cfg);
    aliveSupervision.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};
    // Step 1: Incorrect amount of indication
    expectProcessActivation(aliveSupervision, 9ms);
    expectCheckpointUpdate(aliveSupervision, 1, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(9ms) + refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision, {EStatus::ok, EStatus::failed}, 109ms);

    // Step 2: Report Data loss event for checkpoint
    expectCheckpointUpdate(aliveSupervision, 1, EData::data_loss, 120ms, 10ms);
    expectEvaluation((toNS(109ms) + refCycle + 1), EData::data_loss);

    evaluateSupervisionStatus(aliveSupervision, {EStatus::expired}, 120ms);
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Data Loss reaction for history buffer overflow**
///
/// _`VerifyASDataLossEventHistoryBufferOverflow`
///
/// ========= =========================================================== ================ ==================
/// Test Step         Description                                         Expected value    Expected value
///                                                                       of getStatus()    getTimestamp()
/// ========= =========================================================== ================ ==================
///   Setup   Used config 
///           `CfgWithFailedCyclesToleranceEquals9`_                        DEACTIVATED
///     1     Report correct amount of indication.
///           (process activation:9ms)                                      OK             refCycleEnd:109ms
///     2     Report history buffer overflow via alive checkpoint.
///           Sync event also fails.                                        EXPIRED        data_loss:109ms
///     3     Restart process. Report correct amount of indication.
///           (process activation:220ms)                                    DEACTIVATED,OK
///           refCycleEnd:320ms
///     4     Report history buffer overflow via activation checkpoint.
///           Sync event also fails.                                        EXPIRED         data_loss:320ms
///     5     Restart process. Report correct amount of indication.
///           (process activation:420ms)                                    DEACTIVATED,OK
///           refCycleEnd:520ms
///     6     Report history buffer overflow via deactivation checkpoint.
///           Sync event also fails.                                        EXPIRED         data_loss:520ms
///     7     Restart process. Report correct amount of indication.
///           (process activation:630ms)                                    DEACTIVATED,OK
///           refCycleEnd:730ms
///     8     Report history buffer overflow via sync checkpoint.           EXPIRED         data_loss:730ms
/// ========= =========================================================== ================ ==================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, VerifyASDataLossEventHistoryBufferOverflow)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals9);
    supervision::Alive aliveSupervision0(cfg);

    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};

    // Step 1: kOK - Correct amount of indication
    expectProcessActivation(aliveSupervision0, 9ms);
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 10ms, 10ms);
    expectEvaluation((toNS(9ms) + refCycle));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok}, 109ms);

    // Step 2: Report history buffer overflow
    expectCheckpointUpdate(aliveSupervision0, 51, EData::no_data_loss, 109ms, 1ms);
    expectEvaluation((toNS(109ms) + refCycle), EData::data_loss);
    expectUpdateData(1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"ERROR", "EXPIRED", "buffer overflow"}});
    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), toNS(109ms));

    // Step 3: kOK - Correct amount of indication
    expectProcessDeactivation(aliveSupervision0, 215ms);
    expectProcessActivation(aliveSupervision0, 220ms);
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 230ms, 10ms);
    expectEvaluation((toNS(220ms) + refCycle));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::deactivated, EStatus::ok}, 320ms);

    // Step 4: Report history buffer overflow (activation failed)
    expectCheckpointUpdate(aliveSupervision0, 49, EData::no_data_loss, 320ms, 1ms);
    expectProcessDeactivation(aliveSupervision0, 385ms);
    expectProcessActivation(aliveSupervision0, 390ms);
    expectEvaluation(400ms, EData::data_loss);
    expectUpdateData(1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"ERROR", "EXPIRED", "buffer overflow"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), toNS(320ms));

    // Step 5: kOK - Correct amount of indication
    expectProcessDeactivation(aliveSupervision0, 410ms);
    expectProcessActivation(aliveSupervision0, 420ms);
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 430ms, 10ms);
    expectEvaluation((toNS(420ms) + refCycle));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::deactivated, EStatus::ok}, 520ms);

    // Step 6: Report history buffer overflow (deactivation failed)
    expectCheckpointUpdate(aliveSupervision0, 50, EData::no_data_loss, 540ms, 1ms);
    expectProcessDeactivation(aliveSupervision0, 600ms);
    expectEvaluation(610ms, EData::data_loss);
    expectUpdateData(1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"ERROR", "EXPIRED", "buffer overflow"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), toNS(520ms));

    // Step 7: kOK - Correct amount of indication
    expectProcessDeactivation(aliveSupervision0, 620ms);
    expectProcessActivation(aliveSupervision0, 630ms);
    expectCheckpointUpdate(aliveSupervision0, 8, EData::no_data_loss, 640ms, 10ms);
    expectEvaluation(toNS(630ms) + refCycle);

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::deactivated, EStatus::ok}, 730ms);

    // Step 8: Report history buffer overflow (sync event failed)
    expectCheckpointUpdate(aliveSupervision0, 50, EData::no_data_loss, 750ms, 1ms);
    expectEvaluation(810ms, EData::data_loss);
    expectUpdateData(1U);

    logCheck.capture();
    aliveSupervision0.evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"ERROR", "EXPIRED", "buffer overflow"}});

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::expired);
    ASSERT_EQ(aliveSupervision0.getTimestamp(), toNS(730ms));
}

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify time sorted checkpoint reporting events and process state events**
///
/// _`VerifyTimeSortedEvents`
///
/// ========= ================================================================================ =========================
/// Test Step         Description                                                              Expected value of
///                                                                                            Status and Timestamp
/// ========= ================================================================================ =========================
///   Setup   | Used configuration `CfgWithFailedCyclesToleranceEquals9`_                       Deactivated
///           | NOTE: Sorting of events can be verified for unsorted checkpoints
///           | and process state events in this test. Sorting within process
///           | state events cannot be verified in UT. This has to be verified in
///           | higher tests. (e.g, component test)
///     1     | Report below unsorted events to trigger minimum alive error:
///           |  deactivation: 120ms                                                            Events are sorted.
///           |  4 checkpoints: from 20ms                                                       OK, Failed, Deactivated,
///           |  activation: 10ms                                                               deactivation:120ms
///     2     | Report below unsorted events to trigger minimum alive error:
///           |  4 checkpoints: from 220ms                                                      Events are sorted.
///           |  deactivation: 320ms                                                            OK, Failed, Deactivated,
///           |  activation: 210ms                                                              deactivation:320ms
/// ========= ================================================================================ =========================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, VerifyTimeSortedEvents)
{
    // Construct
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals9);
    supervision::Alive aliveSupervision0(cfg);
    aliveSupervision0.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};

    ASSERT_EQ(aliveSupervision0.getStatus(), EStatus::deactivated);

    // 1
    expectProcessDeactivation(aliveSupervision0, 120ms);
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 20ms, 5ms);
    expectProcessActivation(aliveSupervision0, 10ms);
    expectEvaluation((toNS(10ms) + 2 * refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok, EStatus::failed, EStatus::deactivated}, 120ms);

    // 2
    expectCheckpointUpdate(aliveSupervision0, 4, EData::no_data_loss, 220ms, 5ms);
    expectProcessDeactivation(aliveSupervision0, 320ms);
    expectProcessActivation(aliveSupervision0, 210ms);
    expectEvaluation((toNS(210ms) + 2 * refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision0, {EStatus::ok, EStatus::failed, EStatus::deactivated}, 320ms);
}

class Alive_UT_Status_deactivated_ParameterizedCheckpointCount : public Alive_UT_Status_deactivated,
                                                                 public ::testing::WithParamInterface<uint32_t>
{
};

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify transitions not covered by requirement based testing**
///
/// _`VerifyASTransitions`
///
/// ========= =========================================================== ================ =================== ==============================
/// Test Step         Description                                         Expected value   Expected value      Expected value of
///                                                                       of getStatus()   getTimestamp()      getProcessExecutionError()
/// ========= =========================================================== ================ =================== ==============================
///   Setup   Used configuration
///           `CfgWithFailedCyclesToleranceEquals9`_                      Deactivated
///     1     Verify initial state                                        Deactivated
///     2     Supervised Process activeFG[0] kRunning                     Ok               activation:9ms
///           with ProcessExecutionError 55
///     3     Report invalid checkpoints in reference cycle
///           (process activation:9ms)
///           Test Run 1: 5 checkpoint reported                           Failed           refCycleEnd:109ms   kDefaultProcessExecutionError
///           Test Run 2: 12 checkpoints reported                         Failed           refCycleEnd:109ms   kDefaultProcessExecutionError
///     4     Supervised Process activeFG[0] terminating                  Deactivated      deactivation:111ms
///     5     Supervised Process activeFG[0] kRunning                     Ok               activation:211ms
///           with ProcessExecutionError 66
///     6     Report invalid checkpoint for the next 10 reference cycles
///           (process activation:211ms)
///           Test Run 1: 5 checkpoint reported                           Expired          refCycleEnd:1211ms  66
///           Test Run 2: 12 checkpoints reported                         Expired          refCycleEnd:1211ms  66
///     7     Supervised Process activeFG[0] terminating                  Deactivated      deactivation:1215ms
/// ========= =========================================================== ================ =================== ==============================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(Alive_UT_Status_deactivated_ParameterizedCheckpointCount, VerifyASTransitions)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgWithFailedCyclesToleranceEquals9);
    supervision::Alive aliveSupervision(cfg);
    aliveSupervision.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};

    const uint32_t kCheckpointCount = GetParam();
    const ifexm::ProcessCfg::ProcessExecutionError processExecutionErrorFirst = 55U;
    const ifexm::ProcessCfg::ProcessExecutionError processExecutionErrorSecond = 66U;
    timers::mockReturnValueGetMonotonicSystemClock = toNS(10ms);  // absolute time 10ms

    // Step 1: Verify initial state
    ASSERT_EQ(aliveSupervision.getStatus(), EStatus::deactivated);

    // Step 2: Supervised Process activeFG[0] kRunning
    expectProcessActivation(aliveSupervision, 9ms, processExecutionErrorFirst);
    expectEvaluation(10ms);

    evaluateSupervisionStatus(aliveSupervision, {EStatus::ok}, 9ms);

    // Step 3: Report checkpointCount checkpoints in reference cycle
    expectCheckpointUpdate(aliveSupervision, kCheckpointCount, EData::no_data_loss, 11ms, 5ms);
    expectEvaluation((toNS(9ms) + refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision, {EStatus::failed}, 9ms + toMS(refCycle));
    ASSERT_THAT(aliveSupervision.getProcessExecutionError(),
                ::testing::Eq(ifexm::ProcessCfg::kDefaultProcessExecutionError));

    // Step 4: Supervised Process activeFG[0] terminating
    expectProcessDeactivation(aliveSupervision, 111ms);
    expectEvaluation((toNS(111ms) + refCycle + 1));

    evaluateSupervisionStatus(aliveSupervision, {EStatus::deactivated}, 111ms);

    // Step 5: Supervised Process activeFG[0] kRunning
    expectProcessActivation(aliveSupervision, 211ms, processExecutionErrorSecond);
    expectEvaluation(toNS(211ms) + 1);

    evaluateSupervisionStatus(aliveSupervision, {EStatus::ok}, 211ms);

    // Step 6: Report checkpointCount checkpoint for each of the next 10 reference cycles, which leads to subsequent
    // failed states and finally expired state
    expectUpdateData(2U);
    logCheck.capture();
    for (uint8_t cycle{0U}; cycle < 10U; cycle++)
    {
        expectCheckpointUpdate(aliveSupervision, kCheckpointCount, EData::no_data_loss,
                               (toNS(211ms) + (cycle * refCycle)), toNS(5ms));
        expectEvaluation((toNS(211ms) + ((cycle + 1) * refCycle) + 1));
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

    ASSERT_EQ(aliveSupervision.getStatus(), EStatus::expired);
    ASSERT_EQ(aliveSupervision.getTimestamp(), toNS(1211ms));
    ASSERT_THAT(aliveSupervision.getProcessExecutionError(), ::testing::Eq(processExecutionErrorSecond));

    // Step 7: Supervised Process activeFG[0] terminating
    expectProcessDeactivation(aliveSupervision, 1215ms);
    expectEvaluation(toNS(1211ms) + refCycle + 1);

    evaluateSupervisionStatus(aliveSupervision, {EStatus::deactivated}, 1215ms);
}

INSTANTIATE_TEST_CASE_P(
    TestingTooFewAndTooManyCheckpoints, Alive_UT_Status_deactivated_ParameterizedCheckpointCount,
    ::testing::Values(kDefaultMinAliveIndications - 1, kDefaultMaxAliveIndications + 1),
    [](const ::testing::TestParamInfo<Alive_UT_Status_deactivated_ParameterizedCheckpointCount::ParamType>& info)
    {
        const std::string name = "CheckpointCount_" + std::to_string(static_cast<int>(info.param));
        return name;
    });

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

// clang-format off
/// @page AliveUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data corruption of aliveStatus (Default Switch case)**
///
/// _`VerifyASDataCorruption`
///
/// ========= =========================================================== ================ ==================
/// Test Step         Description                                         Expected value    Expected value
///                                                                       of getStatus()    getTimestamp()
/// ========= =========================================================== ================ ==================
///   Setup   Used configuration `CfgASCommon`_                           Deactivated
///     1     Activate Alive Supervision                                  Ok                activation:9ms
///     2     Force data corruption of aliveStatus                        Expired           data_loss:10ms
/// ========= =========================================================== ================ ==================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Alive_UT_Status_deactivated, VerifyASDataCorruption)
{
    auto cfg = aliveSupervisionCfgs.at(kCfgASCommon);
    AliveCorruptData aliveSupervision(cfg);
    aliveSupervision.attachObserver(*supervision::s_mockLocal_p);
    auto refCycle{cfg.aliveReferenceCycle};

    // 1
    expectProcessActivation(aliveSupervision, 9ms);
    expectEvaluation(10ms);

    evaluateSupervisionStatus(aliveSupervision, {EStatus::ok}, 9ms);
    // 2
    expectEvaluation((toNS(9ms) + refCycle));
    constexpr uint32_t k_invalidStatus{42U};
    aliveSupervision.forceStatus(k_invalidStatus);  // Force Data Corruption

    evaluateSupervisionStatus(aliveSupervision, {EStatus::expired}, 10ms);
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
    delete supervision::s_mockProcessStateTracker_p;

    return testResult;
}
