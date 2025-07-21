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

/// @file      EnVariables.hpp
/// @brief     Environment Variables Interface
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef ENVARIABLES_HPP_INCLUDED
#define ENVARIABLES_HPP_INCLUDED

namespace exm
{
namespace utils
{
/* Environment Variable */

/// @brief Definition of the environment variable name of execution client
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] Because of the global Config values used throughout the project.
static constexpr const char* EXE_CLIENT_ENV_VAR = "EXE_CLIENT";

/// @brief Definition of the environment variable name of the executable version
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] Because of the global Config values used throughout the project.
static constexpr const char* EXECUTABLE_VERSION_ENV_VAR = "EXECUTABLE_VERSION";

/// @brief Definition of the environment variable name of the ProcessIdentifier
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] Because of the global Config values used throughout the project.
static constexpr const char* PROCESS_IDENTIFIER_ENV_VAR = "PROCESSIDENTIFIER";

/// @brief Definition of the environment variable name of the LogTraceDefaultLogLevel
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr const char* LOGTRACE_DEFAULTLOGLEVEL_ENV_VAR = "LOGTRACEDEFAULTLOGLEVEL";

/// @brief Definition of the environment variable name of the LogTraceFilePath
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr const char* LOGTRACE_FILEPATH_ENV_VAR = "LOGTRACEFILEPATH";

/// @brief Definition of the environment variable name of the LogTraceFilePath
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr const char* LOGTRACE_FILESIZE_ENV_VAR = "LOGTRACEFILESIZE";

/// @brief Definition of the environment variable name of the LogTraceLogMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr const char* LOGTRACE_LOGMODE_ENV_VAR = "LOGTRACELOGMODE";

/// @brief Definition of the environment variable name of the LogTraceProcessId
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr const char* LOGTRACE_PROCESSID_ENV_VAR = "LOGTRACEPROCESSID";

/// @brief Definition of the environment variable name of the LogTraceProcessDesc
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr const char* LOGTRACE_PROCESSDESC_ENV_VAR = "LOGTRACEPROCESSDESC";

/// @brief Definition of the environment variable name to exchange file descriptors.
// clang-format off
// candidate_for_removal
/* RULECHECKER_comment(3, 1, check_single_use_pod_variable, "Not used in this repository, but may be used throughout the project.", true); */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation] Not used in this repository, but may be used throughout the project.
static constexpr const char* CLIENT_RECEIVE_PIPE_ENV_VAR = "FGC_RX";
/// @brief Definition of the environment variable name to exchange file descriptors.
// candidate_for_removal
/* RULECHECKER_comment(3, 1, check_single_use_pod_variable, "Not used in this repository, but may be used throughout the project.", true); */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation] Not used in this repository, but may be used throughout the project.
static constexpr const char* CLIENT_SEND_PIPE_ENV_VAR = "FGC_TX";
// clang-format on
} // namespace utils
} // namespace exm
#endif
