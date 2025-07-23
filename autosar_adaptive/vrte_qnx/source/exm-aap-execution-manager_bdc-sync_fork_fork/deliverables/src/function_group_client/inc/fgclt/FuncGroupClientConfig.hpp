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

/// @file      FuncGroupClientConfig.hpp
/// @brief     Configuration for the Function Group Client
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#ifndef EXM_FUNCGROUPCLIENTCONFIG_HPP_INCLUDED
#define EXM_FUNCGROUPCLIENTCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"

namespace exm
{

namespace fgclt
{

namespace config
{

static constexpr uint8_t maxNrOfParallelJobs = utils::MAX_FUNC_GROUP_PARALLEL_REQUEST; ///< Maximum number of jobs the client can handle in
                                                                                       ///< parallel.
static constexpr uint32_t defaultGetStateTimeoutMs = 50000U; ///< Default timeout for a single GetState request to get a response.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t defaultRequestStateTimeoutMs = 50000U; ///< Default timeout for a single RequestState request to get a response.
/* RULECHECKER_comment(3, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true); */
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
// coverity[autosar_cpp14_a0_1_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t defaultWaitTimeReadThreadMs = 200U; ///< Default time the read thread unblocks waiting for messages.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint64_t waitTimeBetweenBlockingGetStatesMs =
        100U; ///< Time the read thread blocks before retrying a get state call with timeout.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t defaultGetExecutionErrorTimeoutMs =
        50000U; ///< Default timeout for a single GetExecutionError request to get a response.

} // namespace config
} // namespace fgclt
} // namespace exm

#endif // EXM_FUNCGROUPCLIENTCONFIG_HPP_INCLUDED
