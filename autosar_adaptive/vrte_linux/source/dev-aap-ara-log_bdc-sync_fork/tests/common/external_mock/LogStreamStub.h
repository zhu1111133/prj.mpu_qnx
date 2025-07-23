
//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef ARA_LOG_MOCK_LOGSTREAMSTUB_H_INCLUDED
#define ARA_LOG_MOCK_LOGSTREAMSTUB_H_INCLUDED

#include <ara/log/log_stream.h>
#include <bosch/vrte/log/ILogStream.h>

namespace ara {
namespace log {

LogStream::LogStream(LogLevel /*logLevel*/, bosch::vrte::log::ILogChannel* /*logger*/) noexcept {
    logLocalData_ = nullptr;
}

LogStream::LogStream(LogLevel /*logLevel*/, ara::log::Logger& /*logger*/) noexcept {
    logLocalData_ = nullptr;
}

LogStream::~LogStream() {
}

LogStream::LogStream(LogStream&&) {
}

void LogStream::Flush() noexcept {
}

LogStream& LogStream::operator<<(bool /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(std::uint8_t /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(std::uint16_t /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(std::uint32_t /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(std::uint64_t /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(std::int8_t /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(std::int16_t /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(std::int32_t /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(std::int64_t /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(float /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(double /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const char* const /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const LogHex8& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const LogHex16& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const LogHex32& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const LogHex64& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const LogBin8& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const LogBin16& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const LogBin32& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const LogBin64& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const ara::core::StringView /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(const ara::core::String& /*value*/) noexcept {
    return *this;
}
LogStream& LogStream::operator<<(ara::core::Span<const ara::core::Byte> /*value*/) noexcept {
    return *this;
}
LogStream& operator<<(LogStream& out, LogLevel /*value*/) noexcept {
    return out;
}

void LogStream::putValue(bool /*value*/, const char* /*name*/, const char* /*ignore*/) noexcept {
}
void LogStream::putValue(std::uint8_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(std::uint16_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(std::uint32_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(std::uint64_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(std::int8_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(std::int16_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(std::int32_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(std::int64_t /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(float /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(double /*value*/, const char* /*name*/, const char* /*unit*/) noexcept {
}
void LogStream::putValue(const ara::core::StringView& /*value*/, const char* /*name*/,
                         const char* /*ignore*/) noexcept {
}
void LogStream::putValue(const char* /*value*/, const char* /*name*/, const char* /*ignore*/) noexcept {
}
void LogStream::putValue(const ara::core::Span<const ara::core::Byte>& /*value*/, const char* /*name*/,
                         const char* /*ignore*/) noexcept {
}

}  // namespace log
}  // namespace ara

#endif  // ARA_LOG_MOCK_LOGSTREAMSTUB_H_INCLUDED
