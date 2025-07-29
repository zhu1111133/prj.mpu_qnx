//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "Logging_LogToDlt.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

/// Translate log type to ara::log log level
/// Array to convert a given log type (enum) to the corresponding ara::log log level.
/* RULECHECKER_comment(0, 4, check_c_style_array, "k_translateLogTypeToLogLevel is implemented\
 as char array and it will be addressed in further release", true_low) */
static constexpr ara::log::LogLevel k_translateLogTypeToLogLevel[k_numberLogTypeElements]{
    ara::log::LogLevel::kFatal,   // LogType: fatal   = 0
    ara::log::LogLevel::kError,   // LogType: error   = 1
    ara::log::LogLevel::kWarn,    // LogType: warning = 2
    ara::log::LogLevel::kInfo,    // LogType: info    = 3
    ara::log::LogLevel::kDebug,   // LogType: debug   = 4
    ara::log::LogLevel::kVerbose  // LogType: verbose = 5
};

LogToDlt::LogToDlt(const ara::core::String& f_contextId, const ara::core::String& f_contextDescription) :
    ISafetyLogger(), dltLogger_p{nullptr}
{
    ara::log::Logger& dltLogger{ara::log::CreateLogger(f_contextId, f_contextDescription)};
    dltLogger_p = &dltLogger;
}

void LogToDlt::logMessage(const ELogType f_logType, const ara::core::String& f_message) const
{
    WithLevel(f_logType) << f_message;
}

void LogToDlt::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                          const ara::core::String& f_scndMessage) const
{
    WithLevel(f_logType) << f_message << f_scndMessage;
}

/* RULECHECKER_comment(0, 5, check_max_parameters, "The 4 parameters is better handled individually instead of further\
 combining under a data structure", true_no_defect) */
void LogToDlt::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                          const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage) const
{
    WithLevel(f_logType) << f_message << f_scndMessage << f_thirdMessage;
}

/* RULECHECKER_comment(0, 5, check_max_parameters, "The 4 parameters is better handled individually instead of further\
 combining under a data structure", true_no_defect) */
void LogToDlt::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                          const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage,
                          const ara::core::String& f_fourthMessage) const
{
    WithLevel(f_logType) << f_message << f_scndMessage << f_thirdMessage << f_fourthMessage;
}

void LogToDlt::logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint8_t f_value) const
{
    WithLevel(f_logType) << f_message << f_value;
}

void LogToDlt::logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint16_t f_value) const
{
    WithLevel(f_logType) << f_message << f_value;
}

void LogToDlt::logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint32_t f_value) const
{
    WithLevel(f_logType) << f_message << f_value;
}

void LogToDlt::logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint64_t f_value) const
{
    WithLevel(f_logType) << f_message << f_value;
}

/* RULECHECKER_comment(0, 30, check_case_clause_syntax, "Break is not provided as move constructor of\
 ara::log::Logger class is explicitly deleted and local variable assignment is not possible", true_low) */
/* RULECHECKER_comment(0, 30, check_switch_clause_break_return, "return is provided as move constructor of\
 ara::log::Logger class is explicitly deleted and local variable assignment is not possible", true_low) */
ara::log::LogStream LogToDlt::WithLevel(const ELogType f_logType) const noexcept
{
    const ara::log::LogLevel logLevel = k_translateLogTypeToLogLevel[static_cast<uint8_t>(f_logType)];

    switch (logLevel)
    {
        case ara::log::LogLevel::kFatal:
            return dltLogger_p->LogFatal();

        case ara::log::LogLevel::kError:
            return dltLogger_p->LogError();

        case ara::log::LogLevel::kWarn:
            return dltLogger_p->LogWarn();

        case ara::log::LogLevel::kInfo:
            return dltLogger_p->LogInfo();

        case ara::log::LogLevel::kDebug:
            return dltLogger_p->LogDebug();

        default:
            return dltLogger_p->LogVerbose();
    }
}

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
