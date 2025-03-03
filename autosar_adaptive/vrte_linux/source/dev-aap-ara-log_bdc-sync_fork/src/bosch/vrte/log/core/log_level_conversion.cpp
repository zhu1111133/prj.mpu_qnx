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

#include "core/log_level_conversion.h"

namespace ara {
namespace log {
namespace internal {

const std::unordered_map<DltLogLevelType, const char*> kDltLevelStringMap {
    {DLT_LOG_OFF, "off"},
    {DLT_LOG_FATAL, "fatal"},
    {DLT_LOG_ERROR, "error"},
    {DLT_LOG_WARN, "warn"},
    {DLT_LOG_INFO, "info"},
    {DLT_LOG_DEBUG, "debug"},
    {DLT_LOG_VERBOSE, "verbose"},
    {static_cast<DltLogLevelType>(kInvalidLogLevel), "invalid"}
};

const std::unordered_map<LogLevel, const char*> kLogLevelStringMap {
    {LogLevel::kOff, "Off"},
    {LogLevel::kFatal, "Fatal"},
    {LogLevel::kError, "Error"},
    {LogLevel::kWarn, "Warn"},
    {LogLevel::kInfo, "Info"},
    {LogLevel::kDebug, "Debug"},
    {LogLevel::kVerbose, "Verbose"},
    {static_cast<LogLevel>(kInvalidLogLevel), "Invalid log level"}
};

const std::unordered_map<DltLogLevelType, LogLevel> kDltToLogLevelMap {
    {DLT_LOG_DEFAULT, LogLevel::kWarn},
    {DLT_LOG_OFF, LogLevel::kOff},
    {DLT_LOG_FATAL, LogLevel::kFatal},
    {DLT_LOG_ERROR, LogLevel::kError},
    {DLT_LOG_WARN, LogLevel::kWarn},
    {DLT_LOG_INFO, LogLevel::kInfo},
    {DLT_LOG_DEBUG, LogLevel::kDebug},
    {DLT_LOG_VERBOSE, LogLevel::kVerbose},
};

const std::unordered_map<FlatcfgLogLevel, LogLevel> kFlatcfgToLogLevelMap {
    {FlatcfgLogLevel::LOGCFG_LOG_DEFAULT, LogLevel::kWarn},
    {FlatcfgLogLevel::LOGCFG_LOG_OFF, LogLevel::kOff},
    {FlatcfgLogLevel::LOGCFG_LOG_FATAL, LogLevel::kFatal},
    {FlatcfgLogLevel::LOGCFG_LOG_ERROR, LogLevel::kError},
    {FlatcfgLogLevel::LOGCFG_LOG_WARN, LogLevel::kWarn},
    {FlatcfgLogLevel::LOGCFG_LOG_INFO, LogLevel::kInfo},
    {FlatcfgLogLevel::LOGCFG_LOG_DEBUG, LogLevel::kDebug},
    {FlatcfgLogLevel::LOGCFG_LOG_VERBOSE, LogLevel::kVerbose},
};

} // namespace internal
} // namespace log
} // namespace ara