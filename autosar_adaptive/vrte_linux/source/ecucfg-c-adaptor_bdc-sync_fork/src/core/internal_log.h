//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file internal_log.h
/// @brief Print internal log to stderr
//==============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_
#define BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_

#include <stdio.h>
#include <unistd.h>

#include <iostream>
#include <sstream>
#include <string>

namespace bosch {
namespace vrte {
namespace log {
 
inline void internal_log(const char *prefix, const char *func, const char *msg) {
     std::stringstream ss;
     ss << prefix << ": ara::log[pid=" << getpid() << "] " << func << ": " << msg << "\n";
     std::cerr << ss.str(); 
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#define FATAL_LOG(msg) bosch::vrte::log::internal_log("FATAL", __func__, (msg))
#define ERROR_LOG(msg) bosch::vrte::log::internal_log("ERROR", __func__, (msg))
#define WARN_LOG(msg) bosch::vrte::log::internal_log("WARN", __func__, (msg))

/* These should only be used for debugging, real logs should go into the INTM LogChannel */
#ifdef DEBUG_CFG_ADAPTOR
#define INFO_LOG(msg) bosch::vrte::log::internal_log("INFO", __func__, (msg))
#define DEBUG_LOG(msg) bosch::vrte::log::internal_log("DEBUG", __func__, (msg))
#define VERBOSE_LOG(msg) bosch::vrte::log::internal_log("VERBOSE", __func__, (msg))

#else
#define INFO_LOG(msg) \
    do {              \
    } while (false)

#define DEBUG_LOG(msg) \
    do {               \
    } while (false)

#define VERBOSE_LOG(msg) \
    do {                 \
    } while (false)
#endif  // DEBUG_CFG_ADAPTOR


#endif  // BOSCH_VRTE_LOG_CORE_INTERNAL_LOG_H_
