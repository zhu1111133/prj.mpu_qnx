//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ProcessDriverConfig.hpp
/// @brief       Configuration for PRD
/// @copyright   Robert Bosch GmbH 2018
/// @author

#ifndef PROCESSDRIVERCONFIG_HPP_INCLUDED
#define PROCESSDRIVERCONFIG_HPP_INCLUDED

#include <stdint.h>
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace prd
{
/// @brief Timeout of the StateReporter's poll() system call, in ms.
static constexpr uint16_t POLL_TIMEOUT = 200U;                              ///< @brief Timeout of the StateReporter's poll() system call, in ms.
/// @brief Interval in ms for polling if a child exists while tracking termination
static constexpr uint16_t INTCHILDPOLLING = 10U;                            ///< @brief Interval in ms for polling if a child exists while tracking termination
/// @brief maximum number of arguments supported by PRD to spawn an instance
static constexpr uint8_t  MAX_ARGS = utils::MAX_ARGUMENTS;                  ///< @brief maximum number of arguments supported by PRD to spawn an instance
/// @brief maximum number of env variables supported by PRD to spawn an instance
static constexpr uint8_t  MAX_ENVS = utils::MAX_EFFECTIVE_ENV_VARIABLES;    ///< @brief maximum number of env variables supported by PRD to spawn an instance
/// @brief maximum number of file descriptors to be used for communicating state change
static constexpr uint32_t MAX_FD_PIPE = 4U;                                 ///< @brief maximum number of file descriptors to be used for communicating state change
/// @brief Maximum number of supported Processes.
static constexpr uint16_t MAX_PROCESSES = utils::PROCESS_MAX;               ///< @brief Maximum number of supported Processes.
/// @brief Timeout for writing into the StateReporter ring buffer, in ms.
static constexpr uint32_t RING_WRITE_TIMEOUT = 100U;                        ///< @brief Timeout for writing into the StateReporter ring buffer, in ms.
/// @brief Depth of the StateReporter ring buffer.
static constexpr uint32_t NOTIFICATION_RING_DEPTH = 20U;                    ///< @brief Depth of the StateReporter ring buffer.
/// @brief maximum size of current working directory path
static constexpr uint32_t DIR_SIZE = utils::MAX_DIR_SIZE;                   ///< @brief maximum size of current working directory path
/// @brief maximum size of path for executable
static constexpr uint16_t  MAX_PATH_LENGTH = utils::MAX_LENGTH_OF_PATH;      ///< @brief maximum size of path for executable
/// @brief maximum number of groups associated with Execution Manager
static constexpr uint32_t EXM_MAX_SUPPLEMENTARY_GROUPS = utils::MAX_SUPPLEMENTARY_GROUPS;
}
}

#endif
