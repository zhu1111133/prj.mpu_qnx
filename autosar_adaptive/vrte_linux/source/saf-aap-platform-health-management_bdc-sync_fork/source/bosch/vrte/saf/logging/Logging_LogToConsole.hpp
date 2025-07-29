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
#ifndef LOGGING_LOGTOCONSOLE_HPP_INCLUDED
#define LOGGING_LOGTOCONSOLE_HPP_INCLUDED

#include <ara/core/string.h>

#include "Logging_ISafetyLogger.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

/// Log to console
/// Basic logging to console with interfaces specified by the base class.
class LogToConsole : public ISafetyLogger
{
public:
    /// Delete default constructor
    /// The object shall always be created with a logger name
    LogToConsole() = delete;

    /// Constructor
    /// @param [in]     f_loggerName    Logger name that shall appear in the console output.
    explicit LogToConsole(const ara::core::String& f_loggerName);

    /// Destructor
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    ~LogToConsole() override = default;

    /// No copy constructor
    LogToConsole(const LogToConsole&) = delete;

    /// No copy assignment
    LogToConsole& operator=(const LogToConsole&) = delete;

    /// @brief No Move constructor
    LogToConsole(LogToConsole&&) = delete;

    /// @brief No Move Assignment
    LogToConsole& operator=(LogToConsole&&) = delete;

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message) const override;

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage) const override;

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage) const override;

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage,
                    const ara::core::String& f_fourthMessage) const override;

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint8_t f_value) const override;

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const uint16_t f_value) const override;

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const uint32_t f_value) const override;

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const uint64_t f_value) const override;

protected:
    /* RULECHECKER_comment(0, 5, check_c_style_array, "k_translateLogTypeToString is implemented\
       as char array and it will be addressed in further release", true_low) */
    /// Translate log type to string
    /// Array to convert a given log type (enum) to a string that shall appear in the console output.
    static const ara::core::String k_translateLogTypeToString[k_numberLogTypeElements];

private:
    /// Logger name
    /// Logger name that shall appear in the console output.
    ara::core::String loggerName;
};

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
