
//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// The include guard must be in sync with LogStreamStub.h that is part of official ara::log mocks.
// Since we are only replacing the LogStream implementation but still the mocks from ara::log package
// for everything else.
#ifndef ARA_LOG_MOCK_LOGSTREAMSTUB_H_INCLUDED
#define ARA_LOG_MOCK_LOGSTREAMSTUB_H_INCLUDED

#include <ara/log/log_stream.h>
#include <bosch/vrte/log/ILogStream.h>

/// @file This file is a replacement for the ara::log LogStream stub, which does not ignore the log messages
/// but instead prints them to std::cout. Log messages can then be checked in tests using the LogCheck class.
namespace ara
{
namespace log
{

namespace
{
void printLogLevel(LogLevel logLevel)
{
    switch (logLevel)
    {
        case LogLevel::kDebug:
            std::cout << "DEBUG:   ";
            break;
        case LogLevel::kError:
            std::cout << "ERROR:   ";
            break;
        case LogLevel::kFatal:
            std::cout << "FATAL:   ";
            break;
        case LogLevel::kInfo:
            std::cout << "INFO:    ";
            break;
        case LogLevel::kOff:
            std::cout << "OFF:     ";
            break;
        case LogLevel::kVerbose:
            std::cout << "VERBOSE: ";
            break;
        case LogLevel::kWarn:
            std::cout << "WARN:    ";
            break;
        default:
            std::cout << "UNKNOWN:  ";
    }
}
}  // namespace

LogStream::LogStream(LogLevel logLevel, bosch::vrte::log::ILogChannel* /*logger*/) noexcept
{
    logLocalData_ = nullptr;
    printLogLevel(logLevel);
}

LogStream::LogStream(LogLevel logLevel, ara::log::Logger& /*logger*/) noexcept
{
    logLocalData_ = nullptr;
    printLogLevel(logLevel);
}

LogStream::~LogStream()
{
    std::cout << std::endl;
}

LogStream::LogStream(LogStream&&)
{
}

LogStream& LogStream::WithLocation(core::StringView /*file*/, int /*line*/) noexcept
{
    return *this;
}

void LogStream::Flush() noexcept
{
    std::cout << std::endl;
}

LogStream& LogStream::operator<<(bool val) noexcept
{
    std::cout << " " << val;
    return *this;
}
LogStream& LogStream::operator<<(std::uint8_t val) noexcept
{
    std::cout << " " << val;
    return *this;
}
LogStream& LogStream::operator<<(std::uint16_t value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(std::uint32_t val) noexcept
{
    std::cout << " " << val;
    return *this;
}
LogStream& LogStream::operator<<(std::uint64_t value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(std::int8_t value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(std::int16_t value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(std::int32_t value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(std::int64_t value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(float value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(double value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(const char* const value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(const LogHex8& /*value*/) noexcept
{
    return *this;
}
LogStream& LogStream::operator<<(const LogHex16& /*value*/) noexcept
{
    return *this;
}
LogStream& LogStream::operator<<(const LogHex32& /*value*/) noexcept
{
    return *this;
}
LogStream& LogStream::operator<<(const LogHex64& /*value*/) noexcept
{
    return *this;
}
LogStream& LogStream::operator<<(const LogBin8& /*value*/) noexcept
{
    return *this;
}
LogStream& LogStream::operator<<(const LogBin16& /*value*/) noexcept
{
    return *this;
}
LogStream& LogStream::operator<<(const LogBin32& /*value*/) noexcept
{
    return *this;
}
LogStream& LogStream::operator<<(const LogBin64& /*value*/) noexcept
{
    return *this;
}
LogStream& LogStream::operator<<(const ara::core::StringView value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(const ara::core::String& value) noexcept
{
    std::cout << " " << value;
    return *this;
}
LogStream& LogStream::operator<<(ara::core::Span<const ara::core::Byte> /*value*/) noexcept
{
    return *this;
}
LogStream& operator<<(LogStream& out, LogLevel /*value*/) noexcept
{
    return out;
}

void LogStream::putValue(bool /*value*/, const char* /*name*/, const char* /*ignore*/) noexcept
{
}
void LogStream::putValue(std::uint8_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(std::uint16_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(std::uint32_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(std::uint64_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(std::int8_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(std::int16_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(std::int32_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(std::int64_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(float /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(double /*value*/, const char* /*name*/, const char* /*unit*/) noexcept
{
}
void LogStream::putValue(const ara::core::StringView& /*value*/, const char* /*name*/, const char* /*ignore*/) noexcept
{
}
void LogStream::putValue(const char* /*value*/, const char* /*name*/, const char* /*ignore*/) noexcept
{
}
void LogStream::putValue(const ara::core::Span<const ara::core::Byte>& /*value*/, const char* /*name*/,
                         const char* /*ignore*/) noexcept
{
}

}  // namespace log
}  // namespace ara

#endif  // ARA_LOG_MOCK_LOGSTREAMSTUB_H_INCLUDED
