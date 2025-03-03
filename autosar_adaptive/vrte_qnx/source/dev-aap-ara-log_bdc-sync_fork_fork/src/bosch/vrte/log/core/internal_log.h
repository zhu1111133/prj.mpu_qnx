//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

/// @file internal_log.h
/// @brief Print internal debugging log messages to stderr.
//=========================================================

#ifndef BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_
#define BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_

#include <ara/core/string.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

#include "ara/log/common.h"

namespace bosch {
namespace vrte {
namespace log {

// Suffix macro: use on dlt header constants to avoid SCA warnings
// "Underlying signedness conversion"
#define APPEND(x, y) x##y
#define U16(x) APPEND(x, U)
#define U32(x) APPEND(x, UL)

/// @brief Log Error when the log framework is unusable
bool IsInternalLogEnabled();
ara::log::LogLevel GetInternalLogLevel();
const char* GetLogModeString(ara::log::LogMode mode);

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#ifdef __CTC__
#define EXCLUDE_COVERAGE_START(justification) _Pragma("CTC ANNOTATION justification") _Pragma("CTC SKIP")
#else
#define EXCLUDE_COVERAGE_START(justification)
#endif

#ifdef __CTC__
#define EXCLUDE_COVERAGE_END _Pragma("CTC ENDSKIP")
#else
#define EXCLUDE_COVERAGE_END
#endif

// Definitions for log macros
#define FATAL_LOG(msg)                                                                                      \
    EXCLUDE_COVERAGE_START("Debugging functionality not active by default")                                 \
    if (bosch::vrte::log::IsInternalLogEnabled()) {                                                         \
        if (bosch::vrte::log::GetInternalLogLevel() >= ara::log::LogLevel::kFatal) {                        \
            std::cerr << "FATAL"                                                                            \
                      << ": ara::log [pid = " << getpid() << "] " << __func__ << ": " << msg << std::endl;  \
        }                                                                                                   \
    }                                                                                                       \
    EXCLUDE_COVERAGE_END

#define ERROR_LOG(msg)                                                                                      \
    EXCLUDE_COVERAGE_START("Debugging functionality not active by default")                                 \
    if (bosch::vrte::log::IsInternalLogEnabled()) {                                                         \
        if (bosch::vrte::log::GetInternalLogLevel() >= ara::log::LogLevel::kError) {                        \
            std::cerr << "ERROR"                                                                            \
                      << ": ara::log [pid = " << getpid() << "] " << __func__ << ": " << msg << std::endl;  \
        }                                                                                                   \
    }                                                                                                       \
    EXCLUDE_COVERAGE_END

#define WARN_LOG(msg)                                                                                       \
    EXCLUDE_COVERAGE_START("Debugging functionality not active by default")                                 \
    if (bosch::vrte::log::IsInternalLogEnabled()) {                                                         \
        if (bosch::vrte::log::GetInternalLogLevel() >= ara::log::LogLevel::kWarn) {                         \
            std::cerr << "WARN"                                                                             \
                      << ": ara::log [pid = " << getpid() << "] " << __func__ << ": " << msg << std::endl;  \
        }                                                                                                   \
    }                                                                                                       \
    EXCLUDE_COVERAGE_END

/* These should only be used for debugging, real logs should go into the INTM LogChannel */
#define INFO_LOG(msg)                                                                                       \
    EXCLUDE_COVERAGE_START("Debugging functionality not active by default")                                 \
    if (bosch::vrte::log::IsInternalLogEnabled()) {                                                         \
        if (bosch::vrte::log::GetInternalLogLevel() >= ara::log::LogLevel::kInfo) {                         \
            std::cerr << "INFO"                                                                             \
                      << ": ara::log [pid = " << getpid() << "] " << __func__ << ": " << msg << std::endl;  \
        }                                                                                                   \
    }                                                                                                       \
    EXCLUDE_COVERAGE_END

#define DEBUG_LOG(msg)                                                                                      \
    EXCLUDE_COVERAGE_START("Debugging functionality not active by default")                                 \
    if (bosch::vrte::log::IsInternalLogEnabled()) {                                                         \
        if (bosch::vrte::log::GetInternalLogLevel() >= ara::log::LogLevel::kDebug) {                        \
            std::cerr << "DEBUG"                                                                            \
                      << ": ara::log [pid = " << getpid() << "] " << __func__ << ": " << msg << std::endl;  \
        }                                                                                                   \
    }                                                                                                       \
    EXCLUDE_COVERAGE_END

#define VERBOSE_LOG(msg)                                                                                    \
    EXCLUDE_COVERAGE_START("Debugging functionality not active by default")                                 \
    if (bosch::vrte::log::IsInternalLogEnabled()) {                                                         \
        if (bosch::vrte::log::GetInternalLogLevel() >= ara::log::LogLevel::kVerbose) {                      \
            std::cerr << "VERBOSE"                                                                          \
                      << ": ara::log [pid = " << getpid() << "] " << __func__ << ": " << msg << std::endl;  \
        }                                                                                                   \
    }                                                                                                       \
    EXCLUDE_COVERAGE_END

#endif  // BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_
