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
#ifndef LOGGING_LOGDISABLED_HPP_INCLUDED
#define LOGGING_LOGDISABLED_HPP_INCLUDED

#include "Logging_ISafetyLogger.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

/// Logging disabled
/// Do not log anything but still fulfill the interfaces specified by the base class.
class LogDisabled : public ISafetyLogger
{
public:
    /// Constructor
    LogDisabled() : ISafetyLogger()
    {
    }

    /// Destructor
    virtual ~LogDisabled() override = default;

    /// Dummy implementation for base class interface
    void logMessage(const ELogType f_logType, const ara::core::String& f_message) const override
    {
        (void)f_logType;
        (void)f_message;
    }

    /// Dummy implementation for base class interface
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage) const override
    {
        (void)f_logType;
        (void)f_message;
        (void)f_scndMessage;
    }

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage) const override
    {
        (void)f_logType;
        (void)f_message;
        (void)f_scndMessage;
        (void)f_thirdMessage;
    }

    /// Refer to method description of base class
    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage,
                    const ara::core::String& f_fourthMessage) const override
    {
        (void)f_logType;
        (void)f_message;
        (void)f_scndMessage;
        (void)f_thirdMessage;
        (void)f_fourthMessage;
    }

    /// Dummy implementation for base class interface
    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint8_t f_value) const override
    {
        (void)f_logType;
        (void)f_message;
        (void)f_value;
    }

    /// Dummy implementation for base class interface
    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint16_t f_value) const override
    {
        (void)f_logType;
        (void)f_message;
        (void)f_value;
    }

    /// Dummy implementation for base class interface
    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint32_t f_value) const override
    {
        (void)f_logType;
        (void)f_message;
        (void)f_value;
    }

    /// Dummy implementation for base class interface
    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint64_t f_value) const override
    {
        (void)f_logType;
        (void)f_message;
        (void)f_value;
    }
};

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
