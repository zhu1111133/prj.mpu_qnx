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
#ifndef LOGGING_LOGTODLT_HPP_INCLUDED
#define LOGGING_LOGTODLT_HPP_INCLUDED

#include <ara/core/string.h>
#include <ara/log/logger.h>

#include "Logging_ISafetyLogger.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

/// Log to DLT
/// Logging to DLT with interfaces specified by the base class.
class LogToDlt : public ISafetyLogger
{
public:
    /// Delete default constructor
    /// The object shall always be created with a context identifier and description.
    LogToDlt() = delete;

    /// Constructor
    /// @param [in] f_contextId             The _up to four-character_ ID
    /// @param [in] f_contextDescription    Logger description
    LogToDlt(const ara::core::String& f_contextId, const ara::core::String& f_contextDescription);

    /* RULECHECKER_comment(0, 4, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    /// Destructor
    ~LogToDlt() override = default;

    /// No copy constructor
    LogToDlt(const LogToDlt&) = delete;

    /// No copy assignment
    LogToDlt& operator=(const LogToDlt&) = delete;

    /// @brief No Move constructor
    LogToDlt(LogToDlt&&) = delete;

    /// @brief No Move Assignment
    LogToDlt& operator=(LogToDlt&&) = delete;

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
    /// returns LogStream with level translated ELogType
    ara::log::LogStream WithLevel(const ELogType f_logType) const noexcept;

private:
    /// Pointer to ara::log logger object
    ara::log::Logger* dltLogger_p;
};

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
