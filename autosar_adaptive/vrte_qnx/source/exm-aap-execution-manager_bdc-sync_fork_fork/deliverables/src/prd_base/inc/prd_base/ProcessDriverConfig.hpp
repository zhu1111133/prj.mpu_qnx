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

/// @file        ProcessDriverConfig.hpp
/// @brief       Configuration for PRD
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef PROCESSDRIVERCONFIG_HPP_INCLUDED
#define PROCESSDRIVERCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace prd
{
/// @brief Timeout of the StateReporter's poll() system call, in ms.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint16_t POLL_TIMEOUT = 200U; ///< @brief Timeout of the StateReporter's poll() system call, in ms.
/// @brief Interval in ms for polling if a child exists while tracking termination
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint16_t INTCHILDPOLLING = 10U; ///< @brief Interval in ms for polling if a child exists while tracking termination
/// @brief maximum number of arguments supported by PRD to spawn an instance
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint8_t MAX_ARGS = utils::MAX_ARGUMENTS; ///< @brief maximum number of arguments supported by PRD to spawn an instance
/// @brief maximum number of env variables supported by PRD to spawn an instance
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint8_t MAX_ENVS =
        utils::MAX_EFFECTIVE_ENV_VARIABLES; ///< @brief maximum number of env variables supported by PRD to spawn an instance
/// @brief maximum number of file descriptors to be used for communicating state change
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t MAX_FD_PIPE = 4U; ///< @brief maximum number of file descriptors to be used for communicating state change
/// @brief Maximum number of supported Processes.
static constexpr uint16_t MAX_PROCESSES = utils::PROCESS_MAX; ///< @brief Maximum number of supported Processes.
/// @brief Timeout for writing into the StateReporter ring buffer, in ms.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t RING_WRITE_TIMEOUT = 100U; ///< @brief Timeout for writing into the StateReporter ring buffer, in ms.
/// @brief Depth of the StateReporter ring buffer.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint32_t NOTIFICATION_RING_DEPTH = utils::PROCESS_MAX * 2U; ///< @brief Depth of the StateReporter ring buffer.
/// @brief maximum size of current working directory path
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t DIR_SIZE = utils::MAX_DIR_SIZE; ///< @brief maximum size of current working directory path
#ifdef __QNX__
/// @brief maximum size of path for executable
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint16_t MAX_PATH_LENGTH = utils::MAX_LENGTH_OF_PATH; ///< @brief maximum size of path for executable
#endif                                                                 // __QNX__
/// @brief maximum number of groups associated with Execution Manager
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t EXM_MAX_SUPPLEMENTARY_GROUPS = utils::MAX_SUPPLEMENTARY_GROUPS;
} // namespace prd
} // namespace exm

#endif
