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

#include <ara/core/core_error_domain.h>
#include <ara/core/vector.h>

#include <type_traits>

// This hack is unfortunately needed to cover the data corruption switch/case block
#define private public
#include "bosch/vrte/saf/supervision/Global.hpp"
#undef private

#include "MockFunctionGroup.hpp"
#include "MockLocal.hpp"
#include "MockNotification.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "MockRecoveryActionImpl.hpp"
#include "bosch/vrte/saf/factory/StaticConfig.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "xaap/vrte/saf/recovery/supervision/recoveryaction_skeleton.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of class Global
///
/// @page GlobalUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Global_UT
///     :id: TS_UT_SUPERVISION-GLOBAL
///     :status: accepted
///     :tests:
///        SC_BOSCH_VRTE_SAF_SUPERVISION,
///        DD_DATA_LOSS_EVENT,
///        DD_SUPERVISION_GLOBAL_EXPIRATION_TIMER_FUNC_GROUP_CHANGES,
///        DD_SUPERVISION_GLOBAL_STOPPED_INTERNAL_ERROR_SUPERVISION_TYPE,
///        SWS_SAF_GLOBAL_SUPERVISION_TRANSITION_00001,
///        SWS_PHM_00216,
///        SWS_PHM_01137
///     :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_SWS_PHM_00101,
///         test_SWS_PHM_00216,
///         test_SWS_PHM_00218,
///         test_SWS_PHM_00220,
///         test_SWS_PHM_00222,
///         test_SWS_PHM_00223,
///         test_SWS_PHM_00224,
///         test_SWS_PHM_00225,
///         test_SWS_PHM_00227,
///         test_SWS_PHM_00228,
///         test_SWS_PHM_00229,
///         test_SWS_PHM_00231,
///         test_SWS_PHM_00234,
///         test_SWS_PHM_00235,
///         test_SWS_PHM_00236,
///         test_SWS_PHM_00237,
///         test_SWS_PHM_00238,
///         test_SWS_PHM_00239,
///         test_SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Global Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a binary test level.
///
///         Please not that Software Requirements are only linked for simplification of an change impact analysis
///         In the reports for PHM they will not be counted as fully proving the requirement, this is expected
///         on binary level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for class Global.
///         Test design consists of:
///
///             * Equivalence classes for configuration parameters with boundary analysis
///             * Requirements-based tests
///             * State Transition Testing, covering each transition including the boundaries of transition conditions
///             * Interface has been tested by covering input arguments with equivalence classes and boundary analysis
///
///         A Global supervision is configured by the following struct :cpp:class:`bosch::vrte::saf::supervision::GlobalSupervisionCfg`.
///         Additionally, Local Supervisions and recovery notifications can be registered to the Global Supervision using: 
///         :cpp:func:`bosch::vrte::saf::supervision::Global::registerLocalSupervision`
///         :cpp:func:`bosch::vrte::saf::supervision::Global::registerRecoveryNotification`
///
///         For the configuration, the following equivalence classes exist:
///
///         +---------------------+--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         | Parameter           | Type         | Class                             | Configuration                                                                   |
///         +=====================+==============+===================================+=================================================================================+
///         | cfgName_p           | Valid        | [any string]                      | | multi-char string: `CfgGlobalCommon`_ (`ConfigName_IsCorrectlyCopied`_)       |
///         |                     |              |                                   | | empty string: `CfgGlobalEmptyName`_                                           |
///         |                     |              |                                   | | long string: `CfgLongName`_                                                   |
///         |                     +--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         |                     | Invalid      | [nullptr]                         | Case covered by tooling, mandatory DSL value [ERROR_ID: VRTE_AS_021]            |
///         +---------------------+--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         | functionGroupStates | Valid        | [>= 1 FG State configured &&      | | 1: `cfgUpperBoundaryExpiredTolerance`_                                        |
///         |                     |              | value 0 <= INT16_MAX]             | | 2: `CfgGlobalCommon`_                                                         |
///         |                     +--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         |                     | Invalid      | [no FG State configured]          | Case covered by tooling, mandatory DSL value                                    |
///         |                     |              |                                   | [PhmGlobalSupervision.refFunctionGroupStates]                                   |
///         +---------------------+--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         | expiredTolerances   | Valid        | [>= 1 expiredTolerances &&        | | 0: `CfgGlobalCommon`_ (`ReqBasedTest_SWS_PHM_00101_00229_FAILED_to_STOPPED`_) |
///         |                     |              | 0ns <= value <= 10min]            | | 100: `CfgGlobalCommon`_ (`ReqBasedTest_SWS_PHM_00224_OK_to_EXPIRED`_)         |
///         |                     |              |                                   | | 10min: `cfgUpperBoundaryExpiredTolerance`_                                    |
///         |                     +--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         |                     | Invalid      | [0 expiredTolerances ||           | Case covered by tooling, mandatory DSL value                                    |
///         |                     |              |  value > 10min]                   | [PhmGlobalSupervision.refFunctionGroupStates.expiredSupervisionTolerance]       |
///         |                     |              |                                   | :need:`CONSTR_SAF_GLOBAL_SUPERVISION_EXPIRED_SUPERVISION_TOLERANCE`             |
///         +---------------------+--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         | localEventBufferSize| Valid        | [0 <= UINT16_MAX]                 | | 0: `cfgLowerBoundarylocalEventBufferSize`_                                    |
///         |                     |              |                                   | | 10: `CfgGlobalCommon`_ (`VerifyGlobal_InCaseOfNoDataLoss`_)                   |
///         |                     |              |                                   | | UINT16_MAX: `cfgUpperBoundarylocalEventBufferSize`_                           |
///         +---------------------+--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         | registered          | Valid        | [At least one Local]              | `CfgGlobalCommon`_ (`ReqBasedTest_SWS_PHM_00220_DEACTIVATED_to_OK`_)            |
///         | Local               +--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         | Supervisions        | Invalid      | [No supervision registered]       | `CfgGlobalCommon`_ (`VerifyGlobal_WithoutLocalSupervisions`_)                   |
///         +---------------------+--------------+-----------------------------------+---------------------------------------------------------------------------------+
///         | registered          | Valid        | [>= 0 recovery notifications]     | | 0: `VerifyGlobal_WithoutRecoveryNotification`_                                |
///         | Recovery            |              |                                   | | 1: `CfgGlobalCommon`_ (`VerifyGlobal_Data_Corruption`_)                       |
///         | Notifications       |              |                                   | | 2: `CfgGlobalCommon`_ (`ReqBasedTest_SWS_PHM_00101_00225_OK_to_STOPPED`_)     |
///         +---------------------+--------------+-----------------------------------+---------------------------------------------------------------------------------+
///
///     Each configuration is covered with at least one test case:
///
///       +----------------------------------------+-----------------------------------------------------+-----------------------------------------------------------------------------+
///       | Cfg Id                                 |  Parameters                                         |  Test Case                                                                  |
///       +========================================+=====================================================+=============================================================================+
///       | _`CfgGlobalCommon`                     | | cfgName_p: "CfgGlobalCommon"                      | | `ReqBasedTest_SWS_PHM_00220_DEACTIVATED_to_OK`_                           |
///       |                                        | | localEventBufferSize: 10                          | | `ConfigName_IsCorrectlyCopied`_                                           |
///       |                                        | | refFuntionGroupStates_r: [10, 42, 99]             | | `ReqBasedTest_SWS_PHM_00223_OK_to_FAILED`_                                |
///       |                                        | | expiredTolerances_r: [0, 100ms, 50ms]             | | `VerifyDataLoss_FromDifferentGlobalSupervisionStates`_                    |
///       |                                        | |                                                   | | `GlobalSupervisionEvaluation_UpdatedExpirationTolerance`_                 |
///       |                                        |                                                     | | `VerifyGlobal_WithoutLocalSupervisions`_                                  |
///       |                                        |                                                     | | `VerifyGlobal_WithoutRecoveryNotification`_                               |
///       |                                        |                                                     | | `ReqBasedTest_SWS_PHM_00101_00225_OK_to_STOPPED`_                         |
///       |                                        |                                                     | | [...]                                                                     |
///       +----------------------------------------+-----------------------------------------------------+-----------------------------------------------------------------------------+
///       | _`CfgGlobalEmptyName`                  | | cfgName_p: ""                                     | `ConfigName_IsCorrectlyCopied`_                                             |
///       |                                        | | localEventBufferSize: 20                          |                                                                             |
///       |                                        | | refFuntionGroupStates_r: [10]                     |                                                                             |
///       |                                        | | expiredTolerances_r: [0]                          |                                                                             |
///       +----------------------------------------+-----------------------------------------------------+-----------------------------------------------------------------------------+
///       | _`CfgLongName`                         | | cfgName_p: "A" (length: 1000024)                  | `ConfigName_IsCorrectlyCopied`_                                             |
///       |                                        | | localEventBufferSize: 30                          |                                                                             |
///       |                                        | | refFuntionGroupStates_r: [10]                     |                                                                             |
///       |                                        | | expiredTolerances_r: [0]                          |                                                                             |
///       +----------------------------------------+-----------------------------------------------------+-----------------------------------------------------------------------------+
///       | _`cfgLowerBoundaryExpiredTolerance`    | | cfgName_p: "cfgLowerBoundaryExpiredTolerance"     | `ConfigName_IsCorrectlyCopied`_                                             |
///       |                                        | | localEventBufferSize: 30                          |                                                                             |
///       |                                        | | refFuntionGroupStates_r: [10]                     |                                                                             |
///       |                                        | | expiredTolerances_r: [0]                          |                                                                             |
///       +----------------------------------------+-----------------------------------------------------+-----------------------------------------------------------------------------+
///       | _`cfgUpperBoundaryExpiredTolerance`    | | cfgName_p: "cfgUpperBoundaryExpiredTolerance"     | | `VerifyMaxExpiredSupervisionTolerance_via_evaluate`_                      |
///       |                                        | | localEventBufferSize: 30                          | | `VerifyMaxExpiredSupervisionTolerance_via_minmaxActiveFunctionGroupState`_|
///       |                                        | | refFuntionGroupStates_r: [1, UINT16_MAX]          | | `VerifyMaxExpiredSupervisionTolerance_via_localSupervision`_              |
///       |                                        | | expiredTolerances_r: [10min, 10min]               | |                                                                           |
///       +----------------------------------------+-----------------------------------------------------+-----------------------------------------------------------------------------+
///       | _`cfgLowerBoundarylocalEventBufferSize`| | cfgName_p: "cfgLowerBoundarylocalEventBufferSize" | `VerifyDataLoss_WithLowerAndUpperBoundaryBufferSizes`_                      |
///       |                                        | | localEventBufferSize: 0                           |                                                                             |
///       |                                        | | refFuntionGroupStates_r: [10, 42, 99]             |                                                                             |
///       |                                        | | expiredTolerances_r: [0, 100ms, 50ms]             |                                                                             |
///       +----------------------------------------+-----------------------------------------------------+-----------------------------------------------------------------------------+
///       | _`cfgUpperBoundarylocalEventBufferSize`| | cfgName_p: "cfgUpperBoundarylocalEventBufferSize" | `VerifyDataLoss_WithLowerAndUpperBoundaryBufferSizes`_                      |
///       |                                        | | localEventBufferSize: UINT16_MAX                  |                                                                             |
///       |                                        | | refFuntionGroupStates_r: [10, 42, 99]             |                                                                             |
///       |                                        | | expiredTolerances_r: [0, 100 * 1000 * 1000,       |                                                                             |
///       |                                        | | 50 * 1000 * 1000]                                 |                                                                             |
///       +----------------------------------------+-----------------------------------------------------+-----------------------------------------------------------------------------+
///
///
///     The core logic of Global Supervision can be modeled as a state transition table based on the state machine from detailed design :ref:`Global Supervision state machine<supervision-state-machine-overview>`:
///
///     .. uml:: global-supervision-state-machine.puml
///
///     Each transition is covered by at least one test.
///
///     Note: The process state (ifexm::ProcessState::EProcState) is not verifed in Global_UT as it is not part the Global supervision source implementaion.
///
///         +-------------+------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         | State       | Input                              | Action                              | Target State |  TestCase                                                                  | 
///         +=============+====================================+=====================================+==============+============================================================================+
///         | Deactivated | None                               | None                                | Deactivated  | `VerifyGlobalNoop_InAllStates`_                                            |
///         |             |                                    |                                     |              | `ReqBasedTest_SWS_PHM_00218_Initialize_kDeactivated`_                      |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | Data Loss                          | Notify all registered               | Stopped      | `VerifyDataLoss_FromDifferentGlobalSupervisionStates`_                     |
///         |             |                                    | RecoveryNotifications               |              | `VerifyGlobal_InCaseOfDataLoss_CausedByFGStateUpdate`_                     |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 OK && 0 Failed && 0 Expired] | None                                | Ok           | `ReqBasedTest_SWS_PHM_00220_DEACTIVATED_to_OK`_                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Failed && 0 Expired]         | None                                | Failed       | `ReqBasedTest_SWS_PHM_00237_DEACTIVATED_to_FAILED`_                        |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | None                                | Expired      | `ReqBasedTest_SWS_PHM_00238_DEACTIVATED_to_EXPIRED`_                       |
///         |             | > 0 expiredTolerance]              |                                     |              |                                                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [All Deactivated]                  | None                                | Deactivated  | `VerifyGlobal_Deactivated_to_Deactivated`_                                 |
///         |             |                                    |                                     |              |                                                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | Notify all registered               | Stopped      | `ReqBasedTest_SWS_PHM_00101_00239_DEACTIVATED_to_STOPPED_via_MinDebounce`_ |
///         |             | reached expiredTolerance/          | RecoveryNotifications               |              | `VerifyMaxExpiredSupervisionTolerance_via_evaluate`_                       |
///         |             | unknown FG state]                  |                                     |              | `Default_Debouncing_Unknown_FunctionGroupState`_                           |
///         +-------------+------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         | Ok          | None                               | None                                | Ok           | `VerifyGlobalNoop_InAllStates`_                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | Data Loss                          | Notify all registered               | Stopped      | `VerifyDataLoss_FromDifferentGlobalSupervisionStates`_                     |
///         |             |                                    | RecoveryNotifications               |              | `VerifyGlobal_InCaseOfDataLoss_CausedByLocalSupervisionUpdate`_            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 OK && 0 Failed && 0 Expired] | None                                | Ok           | `ReqBasedTest_SWS_PHM_00222_OK_to_DEACTIVATED`_                            |
///         |             |                                    |                                     |              | `VerifyGlobal_InCaseOfNoDataLoss`_                                         |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Failed && 0 Expired]         | None                                | Failed       | `ReqBasedTest_SWS_PHM_00223_OK_to_FAILED`_                                 |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | None                                | Expired      | `ReqBasedTest_SWS_PHM_00224_OK_to_EXPIRED`_                                |
///         |             | > 0 expiredTolerance]              |                                     |              |                                                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [All Deactivated]                  | None                                | Deactivated  | `ReqBasedTest_SWS_PHM_00222_OK_to_DEACTIVATED`_                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | Notify all registered               | Stopped      | `ReqBasedTest_SWS_PHM_00101_00225_OK_to_STOPPED`_                          |
///         |             | reached expiredTolerance/          | RecoveryNotifications               |              | `Default_Debouncing_Unknown_FunctionGroupState`_                           |
///         |             | unknown FG state]                  |                                     |              |                                                                            |
///         +-------------+------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         | Failed      | None                               | None                                | Failed       | `VerifyGlobalNoop_InAllStates`_                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | Data Loss                          | Notify all registered               | Stopped      | `VerifyDataLoss_FromDifferentGlobalSupervisionStates`_                     |
///         |             |                                    | RecoveryNotifications               |              |                                                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 OK && 0 Failed && 0 Expired] | None                                | Ok           | `ReqBasedTest_SWS_PHM_00227_FAILED_to_OK`_                                 |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Failed && 0 Expired]         | None                                | Failed       | `VerifyGlobal_transition_Failed_to_Failed`_                                |
///         |             |                                    |                                     |              |                                                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | None                                | Expired      | `ReqBasedTest_SWS_PHM_00228_FAILED_to_EXPIRED`_                            |
///         |             | > 0 expiredTolerance]              |                                     |              |                                                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [All Deactivated]                  | None                                | Deactivated  | `ReqBasedTest_SWS_PHM_00222_FAILED_to_DEACTIVATED`_                        |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | Notify all registered               | Stopped      | `ReqBasedTest_SWS_PHM_00101_00229_FAILED_to_STOPPED`_                      |
///         |             | reached expiredTolerance/          | RecoveryNotifications               |              | `Default_Debouncing_Unknown_FunctionGroupState`_                           |
///         |             | unknown FG state]                  |                                     |              |                                                                            |
///         +-------------+------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         | Expired     | [> 0 expiredTolerance]             | None                                | Expired      | `VerifyGlobalNoop_InAllStates`_                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | Data Loss                          | Notify all registered               | Stopped      | `VerifyDataLoss_FromDifferentGlobalSupervisionStates`_                     |
///         |             |                                    | RecoveryNotifications               |              | `Transition_to_STOPPED_ClockError`_                                        |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 OK && 0 Failed && 0 Expired] | None                                | OK           | `VerifyGlobal_EXPIRED_to_OK`_                                              |
///         |             |                                    |                                     |              | `EXPIRED_to_OK_before_syncTimestamp1NS`_                                   |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Failed && 0 Expired]         | None                                | Failed       | `ReqBasedTest_SWS_PHM_00234_EXPIRED_to_FAILED`_                            |
///         |             |                                    |                                     |              | `EXPIRED_to_FAILED_before_syncTimestamp1NS`_                               |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | None                                | Expired      | `EXPIRED_to_EXPIRED_before_syncTimestamp1NS`_                              |
///         |             | > 0 expiredTolerance]              |                                     |              |                                                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | None                                | Expired      | `VerifyGlobal_ReevaluateExpirationTime_TimeNotExpired`_                    |
///         |             | updated expiredTolerance due to    |                                     |              |                                                                            |
///         |             | FG state change                    |                                     |              |                                                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [All Deactivated]                  | None                                | Deactivated  | `ReqBasedTest_SWS_PHM_00222_EXPIRED_to_DEACTIVATED`_                       |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | Notify all registered               | Stopped      | `ReqBasedTest_SWS_PHM_00101_00231_EXPIRED_to_STOPPED_via_evaluate`_        |
///         |             | reached expiredTolerance]          | RecoveryNotifications               |              | `ReqBasedTest_SWS_PHM_00101_00231_EXPIRED_to_STOPPED_via_update`_          |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired &&                   | Notify all registered               | Stopped      | `VerifyGlobal_ReevaluateExpirationTime_TimeExpired`_                       |
///         |             | reached expiredTolerance due to    | RecoveryNotifications               |              |                                                                            |
///         |             | FG state change                    |                                     |              |                                                                            |
///         +-------------+------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         | Stopped     | None                               | None                                | Stopped      | `VerifyGlobalNoop_InAllStates`_                                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | Data Loss                          | None                                | Stopped      | `VerifyDataLoss_FromDifferentGlobalSupervisionStates`_                     |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 OK && 0 Failed && 0 Expired] | None                                | OK           | `ReqBasedTest_SWS_PHM_00235_STOPPED_to_OK`_                                |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Failed && 0 Expired]         | None                                | FAILED       | `ReqBasedTest_SWS_PHM_00236_STOPPED_to_FAILED`_                            |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [>= 1 Expired]                     | None                                | Stopped      | `Verify_Global_STOPPED`_                                                   |
///         +             +------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///         |             | [All Deactivated]                  | None                                | Deactivated  | `ReqBasedTest_SWS_PHM_00222_STOPPED_to_DEACTIVATED`_                       |
///         +-------------+------------------------------------+-------------------------------------+--------------+----------------------------------------------------------------------------+
///
///     Equivalence classes for interface have been tested in the following test cases:
///
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | Interface                                                                                           | Equivalence Class                   | Test Case                                                 |
///         +=====================================================================================================+=====================================+===========================================================+
///         | `Global(bosch::vrte::saf::supervision::Global&&)`                                                   | Input:global[Any]                   | `VerifyGlobalDefaultMoveConstructor`_                     |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | `Global(const bosch::vrte::saf::supervision::GlobalSupervisionCfg)`                                 | Input:cfg=[Any]                     | `ConfigName_IsCorrectlyCopied`_                           |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Global::~Global`                                          | No input or output                  | Implicitly called in every test,                          |
///         |                                                                                                     |                                     | default destructor has no observable behavior             |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Global::registerLocalSupervision()`                       | Input:supervision=[Any]             | Supervisions registered for every test, see               |
///         |                                                                                                     |                                     | `Global_UT::SetUp`                                        |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Global::registerRecoveryNotification()`                   | Input:supervision=[Any]             | Supervisions registered for every test, see               |
///         |                                                                                                     |                                     | `Global_UT::SetUp`                                        |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | `bosch::vrte::saf::supervision::Global::updateData(const bosch::vrte::saf::ifexm::ProcessState&)`   | Input:processState=[Any]            | `GlobalSupervisionEvaluation_UpdatedExpirationTolerance`_ |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | `bosch::vrte::saf::supervision::Global::updateData(const bosch::vrte::saf::supervision::Local&)`    | Input:supervision=[Any]             | `ReqBasedTest_SWS_PHM_00101_00225_OK_to_STOPPED`_         |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Global::evaluate`                                         | Input:timestamp=[0...UINT64_MAX]    | `VerifyGlobalEvaluation_WithDifferentTimestamps`_         |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Global::getStatus`                                        | | Output:status=[kOk]               | `VerifyGlobalNoop_InAllStates`_                           |
///         |                                                                                                     | | Output:status=[kFailed]           |                                                           |
///         |                                                                                                     | | Output:status=[kExpired]          |                                                           |
///         |                                                                                                     | | Output:status=[kDeactivated]      |                                                           |
///         |                                                                                                     | | Output:status=[kStopped]          |                                                           |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------------------+
///
///     **Test cases**
///
///     .. doxygenpage:: GlobalUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

