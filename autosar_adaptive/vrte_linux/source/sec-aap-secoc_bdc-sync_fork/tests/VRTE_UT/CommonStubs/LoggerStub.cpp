//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "ara/core/string_view.h"
#include "ara/log/common.h"
#include "ara/log/logger.h"

namespace ara
{
namespace log
{

LogStream::LogStream(LogLevel logLevel, Logger& logger) noexcept
{
}

LogStream::~LogStream()
{
}

LogStream& LogStream::operator<<(char const* value) noexcept
{
    std::cout << value;
    return *this;
}

Logger& CreateLogger(ara::core::StringView ctxId,
                     ara::core::StringView ctxDescription,
                     LogLevel ctxDefLogLevel) noexcept
{
    static Logger logger{ctxId, ctxDescription, ctxDefLogLevel};
    return logger;
}

Logger::Logger(const ara::core::StringView& ctxId,
               const ara::core::StringView& ctxDescription,
               LogLevel ctxDefLogLevel)
{
}

bool Logger::IsEnabled(LogLevel logLevel) const noexcept
{
    return true;
}

void* Logger::GetContext()
{
    return nullptr;
}

std::string Logger::GetId() const noexcept
{
    return "";
}

LogStream Logger::LogFatal() noexcept
{
    std::cout << "[LogFatal] ";
    return LogStream{LogLevel::kFatal, *this};
}

LogStream Logger::LogError() noexcept
{
    std::cout << "[LogError] ";
    return LogStream{LogLevel::kError, *this};
}

LogStream Logger::LogWarn() noexcept
{
    std::cout << "[LogWarn] ";
    return LogStream{LogLevel::kWarn, *this};
}

LogStream Logger::LogInfo() noexcept
{
    std::cout << "[LogInfo] ";
    return LogStream{LogLevel::kInfo, *this};
}

LogStream Logger::LogDebug() noexcept
{
    std::cout << "[LogDebug] ";
    return LogStream{LogLevel::kDebug, *this};
}

LogStream Logger::LogVerbose() noexcept
{
    std::cout << "[LogVerbose] ";
    // LogStream stream{LogLevel::kFatal, *this};
    return LogStream{LogLevel::kVerbose, *this};
}

} // namespace log
} // namespace ara
