//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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

#include "core/internal_log.h"

#include <unistd.h>

#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

namespace bosch {
namespace vrte {
namespace log {

const char *inter_log_on_val = "ON";

/// @brief Log Error when the log framework is unusable
void internal_log(const char *prefix, const char *func, const char *msg) {
    std::stringstream ss;
    ss << prefix << ": ara::log[pid=" << getpid() << "] " << func << ": " << msg << "\n";
    std::cerr << ss.str();
}

void internal_log(const char *prefix, const char *func, std::string msg) {
    static const char *enable_internal_log = getenv("ENABLE_INTERNAL_LOG");
    static const bool enable_internal_log_flag =
        (enable_internal_log != nullptr ? (strcmp(enable_internal_log, inter_log_on_val) == 0 ? true : false)
                             : false);  // check: return true only if enable_internal_log is "ON", else false
    if (enable_internal_log_flag) {
        internal_log(prefix, func, msg.c_str());
    }
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