const ara::core::String kCfgCommon = "CfgGlobalCommon";
const ara::core::String kCfgEmptyName = "CfgGlobalEmptyName";
const ara::core::String kCfgLongName = "CfgLongName";
const ara::core::String kCfgLowerBoundaryExpiredTolerance = "cfgLowerBoundaryExpiredTolerance";
const ara::core::String kCfgUpperBoundaryExpiredTolerance = "cfgUpperBoundaryExpiredTolerance";
const ara::core::String kCfgLowerBoundarylocalEventBufferSize = "cfgLowerBoundarylocalEventBufferSize";
const ara::core::String kCfgUpperBoundarylocalEventBufferSize = "cfgUpperBoundarylocalEventBufferSize";

constexpr int16_t fgState1{10};
constexpr int16_t fgState2{42};
constexpr int16_t fgState3{99};
constexpr int16_t fgStateMin{0};
constexpr int16_t fgStateMax{INT16_MAX};

constexpr uint32_t execErrorMin{0U};
constexpr uint32_t execErrorMid1{100U};
constexpr uint32_t execErrorMid2{200U};
constexpr uint32_t execErrorMid3{300U};
constexpr uint32_t execErrorMax{UINT32_MAX};

const timers::NanoSecondType kMaxExpiredTolerances = 10 * 60 * 1000U * 1000U * 1000U;  // 10 min

