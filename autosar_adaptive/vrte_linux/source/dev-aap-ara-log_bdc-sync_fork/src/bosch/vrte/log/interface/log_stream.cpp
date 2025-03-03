//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file log_stream.cpp
/// @brief This file contains the DLT context abstraction for the logging API.
//==============================================================================

#include "ara/log/log_stream.h"

#include <memory>

#include "core/log_stream_impl.h"
#include "i_log_channel.h"

using bosch::vrte::log::ILogChannel;
using bosch::vrte::log::ILogStreamImpl;
using bosch::vrte::log::LogStreamImpl;

namespace ara {
namespace log {

LogStream::LogStream(LogLevel logLevel, Logger& logger) noexcept {
    (void)logLevel;
    (void)logger;
    // This is only keept around because other FCs still mock it and should never be executed.
    ara::core::Abort("This LogStream ctr should never be called!");
}

LogStream::LogStream(LogLevel logLevel, ILogChannel* logger) noexcept {
    // Note: In the following, the static_assert calls perform a compile-time assertion check to make sure that the
    // memory for a LogStreamImpl object has sufficient alignment and  memory space. In the case of a compile-time
    // assertion, alignment_ and/or impl_size_ must be adjusted. alignment_ must be set to the value returned by
    // alignof(LogStreamImpl). impl_size_ is determined in the same way.
    // Do not simply remove the assertions.
    static_assert(alignment_ == alignof(LogStreamImpl), "alignment is insufficient");
    static_assert(impl_size_ >= sizeof(LogStreamImpl),
                  "storage size is insufficient");  // TODO: make it == by adjusting impl_size_ as soon as no code
                                                    // changes are expected.
    impl_ = new (&impl_buf_) LogStreamImpl{logLevel, logger};
}

LogStream::~LogStream() {
    impl_->~ILogStreamImpl();
}

void LogStream::Flush() noexcept {
    impl_->Flush();
}

/* Support for extra types that transforms into native types */
LogStream& operator<<(LogStream& out, LogLevel value) noexcept {
    if (value >= LogLevel::kOff && value <= LogLevel::kVerbose) {
        return out << internal::GetLogLevelString(value);
    } else {
        return out << std::to_string(static_cast<int>(static_cast<typename std::underlying_type<LogLevel>::type>(value)));
    }
}

LogStream& LogStream::operator<<(bool value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(std::uint8_t value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(std::uint16_t value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(std::uint32_t value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(std::uint64_t value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(std::int8_t value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(std::int16_t value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(std::int32_t value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(std::int64_t value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(float value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(double value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const char* const value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const ara::core::StringView value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const ara::core::String& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(core::Span<const core::Byte> data) noexcept {
    *impl_ << data;
    return *this;
}

LogStream& LogStream::operator<<(const LogHex8& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const LogHex16& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const LogHex32& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const LogHex64& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const LogBin8& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const LogBin16& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const LogBin32& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::operator<<(const LogBin64& value) noexcept {
    *impl_ << value;
    return *this;
}

LogStream& LogStream::WithLocation(core::StringView file, int line) noexcept {
    // Format: <FileName>:<LineNum> <Payload>
    core::String out = core::String(file) + ":" + core::to_string(line);
    *impl_ << core::StringView(out);
    return *this;
}

void LogStream::putValue(bool value, const char* name, const char* /*ignore*/) noexcept {
    impl_->putValue(value, name, NULL);
}

void LogStream::putValue(std::uint8_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(std::uint16_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(std::uint32_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(std::uint64_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(std::int8_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(std::int16_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(std::int32_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(std::int64_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(float value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(double value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

void LogStream::putValue(const ara::core::StringView& value, const char* name, const char* /*ignore*/) noexcept {
    impl_->putValue(value, name, NULL);
}

void LogStream::putValue(const char* value, const char* name, const char* /*ignore*/) noexcept {
    impl_->putValue(value, name, NULL);
}

void LogStream::putValue(const ara::core::Span<const ara::core::Byte>& value, const char* name,
                         const char* /*ignore*/) noexcept {
    impl_->putValue(value, name, NULL);
}

}  // namespace log
}  // namespace ara
