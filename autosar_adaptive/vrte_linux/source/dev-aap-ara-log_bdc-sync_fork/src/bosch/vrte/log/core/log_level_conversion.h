//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef BOSCH_VRTE_LOG_CORE_LOG_LEVEL_CONVERSION_H_
#define BOSCH_VRTE_LOG_CORE_LOG_LEVEL_CONVERSION_H_

#include "bosch/vrte/log/InternalHelpers.h"
#include "ara/log/common.h"
#include "core/internal_log.h"
#include <dlt/dlt_types.h>
#include <unordered_map>
#include <unistd.h>
#include <sstream>

namespace ara {
namespace log {
namespace internal {

// Helper maps and functions to convert log level types to strings
constexpr std::size_t kInvalidLogLevel = 7U;

extern const std::unordered_map<DltLogLevelType, const char*> kDltLevelStringMap;
extern const std::unordered_map<LogLevel, const char*> kLogLevelStringMap;

template <typename T, typename std::enable_if<std::is_same<T, DltLogLevelType>::value, int>::type* = nullptr>
auto& GetLogLevelNameMap() {
    return kDltLevelStringMap;
}
template <typename T, typename std::enable_if<std::is_same<T, LogLevel>::value, int>::type* = nullptr>
auto& GetLogLevelNameMap() {
    return kLogLevelStringMap;
}

template <typename T, typename  = std::enable_if<std::is_same<T, DltLogLevelType>::value || std::is_same<T, LogLevel>::value, bool >>
const char* GetLogLevelString(const T lvl) noexcept {
    auto string_map = GetLogLevelNameMap<T>();
    auto it = string_map.find(lvl);
    return (it != string_map.end()) ? it->second : string_map[static_cast<T>(kInvalidLogLevel)];
}


// Helper maps and functions to convert log level types to ara::log::LogLevel

extern const std::unordered_map<DltLogLevelType, LogLevel> kDltToLogLevelMap;
extern const std::unordered_map<FlatcfgLogLevel, LogLevel> kFlatcfgToLogLevelMap;

template <typename T, typename std::enable_if<std::is_same<T, DltLogLevelType>::value, int>::type* = nullptr>
auto& GetLogLevelConversionMap() {
    return kDltToLogLevelMap;
}
template <typename T, typename std::enable_if<std::is_same<T, FlatcfgLogLevel>::value, int>::type* = nullptr>
auto& GetLogLevelConversionMap() {
    return kFlatcfgToLogLevelMap;
}


template <typename T, typename  = std::enable_if<std::is_same<T, DltLogLevelType>::value || std::is_same<T, FlatcfgLogLevel>::value, bool >>
LogLevel ConvertToLogLevel(T lvl) {
    auto lvl_map = GetLogLevelConversionMap<T>();
    auto it = lvl_map.find(lvl);
    if (it != lvl_map.end()) {
        return it->second;
    } else {
        std::stringstream ss;
        ss << "unknown log level " << static_cast<std::underlying_type_t<T>>(lvl) << ", using kWarn";
        ERROR_LOG(ss.str());

        return LogLevel::kWarn;
    }
}

} // namespace internal
} // namespace log
} // namespace ara
#endif