class Global_UT : public ::testing::Test
{
public:
    Global_UT()
    {
        supervision::GlobalSupervisionCfg cfgCommon(threeActiveFunctionGroupStates, threeExpiredSupervisionTolerances);
        cfgCommon.cfgName_p = "CfgGlobalCommon";
        cfgCommon.localEventBufferSize = 10;
        globalConfigs.insert({kCfgCommon, cfgCommon});

        // CfgGlobalEmptyName configuration
        supervision::GlobalSupervisionCfg cfgEmptyName(oneActiveFunctionGroupState, oneExpiredSupervisionTolerances);
        cfgEmptyName.cfgName_p = "";
        cfgEmptyName.localEventBufferSize = 20;
        globalConfigs.insert({kCfgEmptyName, cfgEmptyName});

        // CfgLongName configuration
        supervision::GlobalSupervisionCfg cfgLongName(oneActiveFunctionGroupState, oneExpiredSupervisionTolerances);
        longString.assign(1000024, 'A');
        cfgLongName.cfgName_p = longString.c_str();
        cfgLongName.localEventBufferSize = 30;
        globalConfigs.insert({kCfgLongName, cfgLongName});

        supervision::GlobalSupervisionCfg cfgLowerBoundaryExpiredTolerance(oneActiveFunctionGroupState,
                                                                           minExpiredSupervisionTolerances);
        cfgLowerBoundaryExpiredTolerance.cfgName_p = "cfgLowerBoundaryExpiredTolerance";
        cfgLowerBoundaryExpiredTolerance.localEventBufferSize = 50;
        globalConfigs.insert({kCfgLowerBoundaryExpiredTolerance, cfgLowerBoundaryExpiredTolerance});

        supervision::GlobalSupervisionCfg cfgUpperBoundaryExpiredTolerance(minmaxActiveFunctionGroupState,
                                                                           maxExpiredSupervisionTolerances);
        cfgUpperBoundaryExpiredTolerance.cfgName_p = "cfgUpperBoundaryExpiredTolerance";
        cfgUpperBoundaryExpiredTolerance.localEventBufferSize = 50;
        globalConfigs.insert({kCfgUpperBoundaryExpiredTolerance, cfgUpperBoundaryExpiredTolerance});

        supervision::GlobalSupervisionCfg cfgLowerBoundarylocalEventBufferSize(threeActiveFunctionGroupStates,
                                                                               threeExpiredSupervisionTolerances);
        cfgLowerBoundarylocalEventBufferSize.cfgName_p = "cfgLowerBoundarylocalEventBufferSize";
        cfgLowerBoundarylocalEventBufferSize.localEventBufferSize = 0;
        globalConfigs.insert({kCfgLowerBoundarylocalEventBufferSize, cfgLowerBoundarylocalEventBufferSize});

        supervision::GlobalSupervisionCfg cfgUpperBoundarylocalEventBufferSize(threeActiveFunctionGroupStates,
                                                                               threeExpiredSupervisionTolerances);
        cfgUpperBoundarylocalEventBufferSize.cfgName_p = "cfgUpperBoundarylocalEventBufferSize";
        cfgUpperBoundarylocalEventBufferSize.localEventBufferSize = UINT16_MAX;
        globalConfigs.insert({kCfgUpperBoundarylocalEventBufferSize, cfgUpperBoundarylocalEventBufferSize});
    }

    void SetUp() override
    {
        // Do nothing
    }

    template <typename globalSupervision, typename recoveryNotification>
    void registerRecoveryNotification(globalSupervision& f_global_r, recoveryNotification& f_recovery_r)
    {
        f_global_r.registerRecoveryNotification(f_recovery_r);
    }

    // Base case: No more values left to register
    template <typename globalSupervision>
    void registerLocalSupervisions(globalSupervision&)
    {
        // Base case does nothing, just ends the recursion
    }

    // Recursive function: Multiply each subsequent value with the multiplier
    template <typename globalSupervision, typename localSupervision, typename... Rest>
    void registerLocalSupervisions(globalSupervision& f_global_r, localSupervision& f_local_r, Rest&... rest)
    {
        f_global_r.registerLocalSupervision(f_local_r);
        registerLocalSupervisions(f_global_r, rest...);
    }

    // Main function to handle values
    template <typename... localSupervisions>
    void registerLocalSupervisions(localSupervisions&... rest)
    {
        registerLocalSupervisions(rest...);
    }

    void constructGlobalSupervision(supervision::Global& f_global_r)
    {
        f_global_r.registerLocalSupervision(localSupervision0);
        f_global_r.registerLocalSupervision(localSupervision1);
        f_global_r.registerLocalSupervision(localSupervision2);

        f_global_r.registerRecoveryNotification(recoveryNotification0);
        f_global_r.registerRecoveryNotification(recoveryNotification1);
    }

