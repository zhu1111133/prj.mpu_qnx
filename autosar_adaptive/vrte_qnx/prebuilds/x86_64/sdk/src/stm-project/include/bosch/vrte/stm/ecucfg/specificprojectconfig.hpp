//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/ecucfg/specificprojectconfig.hpp
/// @brief     Specific Configuration Project header file
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_SPECIFICPROJECTCONFIG_HPP_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_SPECIFICPROJECTCONFIG_HPP_INCLUDED

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/types.hpp"
#include <chrono>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{
static constexpr const char* SHORTNAME_MACHINE{"FlexibleSafety"};
static constexpr const char* SHORTNAME_STM_MODULE_INSTANTIATION{"StmModuleInstantiation_PrpClass1"};
static constexpr const char* SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME{"shutdownPreventionTimeout"};
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
static constexpr const char* AFTERRUN_TIMER_PARAMETER_NAME{"afterRunTimer"};
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
static constexpr const char* FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME{"fgmResponseTimeoutDuration"};
#ifdef CM_ACTIVATED
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME{"cmResponseTimeoutDuration"};
#endif
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
static constexpr const char* ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME{"ecuresetResponseTimeoutDuration"};
static constexpr const char* EVENTLOOP_TIMEOUT_PARAMETER_NAME{"eventLoopTimeout"};
static constexpr const char* REJECT_UPDATE_FG_LIST_PARAMETER_NAME{"rejectUpdateFGList"};
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
static constexpr const char* PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME{
    "prepareShutDownToShutdownTimeoutDuration"};
static constexpr const char* STARTUP_TIMEOUT_PARAMETER_NAME{"startupTimeout"};
static constexpr const char* ACTION_LIST_TIMEOUT_PARAMETER_NAME{"actionListTimeout"};
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* SAFE_MEMORY_IN_MB{"safeMemoryInMB"};
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
static constexpr const char* INSTANCETONMHANDLEMAP{"SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING"};
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
static constexpr const char* NMHANDLETOSTATEMACHINEMAP{"NM-NETWORK-HANDLE-TO-STATE-MACHINE-MAPPING"};
static constexpr const char* KFULLCOM{"kFullCom"};
static constexpr const char* FULLCOM{"fullCom"};
static constexpr const char* KNOCOM{"kNoCom"};
static constexpr const char* NOCOM{"noCom"};
static constexpr const char* SYNC{"SYNC"};
static constexpr const char* START{"start"};
static constexpr const char* STOP{"stop"};
static constexpr const char* START_AND_BLOCK{"START_AND_BLOCK"};
static constexpr const char* INIT{"init"};
static constexpr const char* CONTINUEUPDATE{"ContinueUpdate"};
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
static constexpr const char* CONTROLLER{"Controller"};
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
static constexpr const char* MACHINEFG{"MachineFG"};
static constexpr const char* ANY{"ANY"};
static constexpr const char* SLEEP{"Sleep"};
static constexpr const char* INTRANSITION{"kInTransition"};
static constexpr const char  ACTION_ITEM_STATE_DELIMITER{'/'};

// default configuration
// unit of time is hour
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
constexpr const std::chrono::milliseconds SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE{std::chrono::hours(6)};
// unit of time is minute
constexpr const std::chrono::milliseconds AFTERRUN_TIMEOUT_DEFAULT_VALUE{std::chrono::minutes(10)};
// unit of time is the second.
constexpr const std::chrono::milliseconds CM_RESPONSE_TIMEOUT_DEFAULT_VALUE{std::chrono::seconds(130)};
// unit of time is the second.
constexpr const std::chrono::milliseconds PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE{
    std::chrono::seconds(60)};
// unit of time is the second.
constexpr const std::chrono::milliseconds FGM_RESPONSE_TIMEOUT_DURATION_DEFAULT_VALUE{std::chrono::seconds(60)};
// unit of time is the second.
constexpr const std::chrono::milliseconds EVENTLOOP_TIMEOUT_DEFAULT_VALUE{std::chrono::seconds(10)};
/// @brief Number of seconds to wait for the answer of a ECUReset request sent by the Diag
// unit of time is the second.
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
constexpr const std::chrono::milliseconds ECURESET_RESPONSE_TIMEOUT_DURATION_DEFAULT_VALUE{std::chrono::seconds(10)};
/// @brief Number of seconds to wait for responses EV_SMM_SM_STARTUP_FINISHED in case a persisted update
// unit of time is the second.
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
constexpr const std::chrono::milliseconds STARTUP_TIMEOUT_DEFAULT_VALUE{std::chrono::seconds(30)};
/// @brief Number of seconds to wait for the transition of a StateMachine state to another state
// unit of time is the second.
// coverity[autosar_cpp14_m3_4_1_violation] scoped variable for clean code
constexpr const std::chrono::milliseconds ACTION_LIST_TIMEOUT_DURATION_DEFAULT_VALUE{std::chrono::seconds(600)};
// rejectUpdateFGList default value
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* REJECT_UPDATE_FG_LIST_DEFAULT_VALUE{"MachineFG"};
// safeMemoryInMB default value
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr size_t SAFE_MEMORY_IN_MB_DEFAULT_VALUE{8UL};

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_SPECIFICPROJECTCONFIG_HPP_INCLUDED
