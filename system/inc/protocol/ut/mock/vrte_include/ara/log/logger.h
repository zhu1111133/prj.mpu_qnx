//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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

#ifndef _ARA_LOG_LOGGER_H_
#define _ARA_LOG_LOGGER_H_

#include <string>
#include "ara/core/string_view.h"

namespace ara
{

namespace log
{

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
};

extern Logger& CreateLogger(const ara::core::StringView& ctxId, 
                        const ara::core::StringView& ctxDescription,
                        LogLevel              ctxDefLogLevel = LogLevel::kInfo);

// struct LogHex8 {
//     std::uint8_t value;
// };

// struct LogHex16 {
//     std::uint16_t value;
// };

// struct LogHex32 {
//     std::uint32_t value;
// };

// struct LogHex64 {
//     std::uint64_t value;
// };

using LogHex8 = int;
using LogHex16 = int;
using LogHex32 = int;
using LogHex64 = long long;

constexpr LogHex8 HexFormat(std::uint8_t value) noexcept {
    return LogHex8{value};
}

constexpr LogHex8 HexFormat(std::int8_t value) noexcept {
    return LogHex8{static_cast<std::uint8_t>(value)};
}

constexpr LogHex16 HexFormat(std::uint16_t value) noexcept {
    return LogHex16{value};
}

constexpr LogHex16 HexFormat(std::int16_t value) noexcept {
    return LogHex16{static_cast<std::uint16_t>(value)};
}

constexpr LogHex32 HexFormat(std::uint32_t value) noexcept {
    return LogHex32{value};
}

constexpr LogHex32 HexFormat(std::int32_t value) noexcept {
    return LogHex32{static_cast<std::uint32_t>(value)};
}

constexpr LogHex64 HexFormat(std::uint64_t value) noexcept {
    return LogHex64{value};
}

constexpr LogHex64 HexFormat(std::int64_t value) noexcept {
    return LogHex64{static_cast<std::uint64_t>(value)};
}

}  // namespace log

}  // namespace ara

#endif /* _ARA_LOG_LOGGER_H_ */