    void expectLocalSupervisionUpdate(supervision::Global& f_global_r, supervision::MockLocal& f_local_r,
                                      ara::phm::LocalSupervisionStatus f_status,
                                      supervision::ICheckpointSupervision::EType f_type,
                                      timers::NanoSecondType f_timeStampNanoSec,
                                      ifexm::ProcessCfg::ProcessExecutionError f_execError = execErrorMid1)
    {
        EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(f_status));
        EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType()).WillOnce(Return(f_type));
        EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillOnce(Return(f_timeStampNanoSec));
        EXPECT_CALL(*supervision::s_mockLocal_p, getProcessExecutionError()).WillOnce(Return(f_execError));

        f_global_r.updateData(f_local_r);
    }

    void expectProcessChangeUpdate(supervision::Global& f_global_r, timers::NanoSecondType f_timeStampNanoSec,
                                   int16_t f_funGrpId,
                                   ifexm::ProcessState::EProcState f_state = ifexm::ProcessState::EProcState::init)
    {
        EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).Times(1).WillOnce(Return(f_state));
        if ((f_state == ifexm::ProcessState::EProcState::init) || (f_state == ifexm::ProcessState::EProcState::running))
        {
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).Times(1).WillOnce(Return(f_funGrpId));
            EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).Times(1).WillOnce(Return(f_timeStampNanoSec));
        }
        f_global_r.updateData(*ifexm::s_mockProcessState_p);
    }

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLocal_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(recovery::s_mockNotification_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(
            xaap::vrte::saf::recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ara::phm::s_mockRecoveryActionInstance_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ara::phm::s_mockRecoveryActionImpl_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
    }
    ~Global_UT()
    {
    }

    static constexpr std::uint16_t globalBufferSize{10};

    supervision::MockLocal localSupervision0;
    supervision::MockLocal localSupervision1;
    supervision::MockLocal localSupervision2;

    recovery::MockNotification recoveryNotification0;
    recovery::MockNotification recoveryNotification1;

    test::LogCheck logCheck;

    std::string longString;

    ara::core::Vector<int16_t> oneActiveFunctionGroupState{fgState1};
    ara::core::Vector<int16_t> twoActiveFunctionGroupStates{fgState1, fgState2};
    ara::core::Vector<int16_t> threeActiveFunctionGroupStates{fgState1, fgState2, fgState3};
    ara::core::Vector<int16_t> minmaxActiveFunctionGroupState{fgStateMin, fgStateMax};

    const timers::NanoSecondType expiredTolerance1{0};
    const timers::NanoSecondType expiredTolerance2{100 * 1000 * 1000};  // 100ms
    const timers::NanoSecondType expiredTolerance3{50 * 1000 * 1000};   // 50ms
    ara::core::Vector<timers::NanoSecondType> oneExpiredSupervisionTolerances{expiredTolerance1};
    ara::core::Vector<timers::NanoSecondType> twoExpiredSupervisionTolerances{expiredTolerance1, expiredTolerance2};
    ara::core::Vector<timers::NanoSecondType> threeExpiredSupervisionTolerances{expiredTolerance1, expiredTolerance2,
                                                                                expiredTolerance3};
    ara::core::Vector<timers::NanoSecondType> minExpiredSupervisionTolerances{
        std::numeric_limits<std::uint64_t>::min()};
    ara::core::Vector<timers::NanoSecondType> maxExpiredSupervisionTolerances{kMaxExpiredTolerances,
                                                                              kMaxExpiredTolerances};

    ara::core::Map<ara::core::String, supervision::GlobalSupervisionCfg> globalConfigs;
};

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test retrieval of GlobalSupervision config name**
///
/// _`ConfigName_IsCorrectlyCopied`
///
/// ========= ================================================================ =================
/// Test Step         Description                                              Expected value of
///                                                                            getConfigName()
/// ========= ================================================================ =================
///   Setup   Used configuration `CfgGlobalCommon`_, `CfgEmptyName`_ and
///           `CfgLongName`_
///     1     Retrieve global supervision config name (i.e. "CfgGlobalCommon") "CfgGlobalCommon"
///     2     Retrieve global supervision config name (i.e. "")                Empty string
///     3     Retrieve global supervision config name (i.e. 1000024 times "A") 1000024 times "A"
/// ========= ================================================================ =================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ConfigName_IsCorrectlyCopied)
{
    supervision::Global globalSupervision0(globalConfigs.at(kCfgCommon));
    ASSERT_THAT(globalSupervision0.getConfigName(), ::testing::StrEq("CfgGlobalCommon"));

    supervision::Global globalSupervision2(globalConfigs.at(kCfgEmptyName));
    ASSERT_THAT(globalSupervision2.getConfigName(), ::testing::StrEq(""));

    supervision::Global globalSupervision3(globalConfigs.at(kCfgLongName));
    ASSERT_THAT(globalSupervision3.getConfigName(), ::testing::StrEq(longString.c_str()));
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify global status with configured maximum ExpiredSupervisionTolerance**
///
/// | _`VerifyMaxExpiredSupervisionTolerance_via_evaluate`
/// | :need:`SWS_PHM_00101`
///
/// ========= ================================================================= ==================================
/// Test Step         Description                                               Expected Result
/// ========= ================================================================= ==================================
///   Setup   | Used configuration `cfgUpperBoundaryExpiredTolerance`_
///           | Construct globalSupervision0
///     1     Construct globalSupervision0 and register localSupervision0,
///           localSupervision1 and recoveryNotification0
///     2     Check configured name and initial status                          "cfgUpperBoundaryExpiredTolerance"
///                                                                             Status kDeactivated
///     3     Setup Function Group State INT16_MAX (10min debouncing)
///     4     Local Supervision 0: Report status Expired with timestamp         DLT Logs: EXPIRED, STOPPED
///           and evaluate globalSupervision0 with max timestamp (UINT64_MAX)   Status kStopped
///                                                                             (Due to supervision max timestamp
///                                                                             & overflow)
/// ========= ================================================================= ==================================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyMaxExpiredSupervisionTolerance_via_evaluate)
{
    // 1
    supervision::Global globalSupervision0(globalConfigs.at(kCfgUpperBoundaryExpiredTolerance));
    registerLocalSupervisions(globalSupervision0, localSupervision0, localSupervision1);
    registerRecoveryNotification(globalSupervision0, recoveryNotification0);

    // 2
    ASSERT_THAT(globalSupervision0.getConfigName(), ::testing::StrEq("cfgUpperBoundaryExpiredTolerance"));
    ASSERT_EQ(globalSupervision0.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 3
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision0, timeStamp, fgStateMax);

    // 4
    expectLocalSupervisionUpdate(globalSupervision0, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::aliveSupervision, timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    logCheck.capture();
    timeStamp = std::numeric_limits<std::uint64_t>::max();
    globalSupervision0.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}, {"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify global status with configured maximal ExpiredSupervisionTolerance**
///
/// _`VerifyMaxExpiredSupervisionTolerance_via_minmaxActiveFunctionGroupState`
///
/// ========= ================================================================= ===================================
/// Test Step         Description                                               Expected Result
/// ========= ================================================================= ===================================
///   Setup   | Used configuration `cfgUpperBoundaryExpiredTolerance`_
///           | Construct globalSupervision0
///     1     Construct globalSupervision0 and register localSupervision0,
///           localSupervision1 and recoveryNotification0
///     2     Check configured name and initial status                          "cfgUpperBoundaryExpiredTolerance"
///                                                                             Status kDeactivated
///     3     Setup Function Group State 0 (10min debouncing)
///     4     Local Supervision 0: Report status Expired with timestamp         DLT Log: EXPIRED
///           (1ns) and evaluate globalSupervision0 with                        Status kExpired
///           timestamp (10min)
///     5     Setup Function Group State INT16_MAX (10min debouncing)           DLT Log: STOPPED
///           with timestamp 10min and evaluate globalSupervision0              Status kStopped
///           with timestamp (10min + 1ns)                                      (toleranceEnd set to UINT64_MAX due
///                                                                             to overflow, timeout reached with
///                                                                             timestamp 10min)
/// ========= ================================================================= ===================================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyMaxExpiredSupervisionTolerance_via_minmaxActiveFunctionGroupState)
{
    // 1
    supervision::Global globalSupervision0(globalConfigs.at(kCfgUpperBoundaryExpiredTolerance));
    registerLocalSupervisions(globalSupervision0, localSupervision0, localSupervision1);
    registerRecoveryNotification(globalSupervision0, recoveryNotification0);

    // 2
    ASSERT_THAT(globalSupervision0.getConfigName(), ::testing::StrEq("cfgUpperBoundaryExpiredTolerance"));
    ASSERT_EQ(globalSupervision0.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 3
    uint64_t timeStamp = 1;
    expectProcessChangeUpdate(globalSupervision0, timeStamp, fgStateMin);

    // 4
    expectLocalSupervisionUpdate(globalSupervision0, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::aliveSupervision, timeStamp);

    logCheck.capture();
    globalSupervision0.evaluate(kMaxExpiredTolerances);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 5
    expectProcessChangeUpdate(globalSupervision0, kMaxExpiredTolerances,
                              fgStateMax);  // max timestamp (switched to stopped)
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    logCheck.capture();
    globalSupervision0.evaluate(kMaxExpiredTolerances + 1);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});
    ASSERT_EQ(globalSupervision0.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify global status with configured maximal ExpiredSupervisionTolerance**
///
/// _`VerifyMaxExpiredSupervisionTolerance_via_localSupervision`
///
/// ========= ================================================================= ==========================
/// Test Step         Description                                               Expected Result
/// ========= ================================================================= ==========================
///   Setup   | Used configuration `cfgUpperBoundaryExpiredTolerance`_
///           | Construct globalSupervision0
///     1     Construct globalSupervision0 and register localSupervision0,
///           localSupervision1 and recoveryNotification0
///     2     Check configured name and initial status                          Status kDeactivated
///     3     Setup Function Group State INT16_MAX (10min debouncing)
///     4     Local Supervision 0: Report status Expired with timestamp         DLT Log: EXPIRED
///           (1ns) and evaluate globalSupervision0 with timestamp (10min)      Status kExpired
///     5     Local Supervision 1: Report status Expired with timestamp         DLT Log: STOPPED
///           (10min) and evaluate globalSupervision0 with timestamp            Status kStopped
///           (10min + 1ns)
/// ========= ================================================================= ==========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyMaxExpiredSupervisionTolerance_via_localSupervision)
{
    // 1
    supervision::Global globalSupervision0(globalConfigs.at(kCfgUpperBoundaryExpiredTolerance));
    registerLocalSupervisions(globalSupervision0, localSupervision0, localSupervision1);
    registerRecoveryNotification(globalSupervision0, recoveryNotification0);

    // 2
    ASSERT_THAT(globalSupervision0.getConfigName(), ::testing::StrEq("cfgUpperBoundaryExpiredTolerance"));
    ASSERT_EQ(globalSupervision0.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 3
    uint64_t timeStamp = 1;
    expectProcessChangeUpdate(globalSupervision0, timeStamp, fgStateMax);

    // 4
    expectLocalSupervisionUpdate(globalSupervision0, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::aliveSupervision, timeStamp);

    logCheck.capture();
    globalSupervision0.evaluate(kMaxExpiredTolerances);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 5
    expectLocalSupervisionUpdate(globalSupervision0, localSupervision1, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision,
                                 kMaxExpiredTolerances);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    logCheck.capture();
    globalSupervision0.evaluate(kMaxExpiredTolerances + 1);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});
    ASSERT_EQ(globalSupervision0.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Construction of Global via defaulted move constructor**
///
/// _`VerifyGlobalDefaultMoveConstructor`
///
/// ========= ================================================================== ==============================
/// Test Step         Description                                                   Expectation
/// ========= ================================================================== ==============================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision1
///     1     Construct a global supervision globalSupervision1
///     2     Move global supervision globalSupervision1 to status kOK
///     3     Construct another global supervision object globalSupervision2
///           using the move constructor with globalSupervision1
///     4     Verify globalSupervision2 has the same state as globalSupervision1 | Successful equality check of
///           did at the time of the move construction                           | - getConfigName()
///                                                                              | - getStatus()
///                                                                              | for globalSupervision2
///                                                                              | and globalSupervision1
/// ========= ================================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobalDefaultMoveConstructor)
{
    // 1
    supervision::Global globalSupervision1(globalConfigs.at(kCfgCommon));
    ASSERT_THAT(globalSupervision1.getConfigName(), ::testing::StrEq("CfgGlobalCommon"));

    registerLocalSupervisions(globalSupervision1, localSupervision0);
    registerRecoveryNotification(globalSupervision1, recoveryNotification0);

    // 2
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision1, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::aliveSupervision, timeStamp);

    globalSupervision1.evaluate(timeStamp);

    // 3
    ASSERT_THAT(globalSupervision1.getConfigName(), ::testing::StrEq("CfgGlobalCommon"));
    ASSERT_THAT(globalSupervision1.getStatus(), Eq(ara::phm::GlobalSupervisionStatus::kOK));
    supervision::Global globalSupervision2(std::move(globalSupervision1));

    // 4
    ASSERT_THAT(globalSupervision2.getConfigName(), ::testing::StrEq("CfgGlobalCommon"));
    ASSERT_THAT(globalSupervision2.getStatus(), Eq(ara::phm::GlobalSupervisionStatus::kOK));
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global supervision initialize as Deactivated**
///
/// | _`ReqBasedTest_SWS_PHM_00218_Initialize_kDeactivated`
/// | :need:`SWS_PHM_00218`
///
/// ========= ==================================================== ===================
/// Test Step         Description                                  Expected Result
/// ========= ==================================================== ===================
///   Setup   Used configuration `CfgGlobalCommon`_
///     1     Construct globalSupervision and check initial status Status kDeactivated
/// ========= ==================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00218_Initialize_kDeactivated)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Global Supervision Deactivated -> Deactivated transition**
///
/// _`VerifyGlobal_Deactivated_to_Deactivated`
///
/// ========= ============================================== ===================
/// Test Step         Description                            Expected Result
/// ========= ============================================== ===================
///   Setup   Used configuration `CfgGlobalCommon`_
///     1     Construct and check initial status             Status kDeactivated
///     2     Local Supervision 0: Report status Deactivated Status kDeactivated
///           with different supervision type
/// ========= ============================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_Deactivated_to_Deactivated)
{
    // 1
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::aliveSupervision, timeStamp);

    globalSupervision.evaluate(100 * 1000 * 1000);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, timeStamp);

    globalSupervision.evaluate(100 * 1000 * 1000);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    globalSupervision.evaluate(100 * 1000 * 1000);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> OK (SWS_PHM_00220)**
///
/// | _`ReqBasedTest_SWS_PHM_00220_DEACTIVATED_to_OK`
/// | :need:`SWS_PHM_00220`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031`
///
/// ========= =============================================== ===================
/// Test Step         Description                             Expected Result
/// ========= =============================================== ===================
///   Setup   Used configuration `CfgGlobalCommon`_
///     1     Construct and check initial status              Status kDeactivated
///     2     Report localSupervision0, localSupervision1 and Status kOK
///           and localSupervision2 with status kDeactivated,
///           kOK and kDeactivated and verify global status
/// ========= =============================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00220_DEACTIVATED_to_OK)
{
    // 1
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::aliveSupervision, timeStamp);

    // 3
    logCheck.capture();
    // Dummy timestamp is used in the evaluate()
    // Timestamp will be evaluated only if LocalSupervisionStatus/GlobalSupervisionStatus is in expired state
    globalSupervision.evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> Failed (SWS_PHM_00237)**
///
/// | _`ReqBasedTest_SWS_PHM_00237_DEACTIVATED_to_FAILED`
/// | :need:`SWS_PHM_00237`
///
/// ========= ================================================= ===================
/// Test Step         Description                               Expected Result
/// ========= ================================================= ===================
///   Setup   Used configuration `CfgGlobalCommon`_
///     1     Construct and check initial status                Status kDeactivated
///     2     Report localSupervision0, localSupervision1 and   Status kFailed
///           and localSupervision2 with status kDeactivated,
///           kFailed and kDeactivated and verify global status
/// ========= ================================================= ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00237_DEACTIVATED_to_FAILED)
{
    // 1
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::aliveSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> Expired (SWS_PHM_00238)**
///
/// | _`ReqBasedTest_SWS_PHM_00238_DEACTIVATED_to_EXPIRED`
/// | :need:`SWS_PHM_00238`
///
/// ========= ================================================= ======================
/// Test Step         Description                               Expected Result
/// ========= ================================================= ======================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Update Function Group State 42 (100ms debouncing)
///     2     Check initial status                              Status kDeactivated
///     3     Local Supervision 0: Report status Expired        Status kExpired
///            (execErrorMin:0)                                 execError:execErrorMin
/// ========= ================================================= ======================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00238_DEACTIVATED_to_EXPIRED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // 1
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 2
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp,
                                 execErrorMin);

    logCheck.capture();
    globalSupervision.evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision.executionError, execErrorMin);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> STOPPED (SWS_PHM_00239) with the maximum expired tolerance**
///
/// | _`ReqBasedTest_SWS_PHM_00101_00239_DEACTIVATED_to_STOPPED_via_MinDebounce`
/// | :need:`SWS_PHM_00101`
/// | :need:`SWS_PHM_00239`
///
/// ========= ======================================================================= ===================
/// Test Step         Description                                                     Expected Result
/// ========= ======================================================================= ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Update Function Group State 10 (0ms debouncing)
///     2     Check initial status                                                    Status kDeactivated
///     3     Local Supervision 0: Report status Expired                              Status kStopped
/// ========= ======================================================================= ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00101_00239_DEACTIVATED_to_STOPPED_via_MinDebounce)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // 1
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 10);

    // 2
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED due to expired supervision tolerance"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from OK -> Deactivated (SWS_PHM_00222)**
///
/// | _`ReqBasedTest_SWS_PHM_00222_OK_to_DEACTIVATED`
/// | :need:`SWS_PHM_00222`
///
/// ========= ====================================================================== ========================
/// Test Step         Description                                                    Expected Result
/// ========= ====================================================================== ========================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Local Supervision 0: Report status Ok                                  Status kOK
///     2     Local Supervision 1: Report status Deactivated (0: Ok, 1: Deactivated) Status kOK
///     3     Local Supervision 0: Report status Deactivated (all Deactivated)       Status kDeactivated
/// ========= ====================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00222_OK_to_DEACTIVATED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // 1
    std::uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from OK to Failed**
///
/// | _`ReqBasedTest_SWS_PHM_00223_OK_to_FAILED`
/// | :need:`SWS_PHM_00223`
///
/// ========= ============================================== ===============
/// Test Step         Description                            Expected Result
/// ========= ============================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Local Supervision 0: Report status Ok          Status kOK
///     2     Report localSupervision1 and localSupervision2 Status kFailed
///           with status kFailed and kOK then
///           verify global status
/// ========= ============================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00223_OK_to_FAILED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // 1
    std::uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from OK -> Expired (SWS_PHM_00224)**
///
/// | _`ReqBasedTest_SWS_PHM_00224_OK_to_EXPIRED`
/// | :need:`SWS_PHM_00224`
///
/// ========= =================================================== =======================
/// Test Step         Description                                 Expected Result
/// ========= =================================================== =======================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     | Update Function Group State 42 (100ms debouncing)
///     2     | localSupervision0: Report status Ok               Status kOK,
///           | (execErrorMid1:0)                                 execError:default
///     3     | localSupervision1: Report status Expired          Status kExpired,
///           |  (execErrorMid2:200)                              execError:execErrorMid2
///           | localSupervision0: Report status OK
///           |  (execErrorMid1:100)
///           | localSupervision2: Report status OK
///           |  (execErrorMid3:300)
/// ========= =================================================== =======================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00224_OK_to_EXPIRED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // 1
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp,
                                 execErrorMid1);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
    ASSERT_EQ(globalSupervision.executionError, ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp,
                                 execErrorMid2);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp,
                                 execErrorMid1);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp,
                                 execErrorMid3);

    logCheck.capture();
    globalSupervision.evaluate(++timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision.executionError, execErrorMid2);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from OK -> Stopped (SWS_PHM_00225)**
