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

/// @file      PrimaryConfig.hpp
/// @brief     Primary configuration of exm
/// @author    Arnaud Riess

#ifndef UTILS_PRIMARYCONFIG_HPP_INCLUDED
#define UTILS_PRIMARYCONFIG_HPP_INCLUDED

#include "utils/Types.hpp"
#include <cstdint>

namespace exm
{
namespace utils
{
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr uint32_t MAX_STARTUPCONFIGURATIONS_PER_PROCESS = 10U; ///< Maximum number of startup configuration per process
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_SUPPLEMENTARY_GROUPS = 384U; ///< Maximum number of supplementary groups per process
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t PROCESS_MAX = 200U;              ///< Maximum number of processes
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_PROCESS_DEPENDENCY = 10U;    ///< Maximum number of process dependencies
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_PROCESS_RESOLVER = 40U;      ///< Maximum number of process resolvers
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_ARGUMENTS = 20U;             ///< Maximum number of arguments
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_ENV_VARIABLES = 20U;         ///< Maximum number of env variables
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr uint32_t MAX_LENGTH_OF_PATH = 1024U;              ///< Maximum size of path for executable
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_DIR_SIZE = 1024U;                    ///< Maximum size of current working directory path
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAXSIZE_FUNC_GROUP_OR_STATE_NAME = 128U; ///< Maximum size of func group name or func group state name
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH = 1024U; ///< Maximum size of func group ar path or func group state ar path
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr uint8_t MAXSIZE_SECPOL_TYPE_NAME = 100U;                        ///< Maximum size of QNX type name
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_FUNC_GROUP = 40U;                                  ///< Maximum number of function groups
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_RESOURCE_GROUP = 20U;                              ///< Maximum number of function groups
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_FUNC_GROUP_STATE_PER_FG = 20U;                     ///< Maximum number of states per function group
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_PROCESS_PER_FUNC_GROUP_STATE = 200U;               ///< Maximum number of processes per function group state
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_FUNC_GROUP_STATE_PER_PROCESS = 20U;                ///< Maximum number of function group states per process
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_FUNC_GROUP_CHANNEL = 3U;                           ///< Maximum number of function group channels
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_FUNC_GROUP_PARALLEL_REQUEST = MAX_FUNC_GROUP * 2U; ///< Maximum number of function group parallel requests
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t SYSCALL_TIMEOUT = 200U;                                ///< Syscall timeout
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr uint32_t RESOURCE_GROUP_NAME_SIZE = 100U; ///< Maximum size of a Resource Group partition name. it is 15 in QNX documentation
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr char MACHINE_RESOURCE_GROUP_NAME[RESOURCE_GROUP_NAME_SIZE] = "MachineResourceGroup"; ///< Machine Resource Group Name
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t INSTANCE_NAME_SIZE = 128U;                                                  ///< @brief Maximum size of instance name
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr uint32_t UNRECOVERABLE_STATE_NAME_SIZE = 25U;                                        ///< Maximum size of unrecoverable state name
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr char UNRECOVERABLE_STATE_NAME[UNRECOVERABLE_STATE_NAME_SIZE] =
        "UnrecoverableStateHolder";             ///< Shared memory name for unrecoverable state
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t PROCESS_DATABASE_NAME_SIZE = 16U;                                  ///< Maximum size of process database
constexpr char PROCESS_DATABASE_NAME[PROCESS_DATABASE_NAME_SIZE] = "ProcessDatabase"; ///< Shared memory name for process database

constexpr uint32_t MACHINE_FG_DATA_NAME_SIZE = 14U;                               ///< Maximum size of machine FG data
constexpr char MACHINE_FG_DATA_NAME[MACHINE_FG_DATA_NAME_SIZE] = "MachineFgData"; ///< Shared memory name for machine FG data

constexpr uint32_t DEFAULT_POLLING_TIME = 400U; ///< default polling time

/// @brief Maximum number of env variables. 3 additional environment
///        variables are needed for passing following values to the Processes:
///        ProcessIdentifier, TraceLogLevel, TraceLogId
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
constexpr uint32_t MAX_EFFECTIVE_ENV_VARIABLES = MAX_ENV_VARIABLES + 3U;

/// @brief Maximum function group state transition per "set state" request
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static constexpr uint32_t maxTransitionsPerRequest = 10U;

/// @brief Maximum number of limits per process
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
static constexpr uint32_t MAX_PROCESS_LIMITS = 4U;

/// @brief Argument size for an instance
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static constexpr uint32_t ARG_ENV_SIZE = 500U;

} /* namespace utils */
} /* namespace exm */

#endif
