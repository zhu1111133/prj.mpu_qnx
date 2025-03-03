//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2020-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file     log_stream_impl.cpp
/// @brief    LogStreamImpl class
//=============================================================================

#include "core/log_stream_impl.h"

#include <sstream>

#include "ara/log/log_stream.h"
#include "bosch/vrte/log/ILogStream.h"
#include "bosch/vrte/log/ILogger.h"
#include "core/log_manager.h"
#include "core/log_message.h"
#include "i_log_channel.h"

namespace bosch {
namespace vrte {
namespace log {

void LogStreamImpl::dispatchMsg() {
    bool ret = false;
    char* buf;
    size_t buf_size;
    std::uint8_t args_num;

    if (message_.getLogBufferLength() > 0U) {
        ret = message_.UserLogMessageGetLogMessage(&buf, &buf_size, &args_num);
    }
    if (ret) {
        auto& lm = bosch::vrte::log::GetLogManager();
        lm.EnqueueLogMessage(logger_, static_cast<DltLogLevelType>(log_level_), buf, buf_size, args_num);
    }
}

LogStreamImpl::~LogStreamImpl() {
    dispatchMsg();
}

LogStreamImpl::LogStreamImpl(ara::log::LogLevel logLevel, ILogChannel* logger)
    : ILogStreamImpl(), logger_{logger}, message_{this}, log_level_{logLevel} {
    message_.UserLogMessageWriteStart(static_cast<DltContext*>(logger_->GetContext()),
                                      static_cast<DltLogLevelType>(logLevel));
}

void LogStreamImpl::Flush() {
    dispatchMsg();

    // Reinitialize the existing message buffer
    message_.UserLogMessageWriteStart();
}

bool LogStreamImpl::isActive() {
    return logger_->IsEnabled(log_level_);
}

bool LogStreamImpl::isMsgBufferEmpty() {
    return message_.getCurrentMsgBufferSize() == 0U;
}

void LogStreamImpl::operator<<(bool value) {
    message_.UserLogMessageWriteBool(value);
}

void LogStreamImpl::operator<<(std::uint8_t value) {
    message_.UserLogMessageWriteUint8(value);
}

void LogStreamImpl::operator<<(std::uint16_t value) {
    message_.UserLogMessageWriteUint16(value);
}

void LogStreamImpl::operator<<(std::uint32_t value) {
    message_.UserLogMessageWriteUint32(value);
}

void LogStreamImpl::operator<<(std::uint64_t value) {
    message_.UserLogMessageWriteUint64(value);
}

void LogStreamImpl::operator<<(std::int8_t value) {
    message_.UserLogMessageWriteInt8(value);
}

void LogStreamImpl::operator<<(std::int16_t value) {
    message_.UserLogMessageWriteInt16(value);
}

void LogStreamImpl::operator<<(std::int32_t value) {
    message_.UserLogMessageWriteInt32(value);
}

void LogStreamImpl::operator<<(std::int64_t value) {
    message_.UserLogMessageWriteInt64(value);
}

void LogStreamImpl::operator<<(float value) {
    message_.UserLogMessageWriteFloat32(value);
}

void LogStreamImpl::operator<<(double value) {
    message_.UserLogMessageWriteFloat64(value);
}

void LogStreamImpl::operator<<(const char* const value) {
    if (value == nullptr) {
        return;
    }
    message_.UserLogMessageWriteUtf8String(value);
}

void LogStreamImpl::operator<<(const ara::core::StringView value) {
    std::uint16_t value_len{};
    if (std::numeric_limits<std::uint16_t>::max() <= value.length()) {
        value_len = std::numeric_limits<std::uint16_t>::max() - 1U;
    } else {
        value_len = static_cast<std::uint16_t>(value.length());
    }
    message_.UserLogMessageWriteUtf8String(value.data(), value_len);
}


void LogStreamImpl::operator<<(const ara::core::String& value) {
    message_.UserLogMessageWriteUtf8String(value.data());
}

void LogStreamImpl::operator<<(ara::log::LogHex8 value) {
    message_.UserLogMessageWriteUint8FormattedHex8(value.value);
}

void LogStreamImpl::operator<<(ara::log::LogHex16 value) {
    message_.UserLogMessageWriteUint16FormattedHex16(value.value);
}

void LogStreamImpl::operator<<(ara::log::LogHex32 value) {
    message_.UserLogMessageWriteUint32FormattedHex32(value.value);
}

void LogStreamImpl::operator<<(ara::log::LogHex64 value) {
    message_.UserLogMessageWriteUint64FormattedHex64(value.value);
}

void LogStreamImpl::operator<<(ara::log::LogBin8 value) {
    message_.UserLogMessageWriteUint8FormattedBin8(value.value);
}

void LogStreamImpl::operator<<(ara::log::LogBin16 value) {
    message_.UserLogMessageWriteUint16FormattedBin16(value.value);
}

void LogStreamImpl::operator<<(ara::log::LogBin32 value) {
    /* Currently the COVESA DLT implementation does not natively support binary format > 16 bits,
     * so we split it up into multiple parts as a workaround.
     */
    message_.UserLogMessageWriteUint16FormattedBin16(
        ara::log::LogBin16{static_cast<std::uint16_t>((value.value >> 16U) & 0x0000FFFFU)}.value);
    message_.UserLogMessageWriteUint16FormattedBin16(
        ara::log::LogBin16{static_cast<std::uint16_t>(value.value & 0x0000FFFFU)}.value);
}

void LogStreamImpl::operator<<(ara::log::LogBin64 value) {
    /* Currently the COVESA DLT implementation does not natively support binary format > 16 bits,
     * so we split it up into multiple parts as a workaround.
     */
    message_.UserLogMessageWriteUint16FormattedBin16(
        ara::log::LogBin16{static_cast<std::uint16_t>((value.value >> 48U) & 0x000000000000FFFFU)}.value);
    message_.UserLogMessageWriteUint16FormattedBin16(
        ara::log::LogBin16{static_cast<std::uint16_t>((value.value >> 32U) & 0x000000000000FFFFU)}.value);
    message_.UserLogMessageWriteUint16FormattedBin16(
        ara::log::LogBin16{static_cast<std::uint16_t>((value.value >> 16U) & 0x000000000000FFFFU)}.value);
    message_.UserLogMessageWriteUint16FormattedBin16(
        ara::log::LogBin16{static_cast<std::uint16_t>(value.value & 0x000000000000FFFFU)}.value);
}

void LogStreamImpl::operator<<(ara::core::Span<const ara::core::Byte> data) {
    message_.UserLogMessageWriteRawFormatted(data.data(), data.size());
}

void LogStreamImpl::putValue(bool value, const char* name, const char* /*ignore*/) {
    message_.UserLogMessageWriteBoolAttr(value, name);
}

void LogStreamImpl::putValue(std::uint8_t value, const char* name, const char* unit) {
    message_.UserLogMessageWriteUint8Attr(value, name, unit);
}

void LogStreamImpl::putValue(std::uint16_t value, const char* name, const char* unit) {
    message_.UserLogMessageWriteUint16Attr(value, name, unit);
}

void LogStreamImpl::putValue(std::uint32_t value, const char* name, const char* unit) {
    message_.UserLogMessageWriteUint32Attr(value, name, unit);
}

void LogStreamImpl::putValue(std::uint64_t value, const char* name, const char* unit) {
    message_.UserLogMessageWriteUint64Attr(value, name, unit);
}

void LogStreamImpl::putValue(std::int8_t value, const char* name, const char* unit) {
    message_.UserLogMessageWriteInt8Attr(value, name, unit);
}

void LogStreamImpl::putValue(std::int16_t value, const char* name, const char* unit) {
    message_.UserLogMessageWriteInt16Attr(value, name, unit);
}

void LogStreamImpl::putValue(std::int32_t value, const char* name, const char* unit) {
    message_.UserLogMessageWriteInt32Attr(value, name, unit);
}

void LogStreamImpl::putValue(std::int64_t value, const char* name, const char* unit) {
    message_.UserLogMessageWriteInt64Attr(value, name, unit);
}

void LogStreamImpl::putValue(float value, const char* name, const char* unit) {
    message_.UserLogMessageWriteFloat32Attr(value, name, unit);
}

void LogStreamImpl::putValue(double value, const char* name, const char* unit) {
    message_.UserLogMessageWriteFloat64Attr(value, name, unit);
}

void LogStreamImpl::putValue(ara::core::StringView value, const char* name, const char* /*ignore*/) {
    message_.UserLogMessageWriteUtf8StringAttr(value.data(), name);
}

void LogStreamImpl::putValue(const char* value, const char* name, const char* /*ignore*/) {
    message_.UserLogMessageWriteUtf8StringAttr(value, name);
}

void LogStreamImpl::putValue(ara::core::Span<const ara::core::Byte> value, const char* name,
                             const char* /*ignore*/) {
    message_.UserLogMessageWriteRawFormattedAttr(value.data(), value.size(), name);
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