///
/// | _`ReqBasedTest_SWS_PHM_00101_00225_OK_to_STOPPED`
/// | :need:`SWS_PHM_00101`
/// | :need:`SWS_PHM_00225`
///
/// ========= ===================================================================== =============================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== =============================
///   Setup   | Used configuration `cfgLowerBoundaryExpiredTolerance`_
///           | Construct globalSupervision and
///           | setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervision 1: Report status Expired                            Notify recoveryNotification0,
///                                                                                 and recoveryNotification1
///                                                                                 Status kStopped
/// ========= ===================================================================== =============================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00101_00225_OK_to_STOPPED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgLowerBoundaryExpiredTolerance));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 10);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GlobalSupervisionStatus enum values and type matches requirement definition**
///
/// | _`ReqBasedTest_SWS_PHM_00216_SupervisionStatusValues`
/// | :need:`SWS_PHM_00216`
///
/// ========= ==================================================== =================================
/// Test Step         Description                                  Expected Result
/// ========= ==================================================== =================================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Check global supervision status enum type            ara::phm::GlobalSupervisionStatus
///     2     Check global supervision status enum underlying type std::uint32_t
///     3     Check global supervision status values               5 enum values, integers 0-4
/// ========= ==================================================== =================================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00216_SupervisionStatusValues)
{
    // 1
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    const auto status = globalSupervision.getStatus();
    const bool hasCorrectType = std::is_same<decltype(status), const ara::phm::GlobalSupervisionStatus>();
    ASSERT_TRUE(hasCorrectType);

    // 2
    constexpr bool hasCorrectUnderlyingType =
        std::is_same<std::underlying_type_t<ara::phm::GlobalSupervisionStatus>, std::uint32_t>();
    ASSERT_TRUE(hasCorrectUnderlyingType);

    // 3
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kOK) == 0);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kFailed) == 1);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kExpired) == 2);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kStopped) == 3);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kDeactivated) == 4);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Failed -> Deactivated (SWS_PHM_00222)**
///
/// | _`ReqBasedTest_SWS_PHM_00222_FAILED_to_DEACTIVATED`
/// | :need:`SWS_PHM_00222`
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Local Supervision 0: Report status Failed                             Status kFailed
///     2     Local Supervisions: 1: Failed  0: Deactivated                         Status kFailed
///     3     Local Supervision 1: Report status Deactivated                        Status kDeactivated
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00222_FAILED_to_DEACTIVATED)
{
    // 1
    std::uint64_t timeStamp = 10 * 1000 * 1000;
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp);

    globalSupervision.evaluate(++timeStamp);

    logCheck.capture();
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
    logCheck.expectLogs(__LINE__, {});

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(++timeStamp);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Failed -> OK (SWS_PHM_00227)**
///
/// | _`ReqBasedTest_SWS_PHM_00227_FAILED_to_OK`
/// | :need:`SWS_PHM_00227`
///
/// ========= ===================================================================== ===============
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervisions: 0: Ok, 1: Failed                                  Status kFailed
///     3     Local Supervisions: 2: Failed  1: Ok                                  Status kFailed
///     4     Local Supervision 2: Report status Ok (0 and 1 still OK)              Status kOK
/// ========= ===================================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00227_FAILED_to_OK)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // 1
    std::uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    globalSupervision.evaluate(timeStamp);
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 4
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Failed -> Expired (SWS_PHM_00228)**
///
/// | _`ReqBasedTest_SWS_PHM_00228_FAILED_to_EXPIRED`
/// | :need:`SWS_PHM_00228`
///
/// ========= ================================================== ======================
/// Test Step         Description                                Expected Result
/// ========= ================================================== ======================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (10ms debouncing)
///     1     | Local Supervision 0: Report status Ok            Status kOK
///           |  (execErrorMax:U32_MAX)
///     2     | Local Supervision 0: Report status Failed        Status kFailed
///           |  (execErrorMax:U32_MAX)
///     3     | Local Supervision 0: Report status Expired       Status kExpired,
///           |  (execErrorMax:U32_MAX)                          execError:execErrorMax
/// ========= ================================================== ======================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00228_FAILED_to_EXPIRED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp,
                                 execErrorMax);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp,
                                 execErrorMax);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 3
    timeStamp = 11 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp,
                                 execErrorMax);

    logCheck.capture();
    timeStamp = 111 * 1000 * 1000 - 2;
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision.executionError, execErrorMax);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test global status transition from Failed -> Failed**
///
/// _`VerifyGlobal_transition_Failed_to_Failed`
///
/// ========= ========================================================= ==============
/// Test Step Description                                               Expected value
///                                                                     of getStatus()
/// ========= ========================================================= ==============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Report localSupervision0 (failed), localSupervision1 (ok) kFailed
///     2     Again report localSupervision0 (failed)                   kFailed
///     3     Again report localSupervision1 (failed)                   kFailed
///     4     Again report localSupervision0 (ok)                       kFailed
/// ========= ========================================================= ==============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_transition_Failed_to_Failed)
{
    // 1
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 5 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(5 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp);
    logCheck.capture();
    globalSupervision.evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp);
    logCheck.capture();
    globalSupervision.evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 4
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp);
    logCheck.capture();
    globalSupervision.evaluate(8 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Failed -> Stopped (SWS_PHM_00229)**
///
/// | _`ReqBasedTest_SWS_PHM_00101_00229_FAILED_to_STOPPED`
/// | :need:`SWS_PHM_00101`
/// | :need:`SWS_PHM_00229`
///
/// ========= ===================================================================== ===============
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervision 0: Report status Failed                             Status kFailed
///     3     Local Supervision 0: Report status Expired                            Status kStopped
/// ========= ===================================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00101_00229_FAILED_to_STOPPED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 10);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Deactivated (SWS_PHM_00222)**
///
/// | _`ReqBasedTest_SWS_PHM_00222_EXPIRED_to_DEACTIVATED`
/// | :need:`SWS_PHM_00222`
///
/// ========= ===================================================================== ===================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kExpired
///     2     Local Supervision 0-2: Report status Deactivated                      Status kDeactivated
/// ========= ===================================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00222_EXPIRED_to_DEACTIVATED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timeStamp = 20 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    timeStamp = 110 * 1000 * 1000 - 1;
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Ok (SWS_SAF_GLOBAL_SUPERVISION_TRANSITION_00001)**
///
/// _`VerifyGlobal_EXPIRED_to_OK`
///
/// ========= ===================================================================== ===============
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kExpired
///     2     Local Supervision 1&2: Report status OK                               Status kExpired
///     3     Local Supervision 0: Report status Deactivated (all other OK)         Status kOK
/// ========= ===================================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_EXPIRED_to_OK)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timeStamp = 50 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    globalSupervision.evaluate(timeStamp);
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    timeStamp = 60 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    logCheck.capture();
    timeStamp = 90 * 1000 * 1000;
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Ok in case the expiration timer would have**
/// **expired at the syncTimestamp**
///
/// This test case shall ensure that the timestamp from local supervision
/// update is used for debouncing while processing events from the history buffer.
///
/// _`EXPIRED_to_OK_before_syncTimestamp1NS`
///
/// ========= =========================================================== ===============
/// Test Step         Description                                         Expected Result
/// ========= =========================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired (timestamp 1ms)
///     2     Evaluation with sync timestamp 1ms                          Status kExpired
///     3     Local Supervision 1: Report status OK (timestamp 100ms)
///     4     Local Supervision 0: Report status OK
///           (timestamp 101ms - 1) before one nanosecond
///     5     Evaluation with sync timestamp 101ms                        Status kOK
/// ========= =========================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, EXPIRED_to_OK_before_syncTimestamp1NS)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // Sync timestamp is past the 100ms debouncing time
    uint64_t timeStamp = 101 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, 1 * 1000 * 1000, 42);

    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision,
                                 1 * 1000 * 1000);  // local 0 update EXPIRED

    // 1 & 2
    logCheck.capture();
    globalSupervision.evaluate(1 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3 & 4 & 5
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision,
                                 99 * 1000 * 1000);  // local 1 update OK
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision,
                                 101 * 1000 * 1000 - 1);  // local 0 update OK
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Failed (SWS_PHM_00234)**
///
/// | _`ReqBasedTest_SWS_PHM_00234_EXPIRED_to_FAILED`
/// | :need:`SWS_PHM_00234`
///
/// ========= ===================================================================== ===============
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kExpired
///     2     Local Supervision 1: Report status Failed      (0: Expired, 2: Ok)    Status kExpired
///     3     Local Supervision 0: Report status Deactivated (1: Failed, 2: Ok)     Status kFailed
/// ========= ===================================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00234_EXPIRED_to_FAILED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timeStamp = 17 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    timeStamp = 100 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    logCheck.capture();
    globalSupervision.evaluate(++timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Failed in case the expiration timer would have**
/// **expired at the syncTimestamp**
///
/// This test case shall ensure that the timestamp from local supervision
/// update is used for debouncing while processing events from the history buffer.
///
/// _`EXPIRED_to_FAILED_before_syncTimestamp1NS`
///
/// ========= =========================================================== ===============
/// Test Step         Description                                         Expected Result
/// ========= =========================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired (timestamp 1ms)
///     2     Evaluation with sync timestamp 1ms                          Status kExpired
///     3     Local Supervision 1: Report status OK (timestamp 100ms)
///     4     Local Supervision 0: Report status FAILED
///           (timestamp 101ms - 1) before one nanosecond
///     5     Evaluation with sync timestamp 101ms                        Status kFailed
/// ========= =========================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, EXPIRED_to_FAILED_before_syncTimestamp1NS)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // Sync timestamp is past the 100ms debouncing time
    uint64_t timeStamp = 101 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, 1 * 1000 * 1000, 42);

    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision,
                                 1 * 1000 * 1000);  // local 0 update EXPIRED

    // 1 & 2
    logCheck.capture();
    globalSupervision.evaluate(1 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3 & 4 & 5
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision,
                                 99 * 1000 * 1000);  // local 1 update OK
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision,
                                 101 * 1000 * 1000 - 1);  // local 0 update FAIL
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision reevaluates the current expiration time**
/// **if in state Expired whenever the expiration timeout changes due to localSupervision**
/// **state change (EXPIRED to FAILED to EXPIRED). Moves to stopped if timeout expired**
/// **according to new expiration timeout.**
///
/// _`ReevaluateExpirationTime_EXPIRED_FAILED_EXPIRED_STOPPED`
///
/// ========= ===================================================================== ===============
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired (timestamp 10ms)           Status kExpired
///     2     Local Supervision 0: Report status Failed (timestamp 11ms)            Status kFailed
///     3     Local Supervision 0: Report status Expired (timestamp 50ms)           Status kExpired
///     3     Evaluate with the new synctime stamp (timestamp 150ms)                Status kStopped
/// ========= ===================================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReevaluateExpirationTime_EXPIRED_FAILED_EXPIRED_STOPPED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timeStamp = 11 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 3
    timeStamp = 50 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    // past updated new time stamp with 1ns less then the expiredTolerance
    globalSupervision.evaluate(150 * 1000 * 1000 - 1);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 4
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    // evaluate with the new time stamp
    globalSupervision.evaluate(150 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Expired in case the expiration timer would**
/// **remains expired at the syncTimestamp**
///
/// This test case shall ensure that the timestamp from local supervision
/// update is used for debouncing while processing events from the history buffer.
///
/// _`EXPIRED_to_EXPIRED_before_syncTimestamp1NS`
///
/// ========= =========================================================== ===============
/// Test Step         Description                                         Expected Result
/// ========= =========================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired (timestamp 10ms)
///     2     Evaluation with sync timestamp 10ms                         Status kExpired
///     3     Evaluation with sync timestamp                              Status kExpired
///           (timestamp 101ms - 1) one nanosecond before debouncing
/// ========= =========================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, EXPIRED_to_EXPIRED_before_syncTimestamp1NS)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision,
                                 timeStamp);  // local 0 update EXPIRED

    // 2
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    timeStamp = 110 * 1000 * 1000 - 1;
    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Stopped via evaluate (SWS_PHM_00231)**
