//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_LEVEL_CONVERSION_H_
#define BOSCH_VRTE_LOG_CORE_LOG_LEVEL_CONVERSION_H_

#include <ara/core/map.h>
#include <dlt/dlt_types.h>
#include <unistd.h>

#include <iostream>
#include <sstream>
#include <unordered_map>

#include "ara/core/string.h"
#include "ara/log/common.h"
#include "bosch/vrte/log/InternalHelpers.h"
#include "core/config.h"
#include "core/internal_log.h"
#include "core/pool_allocator.h"

namespace ara {
namespace log {
namespace internal {

// clang-format off
// RULECHECKER_comment(3, 1, check_static_object_dynamic_initialization, "GetLogLevelNameMap doesn't have dependencies with another static variable. Therefore maintainability, readability, and testability are not compromised.", true)
template <typename T, typename std::enable_if<std::is_same<T, DltLogLevelType>::value, int>::type* = nullptr>
const std::unordered_map<DltLogLevelType, const char*>& GetLogLevelNameMap() {
    static const std::unordered_map<DltLogLevelType, const char*> kDltLevelStringMap {
        {DLT_LOG_OFF, "off"},
        {DLT_LOG_FATAL, "fatal"},
        {DLT_LOG_ERROR, "error"},
        {DLT_LOG_WARN, "warn"},
        {DLT_LOG_INFO, "info"},
        {DLT_LOG_DEBUG, "debug"},
        {DLT_LOG_VERBOSE, "verbose"}
    };
    return kDltLevelStringMap;
}

// RULECHECKER_comment(3, 1, check_static_object_dynamic_initialization, "GetLogLevelNameMap doesn't have dependencies with another static variable. Therefore maintainability, readability, and testability are not compromised.", true)
template <typename T, typename std::enable_if<std::is_same<T, LogLevel>::value, int>::type* = nullptr>
const std::unordered_map<LogLevel, const char*>& GetLogLevelNameMap() {
    static const std::unordered_map<LogLevel, const char*> kLogLevelStringMap {
        {LogLevel::kOff, "Off"},
        {LogLevel::kFatal, "Fatal"},
        {LogLevel::kError, "Error"},
        {LogLevel::kWarn, "Warn"},
        {LogLevel::kInfo, "Info"},
        {LogLevel::kDebug, "Debug"},
        {LogLevel::kVerbose, "Verbose"}
    };
    return kLogLevelStringMap;
}

template <typename T,
          typename = std::enable_if<std::is_same<T, DltLogLevelType>::value || std::is_same<T, LogLevel>::value, bool>>
const char* GetLogLevelString(const T lvl) noexcept {
    const auto& string_map = GetLogLevelNameMap<T>();
    auto it = string_map.find(lvl);
    return (it != string_map.end()) ? it->second : "Invalid Log Level!";
}

// Helper maps and functions to convert log level types to ara::log::LogLevel
// RULECHECKER_comment(3, 1, check_static_object_dynamic_initialization, "GetLogLevelConversionMap doesn't have dependencies with another static variable. Therefore maintainability, readability, and testability are not compromised.", true)
template <typename T, typename std::enable_if<std::is_same<T, DltLogLevelType>::value, int>::type* = nullptr>
const std::unordered_map<DltLogLevelType, LogLevel>& GetLogLevelConversionMap() {
    static const std::unordered_map<DltLogLevelType, LogLevel> kDltToLogLevelMap {
        {DLT_LOG_DEFAULT, LogLevel::kWarn},
        {DLT_LOG_OFF, LogLevel::kOff},
        {DLT_LOG_FATAL, LogLevel::kFatal},
        {DLT_LOG_ERROR, LogLevel::kError},
        {DLT_LOG_WARN, LogLevel::kWarn},
        {DLT_LOG_INFO, LogLevel::kInfo},
        {DLT_LOG_DEBUG, LogLevel::kDebug},
        {DLT_LOG_VERBOSE, LogLevel::kVerbose}
    };
    return kDltToLogLevelMap;
}

// RULECHECKER_comment(3, 1, check_static_object_dynamic_initialization, "GetLogLevelConversionMap doesn't have dependencies with another static variable. Therefore maintainability, readability, and testability are not compromised.", true)
template <typename T, typename std::enable_if<std::is_same<T, FlatcfgLogLevel>::value, int>::type* = nullptr>
const std::unordered_map<FlatcfgLogLevel, LogLevel>& GetLogLevelConversionMap() {
    static const std::unordered_map<FlatcfgLogLevel, LogLevel> kFlatcfgToLogLevelMap {
        {FlatcfgLogLevel::LOGCFG_LOG_DEFAULT, LogLevel::kWarn},
        {FlatcfgLogLevel::LOGCFG_LOG_OFF, LogLevel::kOff},
        {FlatcfgLogLevel::LOGCFG_LOG_FATAL, LogLevel::kFatal},
        {FlatcfgLogLevel::LOGCFG_LOG_ERROR, LogLevel::kError},
        {FlatcfgLogLevel::LOGCFG_LOG_WARN, LogLevel::kWarn},
        {FlatcfgLogLevel::LOGCFG_LOG_INFO, LogLevel::kInfo},
        {FlatcfgLogLevel::LOGCFG_LOG_DEBUG, LogLevel::kDebug},
        {FlatcfgLogLevel::LOGCFG_LOG_VERBOSE, LogLevel::kVerbose}
    };
    return kFlatcfgToLogLevelMap;
}

template <typename T, typename = std::enable_if<
                          std::is_same<T, DltLogLevelType>::value || std::is_same<T, FlatcfgLogLevel>::value, bool>>
LogLevel ConvertToLogLevel(T lvl) {
    const auto& lvl_map = GetLogLevelConversionMap<T>();
    auto it = lvl_map.find(lvl);
    if (it != lvl_map.end()) {
        return it->second;
    } else {
        ERROR_LOG("unknown log level " << static_cast<std::underlying_type_t<T>>(lvl) << ", using kWarn");
        return LogLevel::kWarn;
    }
}
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "kStringToLogLevelMap doesn't have dependencies with another static variable. Therefore maintainability, readability, and testability are not compromised.", true)
static const std::unordered_map<ara::core::String, LogLevel> kStringToLogLevelMap {
    {"OFF", LogLevel::kOff},
    {"FATAL", LogLevel::kFatal},
    {"ERROR", LogLevel::kError},
    {"WARN", LogLevel::kWarn},
    {"INFO", LogLevel::kInfo},
    {"DEBUG", LogLevel::kDebug},
    {"VERBOSE", LogLevel::kVerbose}
};

inline LogLevel ConvertStringToLogLevel(const ara::core::StringView& str) {
    auto it = kStringToLogLevelMap.find(str.data());
    return (it != kStringToLogLevelMap.end()) ? it->second : LogLevel::kWarn;
}
// clang-format on

}  // namespace internal
}  // namespace log
}  // namespace ara

#endif
