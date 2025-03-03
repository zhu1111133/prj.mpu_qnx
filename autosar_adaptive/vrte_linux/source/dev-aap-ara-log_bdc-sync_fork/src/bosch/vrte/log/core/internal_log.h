//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file internal_log.h
/// @brief Print internal log to stderr
//==============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_
#define BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_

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
#define APPEND(x, y) x ## y
#define U16(x) APPEND(x, U)
#define U32(x) APPEND(x, UL)

/// @brief Log Error when the log framework is unusable
void internal_log(const char *prefix, const char *func, const char *msg);

void internal_log(const char *prefix, const char *func, std::string msg);

#define FATAL_LOG(msg)                                            \
    do {                                                          \
        bosch::vrte::log::internal_log("FATAL", __func__, (msg)); \
    } while (false)
#define ERROR_LOG(msg)                                            \
    do {                                                          \
        bosch::vrte::log::internal_log("ERROR", __func__, (msg)); \
    } while (false)
#define WARN_LOG(msg)                                            \
    do {                                                         \
        bosch::vrte::log::internal_log("WARN", __func__, (msg)); \
    } while (false)

/* These should only be used for debugging, real logs should go into the INTM LogChannel */
#define INFO_LOG(msg)                                            \
    do {                                                         \
        bosch::vrte::log::internal_log("INFO", __func__, (msg)); \
    } while (false)
#define DEBUG_LOG(msg)                                            \
    do {                                                          \
        bosch::vrte::log::internal_log("DEBUG", __func__, (msg)); \
    } while (false)
#define VERBOSE_LOG(msg)                                            \
    do {                                                            \
        bosch::vrte::log::internal_log("VERBOSE", __func__, (msg)); \
    } while (false)

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_
