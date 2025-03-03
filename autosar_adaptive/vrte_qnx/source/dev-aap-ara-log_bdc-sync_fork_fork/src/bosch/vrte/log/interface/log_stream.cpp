//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

/// @file log_stream.cpp
/// @brief This file contains the DLT context abstraction for the logging API.
//==============================================================================

#include "ara/log/log_stream.h"

#include <memory>

#include "core/log_stream_impl.h"
#include "core/pool_allocator.h"
#include "core/utility.h"
#include "i_log_channel.h"

using bosch::vrte::log::ILogChannel;
using bosch::vrte::log::ILogStreamImpl;
using bosch::vrte::log::LogStreamImpl;

namespace ara {
namespace log {

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION The end of this function cannot not be reached by tests when Abort() is called.
#    pragma CTC SKIP
#endif
LogStream::LogStream(LogLevel logLevel, Logger& logger) noexcept {
    (void)logLevel;
    (void)logger;
    // This ctor should never be called, and will be deprecated as part of AZB #64490
    ara::core::Abort("[ARA::LOG][LIB] This LogStream constructor should never be called!");
}
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif

/// @note: In the following method, the static_assert calls perform a compile-time assertion check to make sure that the
/// memory for a LogStreamImpl object has sufficient alignment and memory space. In the case of a compile-time
/// assertion, alignment_ and/or impl_size_ must be adjusted. alignment_ must be set to the value returned by
/// alignof(LogStreamImpl). impl_size_ is determined in the same way.
/// !!! Do not simply remove the assertions !!!
LogStream::LogStream(LogLevel logLevel, ILogChannel* logger) noexcept {
    static_assert(alignment_ == alignof(LogStreamImpl), "alignment is insufficient");
    /// @todo: make it == by adjusting impl_size_ as soon as no code-changes are expected.
    static_assert(impl_size_ >= sizeof(LogStreamImpl), "storage size is insufficient");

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
        return out << internal::GetLogLevelString(value);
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

/// @traceid{SWS_LOG_00124}
LogStream& operator<<(LogStream& out, const core::ErrorCode& ec) noexcept {
    // Frame the ErrorCode message as mentioned in SWS_LOG_00124, Chapt. 8.3.1
    ara::log::internal::StringType error_str = ara::log::internal::StringType("ErrorDomain: ") + ec.Domain().Name();
    error_str += ", ErrorCode: " + ara::log::internal::to_string(ec.Value());
    error_str += ", ErrorMessage: " + ara::log::internal::StringType{ec.Message().data()};

    return (out << error_str.data());
}

/// @traceid{SWS_LOG_00129}
/// Format specified by AUTOSAR - <FileName>:<LineNumber> <Payload>
/// Check if the message buffer is empty i.e no payload has been logged, so the <File:Line> data always appears at the
/// beginning of the log message. If some payload has already been logged, this API should have NO effect.
LogStream& LogStream::WithLocation(core::StringView file, int line) noexcept {
    if(impl_->isMsgBufferEmpty()) {
        ara::log::internal::StringType out =
            ara::log::internal::StringType(file) + ":" + ara::log::internal::to_string(line);
        *impl_ << core::StringView(out);
    }
    return *this;
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(bool value, const char* name, const char* /*ignore*/) noexcept {
    impl_->putValue(value, name, nullptr);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(std::uint8_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(std::uint16_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(std::uint32_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(std::uint64_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(std::int8_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(std::int16_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(std::int32_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(std::int64_t value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(float value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(double value, const char* name, const char* unit) noexcept {
    impl_->putValue(value, name, unit);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(const ara::core::StringView& value, const char* name, const char* /*ignore*/) noexcept {
    impl_->putValue(value, name, nullptr);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(const char* value, const char* name, const char* /*ignore*/) noexcept {
    impl_->putValue(value, name, nullptr);
}

// coverity[autosar_cpp14_a0_1_3_violation] This function is not used internally by this module but called when a public API is invoked by users of this module.
void LogStream::putValue(const ara::core::Span<const ara::core::Byte>& value, const char* name,
                         const char* /*ignore*/) noexcept {
    impl_->putValue(value, name, nullptr);
}

}  // namespace log
}  // namespace ara