///
/// | _`ReqBasedTest_SWS_PHM_00101_00231_EXPIRED_to_STOPPED_via_evaluate`
/// | :need:`SWS_PHM_00101`
/// | :need:`SWS_PHM_00231`
///
/// ========= ===================================================================== ===============
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired (timestamp 10ms)           Status kExpired
///     2     Lapse 50ms (timestamp 60ms)                                           Status kExpired
///     3     Lapse 50ms - 1ns (timestamp 110ms - 1ns)                              Status kExpired
///     4     Lapse 50ms (timestamp 110ms)                                          Status kStopped
/// ========= ===================================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00101_00231_EXPIRED_to_STOPPED_via_evaluate)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timeStamp += 50 * 1000 * 1000;

    globalSupervision.evaluate(timeStamp);
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    globalSupervision.evaluate(110 * 1000 * 1000 - 1);
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 4
    timeStamp += 50 * 1000 * 1000;
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(110 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Stopped via update (SWS_PHM_00231)**
///
/// | _`ReqBasedTest_SWS_PHM_00101_00231_EXPIRED_to_STOPPED_via_update`
/// | :need:`SWS_PHM_00101`
/// | :need:`SWS_PHM_00231`
///
/// ========= ===================================================================== ===============
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kExpired
///     2     Local Supervision 1: Report status Expired 50ms lapsed                Status kExpired
///     3     Local Supervision 2: Report status Expired 50ms lapsed                Status kStopped
/// ========= ===================================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00101_00231_EXPIRED_to_STOPPED_via_update)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timeStamp += 50 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, timeStamp);

    globalSupervision.evaluate(timeStamp);
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    timeStamp += 50 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Stopped -> Deactivated (SWS_PHM_00222)**
///
/// | _`ReqBasedTest_SWS_PHM_00222_STOPPED_to_DEACTIVATED`
/// | :need:`SWS_PHM_00222`
///
/// ========= ===================================================================== ===================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kStopped
///     2     Local Supervision 0-2: Report status Deactivated                      Status kDeactivated
/// ========= ===================================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00222_STOPPED_to_DEACTIVATED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 10);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Stopped -> Ok (SWS_PHM_00235)**
///
/// | _`ReqBasedTest_SWS_PHM_00235_STOPPED_to_OK`
/// | :need:`SWS_PHM_00235`
///
/// ========= ====================================================================== ===============
/// Test Step         Description                                                    Expected Result
/// ========= ====================================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Expired                             Status kStopped
///     2     Local Supervision 2: Report status Ok                                  Status kStopped
///     3     Local Supervision 1: Report status Expired     (0: Expired, 2: Ok)     Status kStopped
///     4     Local Supervision 0: Report status Deactivated (1: Expired, 2: Ok)     Status kStopped
///     5     Local Supervision 1: Report status Deactivated (0: Deactivated, 2: Ok) Status kOk
/// ========= ====================================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00235_STOPPED_to_OK)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 10);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 4
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 5
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Stopped -> Failed (SWS_PHM_00236)**
///
/// | _`ReqBasedTest_SWS_PHM_00236_STOPPED_to_FAILED`
/// | :need:`SWS_PHM_00236`
///
/// ========= ================================================================= ===============
/// Test Step         Description                                               Expected Result
/// ========= ================================================================= ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Expired                        Status kStopped
///     2     Local Supervision 1: Report status Failed                         Status kStopped
///     3     Local Supervision 2: Report status OK                             Status kStopped
///     4     Local Supervision 0: Report status Deactivated (1: Failed, 2: Ok) Status kFailed
/// ========= ================================================================= ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00236_STOPPED_to_FAILED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 10);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision2, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 4
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kDeactivated,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Stopped -> Stopped when the local supervision expired**
/// **and reached expired tolerance**
///
/// _`Verify_Global_STOPPED`
///
/// ========= ================================================================= ===============
/// Test Step         Description                                               Expected Result
/// ========= ================================================================= ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 99 (50ms debouncing)
///     1     Local Supervision 0: Report status Expired                        Status kStopped
///     2     Setup Function Group State 42 (100ms debouncing)
///     3     Local Supervision 1: Report status Expired                        Status kStopped
/// ========= ================================================================= ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, Verify_Global_STOPPED)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp, 99);

    // 1
    timeStamp = 50 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    timeStamp = 100 * 1000 * 1000;
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}, {"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 2
    expectProcessChangeUpdate(globalSupervision, timeStamp, 42);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, ++timeStamp);

    globalSupervision.evaluate(++timeStamp);
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transitions to Stopped due to invalid clock**
///
/// | _`Transition_to_STOPPED_ClockError`
/// | :need:`SWS_PHM_00101`
///
/// ========= ======================================================================= =================
/// Test Step         Description                                                     Expected Result
/// ========= ======================================================================= =================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     | Local Supervision 0: Report status Expired                            Status kExpired
///           |  (execErrorMid1:100)
///     2     | Force clock error                                                     Status kStopped,
///           |                                                                       execError:default
/// ========= ======================================================================= =================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, Transition_to_STOPPED_ClockError)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp,
                                 execErrorMid1);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
    ASSERT_EQ(globalSupervision.executionError, execErrorMid1);

    // 2
    timeStamp = 0;  // Force Clock Error
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
    ASSERT_EQ(globalSupervision.executionError, ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

class GlobalCorruptData : public supervision::Global
{
public:
    GlobalCorruptData(const supervision::GlobalSupervisionCfg& f_globalCfg_r) : Global(f_globalCfg_r)
    {
    }

    void forceStatus(uint32_t f_state)
    {
        globalStatus = static_cast<ara::phm::GlobalSupervisionStatus>(f_state);
    }
};

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data corruption of globalStatus (Default Switch case)**
///
/// _`VerifyGlobal_Data_Corruption`
///
/// ========= ================================================== =============================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =============================
///   Setup   Used configuration `CfgGlobalCommon`_
///     1     Construct and check initial status                 Status kDeactivated
///     2     Force data corruption of globalStatus
///     3     Local Supervision 0: Report status OK              Notify recoveryNotification0,
///                                                              Status Stopped,
///                                                              execError:default
/// ========= ================================================== =============================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_Data_Corruption)
{
    GlobalCorruptData corruptedGlobalSupervision(globalConfigs.at(kCfgCommon));

    // 1
    corruptedGlobalSupervision.registerLocalSupervision(localSupervision0);
    corruptedGlobalSupervision.registerRecoveryNotification(recoveryNotification0);
    ASSERT_EQ(corruptedGlobalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    corruptedGlobalSupervision.forceStatus(42);  // Force Data Corruption

    // 3
    uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(corruptedGlobalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    logCheck.capture();
    corruptedGlobalSupervision.evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED due to data corruption"}});

    ASSERT_EQ(corruptedGlobalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
    ASSERT_EQ(corruptedGlobalSupervision.executionError, ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision evaluates multiple local supervision events**
/// **correctly within the same evaluate() call**
///
/// _`GlobalSupervisionEvaluation_MultipleLocalSupervisionUpdates`
///
/// ========= ================================================== ===============
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///     1     local supervision 0: Report status expired          Status Expired
///     2     local supervision 1: Report status failed           Status Expired
///     3     local supervision 0: Report status ok               Status Failed
///     4     local supervision 1: Report status ok               Status OK
/// ========= ================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_MultipleLocalSupervisionUpdates)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // Setup
    std::uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, 1, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, 1);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, 2);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, 3);

    // 4
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, 4);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    // EXPIRED -> EXPIRED -> FAILED -> OK
    logCheck.expectLogs(__LINE__, {{"EXPIRED"}, {"FAILED"}, {"OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision reorders local supervision updates**
/// **according to their timestamp**
///
/// _`VerifyGlobal_MultipleLocalSupervisionUpdates_AccordingToTimestampOrder`
///
/// ========= ================================================== ===============
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     local supervision 0: Report status Ok
///           (timestamp 100ns)
///     2     local supervision 0: Report status Failed
///           (timestamp 99ns)                                    Status OK
/// ========= ================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_MultipleLocalSupervisionUpdates_AccordingToTimestampOrder)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // 1
    std::uint64_t timeStamp = 10 * 1000 * 1000;
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, 100);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kFailed,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, 99);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"FAILED"}, {"OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision updates expiration tolerance on FG**
/// **state changes according to the timestamp order or events**
///
/// _`GlobalSupervisionEvaluation_UpdatedExpirationTolerance`
///
/// ========= ================================================== ===============
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===============
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///           | (timestamp 1ns)
///     1     local supervision 0: Report status Expired          Status Expired
///           (timestamp 2ns)
///     2     local supervision 0: Report status OK
///           (timestamp 3ns                                      Status OK
///     3     Setup Function Group State 10 (no debouncing)
///           (timestamp 4ns)
///     4     local supervision 0: Report status Expired
///           (timestamp 5ns)                                     Status Stopped
/// ========= ================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_UpdatedExpirationTolerance)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    std::uint64_t timeStamp = 0;
    expectProcessChangeUpdate(globalSupervision, ++timeStamp, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, ++timeStamp);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, ++timeStamp);

    // 3
    // FG state has expiration tolerance of 0
    expectProcessChangeUpdate(globalSupervision, ++timeStamp, 10);

    // 4
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, ++timeStamp);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"EXPIRED"}, {"OK"}, {"STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision ignores process updates on FG**
/// **other than init/running**
///
/// _`GlobalSupervisionEvaluation_IgnoreSigtermOffProcessEvents`
///
/// ========= ======================================================= ==================
/// Test Step Description                                             Expected Result
/// ========= ======================================================= ==================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///           | (timestamp 1ns)
///     1     Process B starts in FG state 10 (timestamp 2-3ns)
///     2     Process A terminates in FG state 42 (timestamp 4-5ns)
///     3     local supervision 0: Report status Expired
///           (timestamp 6ns)
///     4     Evaluate global supervision (timestamp 6ns)             Status Stopped
///                                                                   (debouncing 0ms
///                                                                   from FG state 10)
/// ========= ======================================================= ==================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_IgnoreSigtermOffProcessEvents)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    std::uint64_t timeStamp = 0;
    expectProcessChangeUpdate(globalSupervision, ++timeStamp, 42);
    globalSupervision.evaluate(timeStamp);

    // 1
    expectProcessChangeUpdate(globalSupervision, ++timeStamp, 10, ifexm::ProcessState::EProcState::init);
    expectProcessChangeUpdate(globalSupervision, ++timeStamp, 10, ifexm::ProcessState::EProcState::running);
    // 2
    expectProcessChangeUpdate(globalSupervision, ++timeStamp, 42, ifexm::ProcessState::EProcState::sigterm);
    expectProcessChangeUpdate(globalSupervision, ++timeStamp, 42, ifexm::ProcessState::EProcState::off);

    // 3
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, ++timeStamp);

    // 4
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision reevaluates the current expiration**
/// **time if in state Expired whenever the expiration timeout changes due to FG state change.**
/// **Moves to stopped if timeout expired according to new expiration timeout.**
///
/// | _`VerifyGlobal_ReevaluateExpirationTime_TimeExpired`
/// | :need:`SWS_PHM_00101`
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision and
///           | Setup Function Group State 42 (100ms debouncing)
///           | (timestamp 1ns)
///     1     local supervision 0: Report status Expired          Status Expired
///           (timestamp 2ns)
///     2     Update Function Group State 10 (no debouncing)      Status Stopped
///           (timestamp 3ns)
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_ReevaluateExpirationTime_TimeExpired)
{
    uint64_t timeStamp = 1 * 1000 * 1000;
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    expectProcessChangeUpdate(globalSupervision, timeStamp, 42);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, ++timeStamp);
    globalSupervision.evaluate(++timeStamp);
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    // FG state has expiration tolerance of 0
    expectProcessChangeUpdate(globalSupervision, ++timeStamp, 10);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(++timeStamp);
    logCheck.expectLogs(__LINE__, {{"STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision reevaluates the current expiration**
/// **time if in state Expired whenever the expiration timeout changes due to FG state change.**
/// **Does not move to Stopped if timeout not expired according to new expiration timeout.**
///
/// _`VerifyGlobal_ReevaluateExpirationTime_TimeNotExpired`
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///           | Setup Function Group State 99 (50ms debouncing)
///           | (timestamp 1ms)
///     1     local supervision 0: Report status Expired         Status Expired
///           (timestamp 2ms)
///     2     Update Function Group State 42 (100ms debouncing)  Status Expired
///           (timestamp 51ms)
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_ReevaluateExpirationTime_TimeNotExpired)
{
    uint64_t timeStamp = 10 * 1000 * 1000;
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    // Setup
    constexpr static std::uint64_t nsPerMs = 1000000;
    expectProcessChangeUpdate(globalSupervision, 1 * nsPerMs, 99);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::deadlineSupervision, 2 * nsPerMs);
    globalSupervision.evaluate(timeStamp);
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    // FG state 42 has expiration tolerance of 100ms
    timeStamp = 90 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, 51 * nsPerMs, 42);
    globalSupervision.evaluate(timeStamp);

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision switches to STOPPED in case of data loss**
/// **that is caused by a local supervision update**
///
/// | _`VerifyGlobal_InCaseOfDataLoss_CausedByLocalSupervisionUpdate`
/// | :need:`SWS_PHM_00101`
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///           | Setup Function Group State 42 (100ms debouncing)
///     1     Report as many local supervision updates           Status Stopped,
///           (State OK) to cause a buffer overflow              execError:default
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_InCaseOfDataLoss_CausedByLocalSupervisionUpdate)
{
    uint64_t timeStamp = 10 * 1000 * 1000;
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);
    expectProcessChangeUpdate(globalSupervision, 1, 42);

    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillRepeatedly(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillRepeatedly(Return(2));
    EXPECT_CALL(*supervision::s_mockLocal_p, getProcessExecutionError()).WillRepeatedly(Return(execErrorMid1));

    // 1
    // cause history buffer overflow (note the FGstate event which is already in the buffer)
    for (std::uint16_t i = 0; i < globalBufferSize; i++)
    {
        globalSupervision.updateData(localSupervision0);
    }

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"STOPPED", "history buffer overflow"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
    ASSERT_EQ(globalSupervision.executionError, ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision switches to STOPPED in case of data loss**
/// **that is caused by a FG state change**
///
/// | _`VerifyGlobal_InCaseOfDataLoss_CausedByFGStateUpdate`
/// | :need:`SWS_PHM_00101`
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Report as many FG State updates to cause a buffer  Status Stopped,
///           overflow                                           execError:default
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_InCaseOfDataLoss_CausedByFGStateUpdate)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillRepeatedly(Return(ifexm::ProcessState::EProcState::init));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillRepeatedly(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillRepeatedly(Return(1));

    // 1
    // cause history buffer overflow
    for (std::uint16_t i = 0; i < globalBufferSize + 1; i++)
    {
        globalSupervision.updateData(*ifexm::s_mockProcessState_p);
    }

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    uint64_t timeStamp = 10 * 1000 * 1000;
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"STOPPED", "history buffer overflow"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
    ASSERT_EQ(globalSupervision.executionError, ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision switches to STOPPED in case of data loss**
/// **that is caused by an unknown FG state change**
///
/// _`VerifyGlobal_InCaseOfDataLoss_CausedByUnknownFGStateUpdate`
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Report as many unknown FG State updates to cause
///           a buffer overflow                                   Status Stopped
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_InCaseOfDataLoss_CausedByUnknownFGStateUpdate)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    const int unknownFGState = 123;
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillRepeatedly(Return(ifexm::ProcessState::EProcState::init));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillRepeatedly(Return(unknownFGState));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillRepeatedly(Return(1));

    // 1
    // cause history buffer overflow
    for (std::uint16_t i = 0; i < globalBufferSize + 1; i++)
    {
        globalSupervision.updateData(*ifexm::s_mockProcessState_p);
    }

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    uint64_t timeStamp = 10 * 1000 * 1000;
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"STOPPED", "history buffer overflow"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision does not experience data loss if the history**
/// **buffer is completely full (but not overflown)**
///
/// _`VerifyGlobal_InCaseOfNoDataLoss`
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Report exactly as many local supervision updates
///           as is configured for history buffer size              No data loss
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_InCaseOfNoDataLoss)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillRepeatedly(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillRepeatedly(Return(1));
    EXPECT_CALL(*supervision::s_mockLocal_p, getProcessExecutionError()).WillRepeatedly(Return(execErrorMid1));

    // 1
    for (std::uint16_t i = 0; i < globalBufferSize; i++)
    {
        globalSupervision.updateData(localSupervision0);
    }

    logCheck.capture();
    uint64_t timeStamp = 10 * 1000 * 1000;
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A global supervision without registered local supervisions**
/// **will stay in deactivated**
///
/// _`VerifyGlobal_WithoutLocalSupervisions`
///
/// ========= ======================================= ===============
/// Test Step Description                             Expected value
///                                                   of getStatus()
/// ========= ======================================= ===============
///   Setup   Used configuration `CfgGlobalCommon`_
///     1     Create Global Supervision without
///           any local supervisions                  Deactivated
///     2     Evaluate global supervision             Deactivated
/// ========= ======================================= ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_WithoutLocalSupervisions)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));

    ASSERT_THAT(globalSupervision.getStatus(), Eq(ara::phm::GlobalSupervisionStatus::kDeactivated));

    logCheck.capture();
    globalSupervision.evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A global supervision without registered recovery notification**
/// **will not send any recovery notification when global status moves to stopped**
///
/// _`VerifyGlobal_WithoutRecoveryNotification`
///
/// ========= =========================================================== ===============
/// Test Step         Description                                         Expected Result
/// ========= =========================================================== ===============
///   Setup   | Used configuration `cfgLowerBoundaryExpiredTolerance`_
///           | Construct globalSupervision without recovery notification
///           | Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Ok                       Status kOK
///     2     Local Supervision 1: Report status Expired                  Status kStopped
///                                                                       (no recovery
///                                                                       notification)
/// ========= =========================================================== ===============
///
/// @endverbatim
/// @}
TEST_F(Global_UT, VerifyGlobal_WithoutRecoveryNotification)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgLowerBoundaryExpiredTolerance));
    registerLocalSupervisions(globalSupervision, localSupervision0, localSupervision1);

    uint64_t timeStamp = 10 * 1000 * 1000;
    expectProcessChangeUpdate(globalSupervision, timeStamp - 1, 10);

    // 1
    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    expectLocalSupervisionUpdate(globalSupervision, localSupervision1, ara::phm::LocalSupervisionStatus::kExpired,
                                 supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(0);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

class GlobalEvaluationWithMinAndMaxTimestamp : public Global_UT,
                                               public ::testing::WithParamInterface<timers::NanoSecondType>
{
};

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify evaluate(timestamp) with different timestamp values**
///
/// _`VerifyGlobalEvaluation_WithDifferentTimestamps`
///
/// ========= ================================================= ===============
/// Test Step         Description                               Expected Result
/// ========= ================================================= ===============
///  Setup    | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     local supervision 0: Report status OK
///           with parameterized timestamp value
///     2     | Evaluate global supervision using parameterized Status kOK
///           | timestamp value as syncTimestamp
///           | Run 1: timestamp=0
///           | Run 2: timestamp=1
///           | Run 3: timestamp=UINT64_MAX
/// ========= ================================================= ===============
///
/// @endverbatim
/// @}
TEST_P(GlobalEvaluationWithMinAndMaxTimestamp, VerifyGlobalEvaluation_WithDifferentTimestamps)
{
    // 1
    const timers::NanoSecondType timestamp = GetParam();
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                 supervision::ICheckpointSupervision::EType::aliveSupervision, timestamp);

    // 2
    globalSupervision.evaluate(timestamp);
    ASSERT_THAT(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

INSTANTIATE_TEST_CASE_P(EvaluateWithMinAndMaxTimestamp, GlobalEvaluationWithMinAndMaxTimestamp,
                        ::testing::Values(0, 1, std::numeric_limits<timers::NanoSecondType>::max()),
                        [](const ::testing::TestParamInfo<GlobalEvaluationWithMinAndMaxTimestamp::ParamType>& info)
                        {
                            const std::string name =
                                "EvaluateTimestamp_" + std::to_string(static_cast<timers::NanoSecondType>(info.param));
                            return name;
                        });

class GlobalWithDifferentBufferSizes
    : public Global_UT,
      public ::testing::WithParamInterface<std::tuple<ara::core::String, std::uint16_t>>
{
};

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss with minimal event buffer size**
///
/// | _`VerifyDataLoss_WithLowerAndUpperBoundaryBufferSizes`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031`
///
/// ========= ============================================================ ==============
/// Test Run  Description                                                  Expected value
///                                                                        of getStatus()
/// ========= ============================================================ ==============
///  Setup    | Used configuration `cfgLowerBoundarylocalEventBufferSize`_
///           | and `cfgUpperBoundarylocalEventBufferSize`_
///           | Construct globalSupervision
///  Run 1    Report localSupervision0 Ok one time to global supervision   kStopped
///           (BufferSize = 0)
///  Run 2    Report localSupervision0 Ok UINT16_MAX+1 times to global     kStopped
///           supervision (BufferSize = UINT16_MAX)
/// ========= ============================================================ ==============
///
/// @endverbatim
/// @}
TEST_P(GlobalWithDifferentBufferSizes, VerifyDataLoss_WithLowerAndUpperBoundaryBufferSizes)
{
    ara::core::String localEventBufferSizeConfig = std::get<0>(GetParam());
    uint16_t bufferSize = std::get<1>(GetParam());

    supervision::Global globalSupervision(globalConfigs.at(localEventBufferSizeConfig));
    constructGlobalSupervision(globalSupervision);

    std::uint64_t timestamp = 1 * 1000 * 1000;
    for (int i = 0; i < bufferSize + 1; i++)
    {
        timestamp += 1;
        expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kOK,
                                     supervision::ICheckpointSupervision::EType::aliveSupervision, timestamp);
    }

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timestamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED", "history buffer overflow"}});
    ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

INSTANTIATE_TEST_CASE_P(BufferSizeBoundaryTests, GlobalWithDifferentBufferSizes,
                        ::testing::Values(std::make_tuple(kCfgLowerBoundarylocalEventBufferSize, 0),
                                          std::make_tuple(kCfgUpperBoundarylocalEventBufferSize,
                                                          std::numeric_limits<std::uint16_t>::max())),
                        [](const ::testing::TestParamInfo<GlobalWithDifferentBufferSizes::ParamType>& info)
                        {
                            const std::string name =
                                "BufferSize_" + std::to_string(static_cast<int>(std::get<1>(info.param)));
                            return name;
                        });

class GlobalWithDifferentStartingState
    : public Global_UT,
      public ::testing::WithParamInterface<
          std::tuple<ara::phm::GlobalSupervisionStatus, ara::phm::LocalSupervisionStatus>>
{
public:
    void moveGlobalToDifferentStartState(supervision::Global& f_global_r,
                                         ara::phm::GlobalSupervisionStatus f_globalStatus,
                                         ara::phm::LocalSupervisionStatus f_localalStatus, std::uint64_t f_timeStamp)
    {
        if (ara::phm::GlobalSupervisionStatus::kStopped == f_globalStatus)
        {
            // FG state 10, 0ms debouncing (switched to stopped immediately if localsupervision expired)
            expectProcessChangeUpdate(f_global_r, f_timeStamp, 10);
            EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
        }
        else
        {
            expectProcessChangeUpdate(f_global_r, f_timeStamp, 42);  // 100ms debouncing
        }

        expectLocalSupervisionUpdate(f_global_r, localSupervision0, f_localalStatus,
                                     supervision::ICheckpointSupervision::EType::logicalSupervision, f_timeStamp);
        f_global_r.evaluate(f_timeStamp);
    }
};

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss for different Global Supervision states**
///
/// | _`VerifyDataLoss_FromDifferentGlobalSupervisionStates`
/// | :need:`SWS_PHM_00101`
///
/// ========= ===================================================== ===========================
/// Test Run  Description                                           Expected value of
///                                                                 getStatus()
/// ========= ===================================================== ===========================
///  Setup    | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///  Run 1    Trigger Data Loss from state kDeactivated             kStopped, execError:default
///  Run 2    Trigger Data Loss from state kOk                      kStopped, execError:default
///  Run 3    Trigger Data Loss from state kFailed                  kStopped, execError:default
///  Run 4    Trigger Data Loss from state kExpired                 kStopped, execError:default
///  Run 4    Trigger Data Loss from state kStopped                 kStopped, execError:default
/// ========= ===================================================== ===========================
///
/// @endverbatim
/// @}
TEST_P(GlobalWithDifferentStartingState, VerifyDataLoss_FromDifferentGlobalSupervisionStates)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    timers::NanoSecondType timeStamp = 1 * 1000 * 1000;
    const auto globalStartingState = std::get<0>(GetParam());
    const auto localStartingState = std::get<1>(GetParam());
    const auto bufferSize = 10;

    moveGlobalToDifferentStartState(globalSupervision, globalStartingState, localStartingState, timeStamp);
    ASSERT_THAT(globalSupervision.getStatus(), Eq(globalStartingState));

    for (int i = 0; i < bufferSize + 1; i++)
    {
        timeStamp += 1;
        expectLocalSupervisionUpdate(globalSupervision, localSupervision0, localStartingState,
                                     supervision::ICheckpointSupervision::EType::aliveSupervision, timeStamp);
    }

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED", "history buffer overflow"}});

    ASSERT_THAT(globalSupervision.getStatus(), Eq(ara::phm::GlobalSupervisionStatus::kStopped));
    ASSERT_EQ(globalSupervision.executionError, ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify global supervision stays in same state for subsequent evaluations without data**
///
/// _`VerifyGlobalNoop_InAllStates`
///
/// ========= ===================================================== ============== =====================
/// Test Step Description                                           Initial Status Expected final status
/// ========= ===================================================== ============== =====================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Move global supervision to start state
///     2     Evaluate global supervision for two cycles
///           without reporting any data:
///           Test Run 1                                            Deactivated    Deactivated
///           Test Run 2                                            Ok             Ok
///           Test Run 3                                            Failed         Failed
///           Test Run 4                                            Expired        Expired
///           Test Run 5                                            Stopped        Stopped
/// ========= ===================================================== ============== =====================
///
/// @endverbatim
/// @}
TEST_P(GlobalWithDifferentStartingState, VerifyGlobalNoop_InAllStates)
{
    supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
    constructGlobalSupervision(globalSupervision);

    const auto globalStartingState = std::get<0>(GetParam());
    const auto localStartingState = std::get<1>(GetParam());
    std::uint64_t timeStamp = 10 * 1000 * 1000;

    // 1
    moveGlobalToDifferentStartState(globalSupervision, globalStartingState, localStartingState, timeStamp);
    ASSERT_THAT(globalSupervision.getStatus(), Eq(globalStartingState));

    // 2
    logCheck.capture();
    timeStamp = 15 * 1000 * 1000;
    globalSupervision.evaluate(timeStamp);
    timeStamp = 20 * 1000 * 1000;
    globalSupervision.evaluate(timeStamp);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_THAT(globalSupervision.getStatus(), Eq(globalStartingState));
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Default debouncing for unknown Function Group State**
///
/// | _`Default_Debouncing_Unknown_FunctionGroupState`
/// | :need:`SWS_PHM_00101`
///
/// ========= =========================================== ================
/// Test Step         Description                         Expected Result
/// ========= =========================================== ================
///   Setup   | Used configuration `CfgGlobalCommon`_
///           | Construct globalSupervision
///     1     Move global supervision to start state
///     2     Update Unknown Function Group State 123     (0ms debouncing)
///     3     Local Supervision 0: Report status Expired  Status kStopped
/// ========= =========================================== ================
///
/// @endverbatim
/// @}
TEST_P(GlobalWithDifferentStartingState, Default_Debouncing_Unknown_FunctionGroupState)
{
    const auto globalStartingState = std::get<0>(GetParam());
    const auto localStartingState = std::get<1>(GetParam());
    if (ara::phm::LocalSupervisionStatus::kExpired != localStartingState)
    {
        supervision::Global globalSupervision(globalConfigs.at(kCfgCommon));
        constructGlobalSupervision(globalSupervision);

        // 1
        uint64_t timeStamp = 10 * 1000 * 1000;
        moveGlobalToDifferentStartState(globalSupervision, globalStartingState, localStartingState, timeStamp);
        ASSERT_EQ(globalSupervision.getStatus(), globalStartingState);

        // 2
        const int unknownFGState = 123;
        timeStamp = 11 * 1000 * 1000;
        expectProcessChangeUpdate(globalSupervision, timeStamp - 1, unknownFGState);

        // 3
        expectLocalSupervisionUpdate(globalSupervision, localSupervision0, ara::phm::LocalSupervisionStatus::kExpired,
                                     supervision::ICheckpointSupervision::EType::logicalSupervision, timeStamp);

        EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
        logCheck.capture();
        globalSupervision.evaluate(timeStamp);
        logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

        ASSERT_EQ(globalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
    }
}

INSTANTIATE_TEST_CASE_P(
    ParameterizedStateTests, GlobalWithDifferentStartingState,
    ::testing::Values(
        std::make_tuple(ara::phm::GlobalSupervisionStatus::kDeactivated,
                        ara::phm::LocalSupervisionStatus::kDeactivated),
        std::make_tuple(ara::phm::GlobalSupervisionStatus::kOK, ara::phm::LocalSupervisionStatus::kOK),
        std::make_tuple(ara::phm::GlobalSupervisionStatus::kFailed, ara::phm::LocalSupervisionStatus::kFailed),
        std::make_tuple(ara::phm::GlobalSupervisionStatus::kExpired, ara::phm::LocalSupervisionStatus::kExpired),
        std::make_tuple(ara::phm::GlobalSupervisionStatus::kStopped, ara::phm::LocalSupervisionStatus::kExpired)),
    [](const ::testing::TestParamInfo<GlobalWithDifferentStartingState::ParamType>& info)
    {
        const std::string name = "State_" + std::to_string(static_cast<int>(std::get<0>(info.param)));
        return name;
    });

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();

    delete supervision::s_mockLocal_p;
    delete recovery::s_mockNotification_p;
    delete xaap::vrte::saf::recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p;
    delete ara::phm::s_mockRecoveryActionInstance_p;
    delete ara::phm::s_mockRecoveryActionImpl_p;
    delete ifexm::s_mockProcessState_p;

    return testResult;
}
