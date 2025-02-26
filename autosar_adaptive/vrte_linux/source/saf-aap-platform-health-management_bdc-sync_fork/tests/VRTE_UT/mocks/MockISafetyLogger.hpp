//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKISAFETYLOGGER_HPP_INCLUDED
#define MOCKISAFETYLOGGER_HPP_INCLUDED

#include <iostream>

#include "bosch/vrte/saf/logging/Logging_ISafetyLogger.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

class MockISafetyLogger : public ISafetyLogger
{
public:
    virtual ~MockISafetyLogger() = default;

    MOCK_CONST_METHOD2(logMessage, void(const ELogType f_logType, const ara::core::String& f_message));
    MOCK_CONST_METHOD3(logMessage, void(const ELogType f_logType, const ara::core::String& f_message,
                                        const ara::core::String& f_scndMessage));
    MOCK_CONST_METHOD4(logMessage,
                       void(const ELogType f_logType, const ara::core::String& f_message,
                            const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage));
    MOCK_CONST_METHOD5(logMessage, void(const ELogType f_logType, const ara::core::String& f_message,
                                        const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage,
                                        const ara::core::String& f_fourthMessage));
    MOCK_CONST_METHOD3(logMessage,
                       void(const ELogType f_logType, const ara::core::String& f_message, const uint8_t f_value));
    MOCK_CONST_METHOD3(logMessage,
                       void(const ELogType f_logType, const ara::core::String& f_message, const uint16_t f_value));
    MOCK_CONST_METHOD3(logMessage,
                       void(const ELogType f_logType, const ara::core::String& f_message, const uint32_t f_value));
    MOCK_CONST_METHOD3(logMessage,
                       void(const ELogType f_logType, const ara::core::String& f_message, const uint64_t f_value));
};

static const ara::core::String k_translateLogTypeToString[k_numberLogTypeElements]{
    "FATAL: ",  // LogType: fatal   = 0
    "ERROR: ",  // LogType: error   = 1
    "WARNG: ",  // LogType: warning = 2
    "INFO:  ",  // LogType: info    = 3
    "DEBUG: ",  // LogType: debug   = 4
    "UNKWN: "   // LogType: verbose = 5
};

// Pretty print the LogLevel in GTest error messages
inline void PrintTo(const ELogType f_logType, ::std::ostream* os)
{
    *os << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)];
}

// In death tests (e.g. exit(..) calls) it is not possible to use GMOCK
// Therefore a implementation is given which forwards the logMessage calls to std::cerr which can still be tested.
class DeathISafetyLogger : public ISafetyLogger
{
public:
    void logMessage(const ELogType f_logType, const ara::core::String& f_message) const override
    {
        std::cerr << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << std::endl;
    }

    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage) const override
    {
        std::cerr << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_scndMessage
                  << std::endl;
    }

    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage) const override
    {
        std::cerr << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_scndMessage
                  << f_thirdMessage << std::endl;
    }

    void logMessage(const ELogType f_logType, const ara::core::String& f_message,
                    const ara::core::String& f_scndMessage, const ara::core::String& f_thirdMessage,
                    const ara::core::String& f_fourthMessage) const override
    {
        std::cerr << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_scndMessage
                  << f_thirdMessage << f_fourthMessage << std::endl;
    }

    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint8_t f_value) const override
    {
        std::cerr << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_value << std::endl;
    }

    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint16_t f_value) const override
    {
        std::cerr << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_value << std::endl;
    }

    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint32_t f_value) const override
    {
        std::cerr << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_value << std::endl;
    }

    void logMessage(const ELogType f_logType, const ara::core::String& f_message, const uint64_t f_value) const override
    {
        std::cerr << k_translateLogTypeToString[static_cast<uint8_t>(f_logType)] << f_message << f_value << std::endl;
    }
};

static MockISafetyLogger* s_mockISafetyLogger_p = new MockISafetyLogger;

ISafetyLogger& ISafetyLogger::getInstance(const ELoggerName f_loggerName)
{
    (void)f_loggerName;
    static DeathISafetyLogger s_deathLogger;
    ISafetyLogger* logger_p;

    if (s_mockISafetyLogger_p != nullptr)
    {
        logger_p = s_mockISafetyLogger_p;
    }
    else
    {
        logger_p = &s_deathLogger;
    }

    return *logger_p;
}

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
