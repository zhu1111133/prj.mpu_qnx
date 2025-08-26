//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// [2021-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LOGMESSAGE_MOCK_H
#define LOGMESSAGE_MOCK_H

#include <gmock/gmock.h>

#include "ara/log/common.h"
#include "core/log_message.h"
#include "dlt/dlt.h"

namespace bosch {
namespace vrte {
namespace log {

class LogMessageMock;

class LogMessageMockWrapper {
   public:
    LogMessageMockWrapper();
    virtual ~LogMessageMockWrapper();

    LogMessageMock& get();

   private:
};

class LogMessageMock {
   public:
    MOCK_METHOD2(UserLogMessageWriteStart, void(DltContext*, DltLogLevelType));
    MOCK_METHOD0(UserLogMessageWriteStart, void());
    MOCK_METHOD3(UserLogMessageGetLogMessage, bool(char**, size_t*, std::uint8_t*));
    MOCK_METHOD1(UserLogMessageWriteBool, void(bool));
    MOCK_METHOD2(UserLogMessageWriteBoolAttr, void(bool, const char*));
    MOCK_METHOD1(UserLogMessageWriteUint8, void(std::uint8_t));
    MOCK_METHOD3(UserLogMessageWriteUint8Attr, void(std::uint8_t, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteUint16, void(std::uint16_t));
    MOCK_METHOD3(UserLogMessageWriteUint16Attr, void(std::uint16_t, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteUint32, void(std::uint32_t));
    MOCK_METHOD3(UserLogMessageWriteUint32Attr, void(std::uint32_t, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteUint64, void(std::uint64_t));
    MOCK_METHOD3(UserLogMessageWriteUint64Attr, void(std::uint64_t, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteInt8, void(std::int8_t));
    MOCK_METHOD3(UserLogMessageWriteInt8Attr, void(std::int8_t, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteInt16, void(std::int16_t));
    MOCK_METHOD3(UserLogMessageWriteInt16Attr, void(std::int16_t, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteInt32, void(std::int32_t));
    MOCK_METHOD3(UserLogMessageWriteInt32Attr, void(std::int32_t, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteInt64, void(std::int64_t));
    MOCK_METHOD3(UserLogMessageWriteInt64Attr, void(std::int64_t, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteFloat32, void(float));
    MOCK_METHOD3(UserLogMessageWriteFloat32Attr, void(float, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteFloat64, void(double));
    MOCK_METHOD3(UserLogMessageWriteFloat64Attr, void(double, const char*, const char*));
    MOCK_METHOD1(UserLogMessageWriteUtf8String, void(const char* const));
    MOCK_METHOD2(UserLogMessageWriteUtf8String, void(const char* const, std::uint16_t));
    MOCK_METHOD2(UserLogMessageWriteUtf8StringAttr, void(const char* const, const char*));
    MOCK_METHOD2(UserLogMessageWriteRawFormatted, void(const ara::core::Byte*, std::size_t));
    MOCK_METHOD3(UserLogMessageWriteRawFormattedAttr, void(const ara::core::Byte*, std::size_t, const char*));
    MOCK_METHOD1(UserLogMessageWriteUint8FormattedHex8, void(const std::uint8_t&));
    MOCK_METHOD1(UserLogMessageWriteUint16FormattedHex16, void(const std::uint16_t&));
    MOCK_METHOD1(UserLogMessageWriteUint32FormattedHex32, void(const std::uint32_t&));
    MOCK_METHOD1(UserLogMessageWriteUint64FormattedHex64, void(const std::uint64_t&));
    MOCK_METHOD1(UserLogMessageWriteUint8FormattedBin8, void(const std::uint8_t&));
    MOCK_METHOD1(UserLogMessageWriteUint16FormattedBin16, void(const std::uint16_t&));
    MOCK_METHOD0(isActive, bool());
    MOCK_CONST_METHOD0(getLogBufferLength, std::uint16_t());
    MOCK_CONST_METHOD0(getCurrentMsgBufferSize, size_t());
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // LOGMESSAGE_MOCK_H
