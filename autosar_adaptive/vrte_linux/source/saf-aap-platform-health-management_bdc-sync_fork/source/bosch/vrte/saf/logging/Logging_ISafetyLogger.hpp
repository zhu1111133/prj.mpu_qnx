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
#ifndef LOGGING_ISAFETYLOGGER_HPP_INCLUDED
#define LOGGING_ISAFETYLOGGER_HPP_INCLUDED

#include <ara/core/string.h>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

/// Enum class providing the possible
/// logger names
enum class ELoggerName : uint8_t
{
    softwareWatchdog = 0,
    errorManagement = 1
};

/// Enum class providing the possible
/// types (severities) of the message to be logged
enum class ELogType : uint8_t
{
    fatal = 0,
    error = 1,
    warning = 2,
    inform = 3,
    debug = 4,
    verbose = 5,
};

/// Number of severity levels supported for the messages
static constexpr uint8_t k_numberLogTypeElements{6U};

/// Safety logging interface class
/// Specifies the interfaces provided by the internal logging library.
/// @todo Check whether logging methods of ISafetyLogger class can be implemented without
/// using ara::core::String or std::string (to prevent dynamic memory allocation).
/// RATIONALE: It might be required to use the logging functionalities in a catch block
/// in case of exceptions from "new" expression. In that case, dynamic memory allocation
/// cannot further be used in the catch block, to handle the exceptions.
class ISafetyLogger
{
public:
    /// Get logger instance (Singleton)
    /// Returns the single instance of the requested logger.
    /// @param [in]     f_loggerName    Name of logger which instance shall be returned.
    /// @return  ISafetyLogger&         Reference to logger instance
    static ISafetyLogger& getInstance(const ELoggerName f_loggerName);

    /* RULECHECKER_comment(2, 74, check_undefined_extern,
                           "This is pure virtual function. One definition rule is not applicable.", false) */
    /// Log message
    /// Triggers a write of the log message to the referenced logger.
    /// @param [in]     f_logType       Type of log message e.g. error, warning.
    /// @param [in]     f_message       Message to be logged.
    virtual void logMessage(const ELogType f_logType, const ara::core::String& f_message) const = 0;

    /// Log message
    /// Triggers a write of the log message to the referenced logger.
    /// @param [in]     f_logType       Type of log message e.g. error, warning.
    /// @param [in]     f_message       Message to be logged.
    /// @param [in]     f_scndMessage   Second message to be logged, e.g. for variable dependent strings.
    virtual void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                            const ara::core::String& f_scndMessage) const = 0;

    /// Log message
    /// Triggers a write of the log message to the referenced logger.
    /// @param [in]     f_logType       Type of log message e.g. error, warning.
    /// @param [in]     f_message       Message to be logged.
    /// @param [in]     f_scndMessage   Second message to be logged, e.g. for variable dependent strings.
    /// @param [in]     f_thirdMessage  Third message to be logged, e.g. for variable dependent strings.
    virtual void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                            const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage) const = 0;

    /// Log message
    /// Triggers a write of the log message to the referenced logger.
    /// @param [in]     f_logType       Type of log message e.g. error, warning.
    /// @param [in]     f_message       Message to be logged.
    /// @param [in]     f_scndMessage   Second message to be logged, e.g. for variable dependent strings.
    /// @param [in]     f_thirdMessage  Third message to be logged, e.g. for variable dependent strings.
    /// @param [in]     f_fourthMessage Fourth message to be logged, e.g. for variable dependent strings.
    virtual void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                            const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage,
                            const ara::core::String& f_fourthMessage) const = 0;

    /// Log message
    /// Triggers a write of the log message to the referenced logger.
    /// @param [in]     f_logType       Type of log message e.g. error, warning.
    /// @param [in]     f_message       Message to be logged.
    /// @param [in]     f_value         Value relevant for log message.
    virtual void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                            const uint8_t f_value) const = 0;

    /// Log message
    /// Triggers a write of the log message to the referenced logger.
    /// @param [in]     f_logType       Type of log message e.g. error, warning.
    /// @param [in]     f_message       Message to be logged.
    /// @param [in]     f_value         Value relevant for log message.
    virtual void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                            const uint16_t f_value) const = 0;

    /// Log message
    /// Triggers a write of the log message to the referenced logger.
    /// @param [in]     f_logType       Type of log message e.g. error, warning.
    /// @param [in]     f_message       Message to be logged.
    /// @param [in]     f_value         Value relevant for log message.
    virtual void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                            const uint32_t f_value) const = 0;

    /// Log message
    /// Triggers a write of the log message to the referenced logger.
    /// @param [in]     f_logType       Type of log message e.g. error, warning.
    /// @param [in]     f_message       Message to be logged.
    /// @param [in]     f_value         Value relevant for log message.
    virtual void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                            const uint64_t f_value) const = 0;

    /// Protected destructor (Singleton)
    /// It shall not be possible to call a delete on the singleton object from
    /// outside the class.
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    virtual ~ISafetyLogger() = default;

protected:
    /// Protected constructor (Singleton)
    /// Creation of instance shall only be allowed from the get instance method
    /// of the singleton implementation.
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default constructor is not provided\
       a function body", true_no_defect) */
    ISafetyLogger() = default;

    /// Delete copy constructor
    /// Creation of instance shall only be allowed from the get instance method
    /// of the singleton implementation.
    ISafetyLogger(const ISafetyLogger&) = delete;

    /// Delete copy assignment
    /// It shall not be possible to call a delete on the singleton object from
    /// outside the class.
    ISafetyLogger& operator=(const ISafetyLogger&) = delete;

    /// @brief No Move constructor
    ISafetyLogger(ISafetyLogger&&) = delete;

    /// @brief No Move Assignment
    ISafetyLogger& operator=(ISafetyLogger&&) = delete;
};

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
