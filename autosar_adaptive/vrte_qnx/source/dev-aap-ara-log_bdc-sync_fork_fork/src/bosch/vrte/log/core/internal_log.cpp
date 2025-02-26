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
/// @brief Print internal log to stderr
//==============================================================================

#include "core/internal_log.h"

#include <unistd.h>

#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

#include "core/log_level_conversion.h"

namespace bosch {
namespace vrte {
namespace log {

bool CheckInternalLogEnv() {
    ara::core::StringView enable_internal_log = getenv("ENABLE_INTERNAL_LOG");
    return (enable_internal_log == "ON");
}

ara::log::LogLevel GetInternalLogLevelEnv() {
    ara::core::StringView internal_loglvl_str = getenv("INTERNAL_LOG_LEVEL");
    return !(internal_loglvl_str.empty()) ? ara::log::internal::ConvertStringToLogLevel(internal_loglvl_str)
                                          : ara::log::LogLevel::kWarn;
}
bool IsInternalLogEnabled() {
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "static variable is declared as const, enforcing constant-initialization by the compiler", true)
    static const bool is_internal_log_enabled = CheckInternalLogEnv();
    return is_internal_log_enabled;
}

ara::log::LogLevel GetInternalLogLevel() {
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "static variable is declared as const, enforcing constant-initialization by the compiler", true)
    static const ara::log::LogLevel internal_loglvl = GetInternalLogLevelEnv();
    return internal_loglvl;
}

const char* GetLogModeString(const ara::log::LogMode mode) {
    switch (mode) {
        case ara::log::LogMode::kRemote:
            return "Remote";
        case ara::log::LogMode::kFile:
            return "File";
        case ara::log::LogMode::kConsole:
            return "Console";
        default:
            return "Invalid Log Mode!";
    }
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
