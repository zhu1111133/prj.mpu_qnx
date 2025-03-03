//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// [2021-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "LogMessageMock.h"

#include "dlt/dlt_types.h"

using namespace ara::log;

namespace bosch {
namespace vrte {
namespace log {

namespace {
LogMessageMock* g_mock_log_message = nullptr;
}

LogMessageMockWrapper::LogMessageMockWrapper() {
    g_mock_log_message = new LogMessageMock();
}

LogMessageMockWrapper::~LogMessageMockWrapper() {
    ::testing::Mock::VerifyAndClearExpectations(g_mock_log_message);
    delete g_mock_log_message;
    g_mock_log_message = nullptr;
}

LogMessageMock& LogMessageMockWrapper::get() {
    return *g_mock_log_message;
}

LogMessage::LogMessage(ILogStreamImpl* /*logstream*/) {
}

void LogMessage::UserLogMessageWriteStart(DltContext* handle, DltLogLevelType logLevel) {
    g_mock_log_message->UserLogMessageWriteStart(handle, logLevel);
}

void LogMessage::UserLogMessageWriteStart() {
    g_mock_log_message->UserLogMessageWriteStart();
}

bool LogMessage::UserLogMessageGetLogMessage(char** buf, size_t* bufSize, std::uint8_t* argsNum) {
    return g_mock_log_message->UserLogMessageGetLogMessage(buf, bufSize, argsNum);
}

void LogMessage::UserLogMessageWriteBool(bool value) {
    g_mock_log_message->UserLogMessageWriteBool(value);
}

void LogMessage::UserLogMessageWriteBoolAttr(bool value, const char* name) {
    g_mock_log_message->UserLogMessageWriteBoolAttr(value, name);
}

void LogMessage::UserLogMessageWriteUint8(std::uint8_t value) {
    g_mock_log_message->UserLogMessageWriteUint8(value);
}

void LogMessage::UserLogMessageWriteUint8Attr(std::uint8_t value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteUint8Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteUint16(std::uint16_t value) {
    g_mock_log_message->UserLogMessageWriteUint16(value);
}

void LogMessage::UserLogMessageWriteUint16Attr(std::uint16_t value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteUint16Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteUint32(std::uint32_t value) {
    g_mock_log_message->UserLogMessageWriteUint32(value);
}

void LogMessage::UserLogMessageWriteUint32Attr(std::uint32_t value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteUint32Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteUint64(std::uint64_t value) {
    g_mock_log_message->UserLogMessageWriteUint64(value);
}

void LogMessage::UserLogMessageWriteUint64Attr(std::uint64_t value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteUint64Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteInt8(std::int8_t value) {
    g_mock_log_message->UserLogMessageWriteInt8(value);
}

void LogMessage::UserLogMessageWriteInt8Attr(std::int8_t value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteInt8Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteInt16(std::int16_t value) {
    g_mock_log_message->UserLogMessageWriteInt16(value);
}

void LogMessage::UserLogMessageWriteInt16Attr(std::int16_t value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteInt16Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteInt32(std::int32_t value) {
    g_mock_log_message->UserLogMessageWriteInt32(value);
}

void LogMessage::UserLogMessageWriteInt32Attr(std::int32_t value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteInt32Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteInt64(std::int64_t value) {
    g_mock_log_message->UserLogMessageWriteInt64(value);
}

void LogMessage::UserLogMessageWriteInt64Attr(std::int64_t value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteInt64Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteFloat32(float value) {
    g_mock_log_message->UserLogMessageWriteFloat32(value);
}

void LogMessage::UserLogMessageWriteFloat32Attr(float value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteFloat32Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteFloat64(double value) {
    g_mock_log_message->UserLogMessageWriteFloat64(value);
}

void LogMessage::UserLogMessageWriteFloat64Attr(double value, const char* name, const char* unit) {
    g_mock_log_message->UserLogMessageWriteFloat64Attr(value, name, unit);
}

void LogMessage::UserLogMessageWriteUtf8String(const char* const value) {
    g_mock_log_message->UserLogMessageWriteUtf8String(value);
}

void LogMessage::UserLogMessageWriteUtf8String(const char* const value, std::uint16_t value_len) {
    g_mock_log_message->UserLogMessageWriteUtf8String(value, value_len);
}

void LogMessage::UserLogMessageWriteUtf8StringAttr(const char* const value, const char* name) {
    g_mock_log_message->UserLogMessageWriteUtf8StringAttr(value, name);
}

void LogMessage::UserLogMessageWriteRawFormatted(const ara::core::Byte* value, std::size_t size) {
    g_mock_log_message->UserLogMessageWriteRawFormatted(value, size);
}

void LogMessage::UserLogMessageWriteRawFormattedAttr(const ara::core::Byte* value, std::size_t size, const char* name) {
    g_mock_log_message->UserLogMessageWriteRawFormattedAttr(value, size, name);
}

void LogMessage::UserLogMessageWriteUint8FormattedHex8(std::uint8_t value) {
    g_mock_log_message->UserLogMessageWriteUint8FormattedHex8(value);
}

void LogMessage::UserLogMessageWriteUint16FormattedHex16(std::uint16_t value) {
    g_mock_log_message->UserLogMessageWriteUint16FormattedHex16(value);
}

void LogMessage::UserLogMessageWriteUint32FormattedHex32(std::uint32_t value) {
    g_mock_log_message->UserLogMessageWriteUint32FormattedHex32(value);
}

void LogMessage::UserLogMessageWriteUint64FormattedHex64(std::uint64_t value) {
    g_mock_log_message->UserLogMessageWriteUint64FormattedHex64(value);
}

void LogMessage::UserLogMessageWriteUint8FormattedBin8(std::uint8_t value) {
    g_mock_log_message->UserLogMessageWriteUint8FormattedBin8(value);
}

void LogMessage::UserLogMessageWriteUint16FormattedBin16(std::uint16_t value) {
    g_mock_log_message->UserLogMessageWriteUint16FormattedBin16(value);
}

std::uint16_t LogMessage::getLogBufferLength() const {
    return g_mock_log_message->getLogBufferLength();
}

size_t LogMessage::getCurrentMsgBufferSize() const {
    return g_mock_log_message->getCurrentMsgBufferSize();
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
