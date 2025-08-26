//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      FuncGroupControllerConfig.hpp
/// @brief     Declaration/Definition of Config
/// @author    baetz
//====================================================================================
#ifndef EXM_FUNCGROUPCONTROLLERCONFIG_HPP_INCLUDED
#define EXM_FUNCGROUPCONTROLLERCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace fgctrl
{
namespace config
{

static constexpr uint32_t maxNrOfSupportedChannels =
        utils::MAX_FUNC_GROUP_CHANNEL; ///< Maximum number of channels for incoming state client requests.
static constexpr uint32_t maxNrOfRequests =
        utils::MAX_FUNC_GROUP_PARALLEL_REQUEST
        * maxNrOfSupportedChannels; ///< Calculated configuration parameter for worst case amount of requests handled in parallel.
/* RULECHECKER_comment(3, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true); */
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
// coverity[autosar_cpp14_a0_1_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t pollLoopTimeMs = utils::SYSCALL_TIMEOUT; ///< Time interval for the polling loop in the controller.

} // namespace config
} // namespace fgctrl
} // namespace exm

#endif // EXM_FUNCGROUPCONTROLLERCONFIG_HPP_INCLUDED
