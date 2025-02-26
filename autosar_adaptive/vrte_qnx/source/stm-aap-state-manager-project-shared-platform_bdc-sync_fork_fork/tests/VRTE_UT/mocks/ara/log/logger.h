//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/log/logger.h
/// @brief     Header for ara::log::Logger class
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef ARA_LOG_LOGGER_H_
#define ARA_LOG_LOGGER_H_
#include <ara/core/string_view.h>

namespace ara
{

namespace log
{

class LogStream
{
public:
    template <typename T> LogStream& operator<<(const T&)
    {
        return *this;
    }
};

class Logger
{
public:
    Logger() {}
    Logger(ara::core::StringView ctxId)
    {
        m_id = ctxId.data();
    }

    virtual ~Logger() {}

    LogStream LogFatal()
    {
        return LogStream();
    }

    LogStream LogError()
    {
        return LogStream();
    }

    LogStream LogWarn()
    {
        return LogStream();
    }

    LogStream LogInfo()
    {
        return LogStream();
    }

    LogStream LogDebug()
    {
        return LogStream();
    }

    LogStream LogVerbose()
    {
        return LogStream();
    }
    std::string GetId() const noexcept
    {
        return m_id;
    }

private:
    std::string m_id;
};

enum class LogLevel : uint8_t
{
    kOff     = 0x00,  ///< No logging
    kFatal   = 0x01,  ///< Fatal error, not recoverable
    kError   = 0x02,  ///< Error with impact to correct functionality
    kWarn    = 0x03,  ///< Warning if correct behavior cannot be ensured
    kInfo    = 0x04,  ///< Informational, providing high level understanding
    kDebug   = 0x05,  ///< Detailed information for programmers
    kVerbose = 0x06   ///< Extra-verbose debug messages (highest grade of information)
};

Logger& CreateLogger(ara::core::StringView ctxId,
                     ara::core::StringView ctxDescription,
                     LogLevel              ctxDefLogLevel = LogLevel::kInfo)
{
    (void)ctxId;
    (void)ctxDescription;
    (void)ctxDefLogLevel;

    Logger* instance = new Logger(ctxId);
    return *instance;
}

}  // namespace log

}  // namespace ara

#endif /* _ARA_LOG_LOGGER_H_ */
