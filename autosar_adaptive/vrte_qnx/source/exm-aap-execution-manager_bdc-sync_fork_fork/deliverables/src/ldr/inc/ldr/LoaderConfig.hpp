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
/// @file      LoaderConfig.hpp
/// @brief     Manifest Loader configuration

#ifndef _LOADERCONFIG_HPP_INCLUDED
#define _LOADERCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace ldr
{
/// @brief Maximum number of arguments for an instance
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint8_t ENV_STR_MAX = utils::MAX_EFFECTIVE_ENV_VARIABLES;
// clang-format off
// candidate_for_removal
/* RULECHECKER_comment(3, 1, check_single_use_pod_variable, "Not used in this repository, but may be used throughout the project.", true); */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation] Not used in this repository, but may be used throughout the project.
static constexpr uint32_t SUPPLEMENTARY_GROUPS_MAX =
        utils::MAX_SUPPLEMENTARY_GROUPS;                                  ///< @brief Maximum number of supplementary groups for an instance
// clang-format on
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static constexpr uint32_t INSTANCE_NAME_SIZE = utils::INSTANCE_NAME_SIZE; ///< @brief Size of instance name
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint32_t ARG_ENV_SIZE = utils::ARG_ENV_SIZE;            ///< @brief Argument size for an instance
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static constexpr uint8_t ARG_STR_MAX = utils::MAX_ARGUMENTS;             ///< @brief Maximum number of arguments for an instance
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static constexpr uint8_t DEPENDENCY_MAX = utils::MAX_PROCESS_DEPENDENCY; ///< @brief Maximum number of dependencies allowed for an instance
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static constexpr uint8_t RESOLVER_MAX = utils::MAX_PROCESS_RESOLVER;     ///< @brief Maximum number of resolvers allowed for an instance
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static constexpr uint32_t MAX_FG_STATES_PER_APPLICATION =
        utils::MAX_FUNC_GROUP_STATE_PER_PROCESS; ///< @brief Number of configurable Function Group States per application instance.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t DEFAULT_PROCESS_ENTER_TIMEOUT_MS =
        10000U; ///< @brief Default enter timeout, which is used if no value is set in config.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t DEFAULT_PROCESS_EXIT_TIMEOUT_MS =
        10000U; ///< @brief Default exit timeout, which is used if no value is set in config.
} // namespace ldr
} // namespace exm
#endif
