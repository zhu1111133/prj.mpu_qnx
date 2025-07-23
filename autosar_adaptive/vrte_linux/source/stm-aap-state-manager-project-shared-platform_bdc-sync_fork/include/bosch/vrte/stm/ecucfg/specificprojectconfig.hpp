

//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/ecucfg/specificconfigurationproject.hpp
/// @brief     Specific Configuration Project header file
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_SPECIFICPROJECTCONFIG_HPP_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_SPECIFICPROJECTCONFIG_HPP_INCLUDED

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include <chrono>
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{
const std::string SHORTNAME_MACHINE                                   = "FlexibleSafety";
const std::string SHORTNAME_STM_MODULE_INSTANTIATION                  = "StmModuleInstantiation_PrpClass1";
const std::string SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME          = "shutdownPreventionTimeout";
const std::string AFTERRUN_TIMER_PARAMETER_NAME                       = "afterRunTimer";
const std::string FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME        = "fgmResponseTimeoutDuration";
const std::string CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME         = "cmResponseTimeoutDuration";
const std::string ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME   = "ecuresetResponseTimeoutDuration";
const std::string EVENTLOOP_TIMEOUT_PARAMETER_NAME                    = "eventLoopTimeout";
const std::string UPDATE_REQUEST_BASE_RESPONSE_TIMEOUT_PARAMETER_NAME = "updateRequestBaseResponseTimeout";
const std::string REJECT_UPDATE_FG_LIST_PARAMETER_NAME                = "rejectUpdateFGList";
const std::string PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME =
    "prepareShutDownToShutdownTimeoutDuration";

// default configuration
// unit of time is hour
constexpr const std::chrono::seconds SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE = std::chrono::hours(6);
// unit of time is minute
constexpr const std::chrono::seconds AFTERRUN_TIMEOUT_DEFAULT_VALUE = std::chrono::minutes(10);
// unit of time is the second.
constexpr const std::chrono::seconds CM_RESPONSE_TIMEOUT_DEFAULT_VALUE = std::chrono::seconds(130);
// unit of time is the second.
constexpr const std::chrono::seconds PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE =
    std::chrono::seconds(60);
// unit of time is the second.
constexpr const std::chrono::seconds FGM_RESPONSE_TIMEOUT_DURATION_DEFAULT_VALUE = std::chrono::seconds(60);
// unit of time is the second.
constexpr const std::chrono::seconds EVENTLOOP_TIMEOUT_DEFAULT_VALUE = std::chrono::seconds(10);
// unit of time is the second.
constexpr const std::chrono::seconds UPDATE_REQUEST_BASE_RESPONSE_TIMEOUT_DEFAULT_VALUE = std::chrono::seconds(10);
/// @brief Number of seconds to wait for the answer of a ECUReset request sent by the Diag
// unit of time is the second.
constexpr const std::chrono::seconds ECURESET_RESPONSE_TIMEOUT_DURATION_DEFAULT_VALUE = std::chrono::seconds(10);
// rejectUpdateFGList default value
const std::string REJECT_UPDATE_FG_LIST_DEFAULT_VALUE = JoinStrings({"MachineFG", "PlatformFG"}, SEMICOLON_DELIMITER);

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_SPECIFICPROJECTCONFIG_HPP_INCLUDED
