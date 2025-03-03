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

#include "Logging_LogToConsole.hpp"

#include <iostream>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

/* RULECHECKER_comment(0, 12, check_c_style_array, "k_translateLogTypeToString is implemented\
 as char array and it will be addressed in further release", true_low) */
/* RULECHECKER_comment(0, 12, check_static_object_dynamic_initialization, "k_translateLogTypeToString is const-initialized\
 as the object created with static qualifier", true_low) */
const ara::core::String LogToConsole::k_translateLogTypeToString[k_numberLogTypeElements]{
    " - FATAL: ",  // LogType: fatal   = 0
    " - ERROR: ",  // LogType: error   = 1
    " - WARNG: ",  // LogType: warning = 2
    " - INFO:  ",  // LogType: info    = 3
    " - DEBUG: ",  // LogType: debug   = 4
    " - UNKWN: "   // LogType: verbose = 5
};

LogToConsole::LogToConsole(const ara::core::String& f_loggerName) : ISafetyLogger(),
    loggerName{f_loggerName}
{
    static_cast<void>(f_loggerName);
}

void LogToConsole::logMessage(const ELogType f_logType, const ara::core::String& f_message) const
{
    std::cout << loggerName << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << "\n";
}

void LogToConsole::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                              const ara::core::String& f_scndMessage) const
{
    std::cout << loggerName << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_scndMessage
              << "\n";
}

/* RULECHECKER_comment(0, 5, check_max_parameters, "The 4 parameters is better handled individually instead of further\
 combining under a data structure", true_no_defect) */
void LogToConsole::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                              const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage) const
{
    std::cout << loggerName << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_scndMessage
              << f_thirdMessage << "\n";
}

/* RULECHECKER_comment(0, 5, check_max_parameters, "The 4 parameters is better handled individually instead of further\
 combining under a data structure", true_no_defect) */
void LogToConsole::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                              const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage,
                              const ara::core::String& f_fourthMessage) const
{
    std::cout << loggerName << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_scndMessage
              << f_thirdMessage << f_fourthMessage << "\n";
}

void LogToConsole::logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint8_t f_value) const
{
    std::cout << loggerName << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)]
              << f_message
              // Avoid uint8_t numveric value getting converted to ASCII symbol by casting it to uint16_t
              << static_cast<uint16_t>(f_value) << "\n";
}

void LogToConsole::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                              const uint16_t f_value) const
{
    std::cout << loggerName << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_value
              << "\n";
}

void LogToConsole::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                              const uint32_t f_value) const
{
    std::cout << loggerName << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_value
              << "\n";
}

void LogToConsole::logMessage(const ELogType f_logType, const ara::core::String& f_message,
                              const uint64_t f_value) const
{
    std::cout << loggerName << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_value
              << "\n";
}

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
