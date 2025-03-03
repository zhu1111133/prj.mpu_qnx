//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include <ara/log/log_stream.h>
#undef private

#include <ara/core/core_error_domain.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string_view.h>
#include <ara/log/logger.h>

#include "LogMessageMock.h"
#include "interface/mocks/i_logger_mock.h"
#include "mocks/i_log_channel_mock.h"

using namespace bosch::vrte::log;
using namespace ara::log;

#include <ara/core/instance_specifier.h>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Return;
using ::testing::StrEq;

LogStream::LogStream(LogStream&&) {
}  // see comment about "The big five." in ara/log/log_stream.h

/// @brief LogStream Test
///
/// @defgroup logstream_UT LogStream Unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogStream Unit Test
///     :id: TS_UNIT_LOGSTREAM_AR2011
///     :status: accepted
///     :tests: SWS_LOG_00040, SWS_LOG_00041, SWS_LOG_00042, SWS_LOG_00043, SWS_LOG_00044, SWS_LOG_00045,
///      SWS_LOG_00046, SWS_LOG_00047, SWS_LOG_00048, SWS_LOG_00049, SWS_LOG_00050, SWS_LOG_00051,
///      SWS_LOG_00062, SWS_LOG_00053, SWS_LOG_00054, SWS_LOG_00055, SWS_LOG_00056, SWS_LOG_00057,
///      SWS_LOG_00058, SWS_LOG_00059, SWS_LOG_00060, SWS_LOG_00063, SWS_LOG_00124, SWS_LOG_00125,
///      SWS_LOG_00126, SWS_LOG_00128, SWS_LOG_00129, SWS_LOG_00203
///     :satisfied_by: UT_TESTFILE_logstream_ar2011
///
///     **Test Scope**
///
///     | Verify the behavior of LogStream. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Google test with interfaces for class LogStream.
///
///     **Expected Result**
///
///     | Zero failed tests.
///
/// @endverbatim

class LogStreamTest_UT : public ::testing::Test {
   public:
    template <typename T_OUT, typename T_IN>
    T_OUT static_cast_extend(T_IN value) const {
        if (std::is_same<T_OUT, T_IN>::value)
            return value;
        else
            return static_cast<T_OUT>(value);
    }
    LogMessageMockWrapper logmessage_;
};

/// @addtogroup logstream_UT LogStream Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for DltNativeTypes_bool
///      :file: data/logstream_ar2011_UT.xml
///      :suite: LogStreamTest_UT
///      :case: DltNativeTypes_bool
///      :id: LOGSTREAMTEST_DltNativeTypes_BOOL
///
///      **Expected Result:**
///
///      | Verify that the LogStream insertion operator << is invoked for
///      | ara::core::StringView, char *const,
///      | built-in operators for natively supported types and conversion types.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00040}
 * @traceid{SWS_LOG_00041}
 * @traceid{SWS_LOG_00042}
 * @traceid{SWS_LOG_00043}
 * @traceid{SWS_LOG_00044}
 * @traceid{SWS_LOG_00045}
 * @traceid{SWS_LOG_00046}
 * @traceid{SWS_LOG_00047}
 * @traceid{SWS_LOG_00048}
 * @traceid{SWS_LOG_00049}
 * @traceid{SWS_LOG_00050}
 * @traceid{SWS_LOG_00051}
 * @traceid{SWS_LOG_00062}
 * @traceid{SWS_LOG_00053}
 * @traceid{SWS_LOG_00054}
 * @traceid{SWS_LOG_00055}
 * @traceid{SWS_LOG_00056}
 * @traceid{SWS_LOG_00057}
 * @traceid{SWS_LOG_00058}
 * @traceid{SWS_LOG_00059}
 * @traceid{SWS_LOG_00060}
 */

TEST_F(LogStreamTest_UT, DltNativeTypes_bool) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteBool(true));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteBool(false));
    ls << true << false;

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    ls.Flush();
}

TEST_F(LogStreamTest_UT, DltNativeTypes_uint) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(4);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(5).WillRepeatedly(Return(0));

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8(0));
    ls << static_cast<std::uint8_t>(0);
    ls.Flush();

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16(1));
    ls << static_cast<std::uint16_t>(1);
    ls.Flush();

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint32(2));
    ls << static_cast<std::uint32_t>(2);
    ls.Flush();

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64(3));
    ls << static_cast<std::uint64_t>(3);
    ls.Flush();
}

TEST_F(LogStreamTest_UT, DltNativeTypes_int) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(6);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(7).WillRepeatedly(Return(0));

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt8(-4));
    ls << static_cast<std::int8_t>(-4);
    ls.Flush();

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt16(-5));
    ls << static_cast<std::int16_t>(-5);
    ls.Flush();

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32(-6));
    ls << static_cast_extend<std::int32_t>(-6);
    ls.Flush();

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64(-7));
    ls << static_cast<std::int64_t>(-7);
    ls.Flush();

    // long long
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64(-14LL));
    ls << -14LL;
    ls.Flush();

    // unsigned long long
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64(-14ULL));
    ls << -14ULL;
    ls.Flush();
}

TEST_F(LogStreamTest_UT, DltNativeTypes_float) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(2);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(3).WillRepeatedly(Return(0));

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32(0.0f));
    ls << 0.0f;
    ls.Flush();

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64(1.1));
    ls << 1.1;
    ls.Flush();
}

TEST_F(LogStreamTest_UT, DltNativeTypes_string) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(4);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(5).WillRepeatedly(Return(0));

    // char string
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("some chars")));
    ls << "some chars";
    ls.Flush();

    // string
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("some string")));
    ls << std::string{"some string"};
    ls.Flush();

    // ara::core::StringView
    const ara::core::StringView strView = "some stringview";
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(strView.data())));
    ls << strView;
    ls.Flush();

    // ara::core::String
    const ara::core::String str = "some string";
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(str.c_str())));
    ls << str;
    ls.Flush();
}

TEST_F(LogStreamTest_UT, DltNativeTypes_hex) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(4);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(5).WillRepeatedly(Return(0));

    // LogHex8
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8FormattedHex8(8));
    ls << LogHex8{8};
    ls.Flush();

    // LogHex16
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16FormattedHex16(9));
    ls << LogHex16{9};
    ls.Flush();

    // LogHex32
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint32FormattedHex32(10));
    ls << LogHex32{10};
    ls.Flush();

    // LogHex64
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64FormattedHex64(11));
    ls << LogHex64{11};
    ls.Flush();
}

TEST_F(LogStreamTest_UT, DltNativeTypes_bin) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(4);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(5).WillRepeatedly(Return(0));

    // LogBin8
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8FormattedBin8(12));
    ls << LogBin8{12};
    ls.Flush();

    // LogBin16
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16FormattedBin16(13));
    ls << LogBin16{13};
    ls.Flush();

    // LogBin32
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16FormattedBin16(0b0111111011011110));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16FormattedBin16(0b0001010011010111));
    ls << LogBin32{2128483543};
    ls.Flush();

    // LogBin64
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16FormattedBin16(0b0111111010100111));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16FormattedBin16(0b0110001100000101));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16FormattedBin16(0b1110011010011110));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16FormattedBin16(0b1101100101011100));
    ls << LogBin64{9126372046884755804U};
    ls.Flush();
}

TEST_F(LogStreamTest_UT, createAllLogLevels) {
    std::vector<LogLevel> all_log_levels;
    all_log_levels.push_back(LogLevel::kOff);
    all_log_levels.push_back(LogLevel::kFatal);
    all_log_levels.push_back(LogLevel::kError);
    all_log_levels.push_back(LogLevel::kWarn);
    all_log_levels.push_back(LogLevel::kInfo);
    all_log_levels.push_back(LogLevel::kDebug);
    all_log_levels.push_back(LogLevel::kVerbose);

    LogChannelMock lgr{};

    for (const LogLevel log_lvl : all_log_levels) {
        EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart(_, static_cast<DltLogLevelType>(log_lvl)));
        EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(AtLeast(1)).WillRepeatedly(Return(0));

        LogStream ls{log_lvl, &lgr};
        EXPECT_NE(ls.impl_, nullptr);
    }
}

/// @addtogroup logstream_UT LogStream Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for extraTypes
///      :file: data/logstream_ar2011_UT.xml
///      :suite: LogStreamTest_UT
///      :case: extraTypes
///      :id: LOGSTREAMTEST_EXTRATYPES
///
///      **Expected Result:**
///
///      | Verify that the LogStream insertion operator << is invoked for
///      | built-in operators for extra types.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00063}
 */

TEST_F(LogStreamTest_UT, extraTypes) {
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));

    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    // LogMode
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(_)).Times(8);
    ls << LogLevel::kOff << LogLevel::kFatal << LogLevel::kError << LogLevel::kWarn << LogLevel::kInfo
       << LogLevel::kDebug << LogLevel::kVerbose << static_cast<LogLevel>(100);
    ls.Flush();
}

/// @addtogroup logstream_UT LogStream Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for supportErrorCodeType
///      :file: data/logstream_ar2011_UT.xml
///      :suite: LogStreamTest_UT
///      :case: supportErrorCodeType
///      :id: LOGSTREAMTEST_SUPPORTERRORCODETYPE
///
///      **Expected Result:**
///
///      | Verify that the LogStream insertion operator << is invoked for
///      | ara::core::ErrorCode type.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00124}
 */

TEST_F(LogStreamTest_UT, supportErrorCodeType) {
    auto to_str = [](const char* str) -> ara::core::String { return ara::core::String(str); };
    auto ec = ara::core::ErrorCode(22, ara::core::GetCoreErrorDomain(), 0);

    ara::core::String test_str = to_str("ErrorDomain: ") + ec.Domain().Name();  // returns "Core"
    test_str += to_str(", ErrorCode: ") + std::to_string(ec.Value());  // set to 22 aka CoreErrc::kInvalidArgument
    test_str += to_str(", ErrorMessage: ") + ec.Message().data();      // returns "Invalid argument"

    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(test_str.data())));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));

    ls << ec;
    ls.Flush();
}

TEST_F(LogStreamTest_UT, multilineMessage) {
    const char* line1st = "first line";
    const char* line2nd = "next line";

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart(_, _)).Times(1);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(AtLeast(1));
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(AtLeast(2)).WillRepeatedly(Return(0));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(line1st)));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(line2nd)));

    LogChannelMock lgr{};
    LogStream log_tst{LogLevel::kInfo, &lgr};

    log_tst << line1st;  // QNX executes dlt_user_log_write_finish here, Linux does not
    log_tst.Flush();
    log_tst << line2nd;
}

TEST(LogStream_UT, old_ctor_death) {
    ASSERT_DEATH({ LogStream ls(ara::log::LogLevel::kInfo, *static_cast<Logger*>(nullptr)); }, "");
}

TEST_F(LogStreamTest_UT, rvalueReferenceStream) {
    LogChannelMock lgr{};
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(_)).Times(1);
    LogStream{LogLevel::kInfo, &lgr} << LogLevel::kOff;
}

TEST_F(LogStreamTest_UT, constVoidPtrConst) {
    LogChannelMock lgr{};
    const void* const ptr = new int(5);
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64FormattedHex64(_)).Times(1);
    ls << ptr;
    ls.Flush();
}

/// @addtogroup logstream_UT LogStream Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for supportFunctionWithLocation
///      :file: data/logstream_UT.xml
///      :suite: LogStreamTest_UT
///      :case: supportFunctionWithLocation
///      :id: LOGSTREAMTEST_SUPPORTFUNCTIONWITHLOCATION
///
///      **Expected Result:**
///
///      | Verify that the WithLocation function is invoked.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00129}
 */
TEST_F(LogStreamTest_UT, supportFunctionWithLocation) {
    int line = __LINE__;
    ara::core::StringView file = __FILE__;
    ara::core::String test_str =
        ara::core::String(file) + ":" + static_cast_extend<ara::core::String>(ara::core::to_string(line));
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(test_str.data()))).Times(1);

    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    ls.WithLocation(file, line);
    ls.Flush();
}

/// @addtogroup logstream_UT LogStream Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for extraTypes_ar_21_11
///      :file: data/logstream_UT.xml
///      :suite: LogStreamTest_UT
///      :case: extraTypes_ar_21_11
///      :id: LOGSTREAMTEST_EXTRATYPES_ar_21_11
///
///      **Expected Result:**
///
///      | Verify that the LogStream operator << overload is invoked for the
///      | ara::core::InstanceSpecifier, std::chrono::duration<Rep, Period>
///      | and ara::core::String types.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00126}
 * @traceid{SWS_LOG_00125}
 */

TEST_F(LogStreamTest_UT, extraTypes_ar_21_11) {
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("InstanceSpecifier")));
    ara::core::InstanceSpecifier ins_spe("InstanceSpecifier");
    ls << ins_spe;

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64(1));  // std::int64_t is the default Rep
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("ns")));
    ls << std::chrono::nanoseconds(1);  // ns

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64(2));  // std::int64_t is the default Rep
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("us")));
    ls << std::chrono::microseconds(2);  // us

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64(3));  // std::int64_t is the default Rep
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("ms")));
    ls << std::chrono::milliseconds(3);  // ms

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32(4));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("cs")));
    ls << std::chrono::duration<int, std::centi>(4);  // cs

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt16(-42));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("ds")));
    ls << std::chrono::duration<std::int16_t, std::deci>(-42);  // ds

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32(314));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("s")));
    ls << std::chrono::duration<std::int32_t, std::ratio<1>>(314);  // s

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint32(4));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("min")));
    ls << std::chrono::duration<std::uint32_t, std::ratio<60>>(4);  // min

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64(3));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("h")));
    ls << std::chrono::duration<std::uint64_t, std::ratio<3600>>(3);  // h

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32(-3.14f));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("d")));
    ls << std::chrono::duration<float, std::ratio<86400>>(-3.14f);  // d

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64(42.42));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("weeks")));
    ls << std::chrono::duration<double, std::ratio<604800>>(42.42);  // weeks

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64(3.2));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("mo")));
    ls << std::chrono::duration<double, std::ratio<2629746>>(3.2);  // mo

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64(1.234));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("a")));
    ls << std::chrono::duration<double, std::ratio<31556952>>(1.234);  // a

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64(1));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("a")));
    ls << std::chrono::duration<unsigned long long, std::ratio<31556952>>(1);  // a

    ls.Flush();
}

/// @addtogroup logstream_UT LogStream Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for spanByteType_ar_21_11
///      :file: data/logstream_UT.xml
///      :suite: LogStreamTest_UT
///      :case: spanByteType_ar_21_11
///      :id: LOGSTREAMTEST_SPANBYTETYPE_ar_21_11
///
///      **Expected Result:**
///
///      | Verify that the LogStream operator << overload is invoked
///      | for the core::Span<core::Byte> type. In case an empty Span
///      | object is passed, an empty String shall be printed in the
///      | log message payload.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00128}
 * @traceid{SWS_AUTOSAR_LOGANDTRACE_EXT_00128}
 */
TEST_F(LogStreamTest_UT, spanByteType_ar_21_11) {
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    // core::Span< const core::Byte >
    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    const ara::core::Span<const ara::core::Byte> spanByte(byteArr);
    EXPECT_CALL(logmessage_.get(),
                UserLogMessageWriteRawFormatted(spanByte.data(), static_cast<std::uint16_t>(spanByte.size())));
    ls << spanByte;

    // Byte array with one element core::Span< const core::Byte >
    ara::core::Byte oneEleByteArr[] = {ara::core::Byte{42}};
    const ara::core::Span<const ara::core::Byte> oneEleSpanByte(oneEleByteArr);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteRawFormatted(oneEleSpanByte.data(),
                                                                   static_cast<std::uint16_t>(oneEleSpanByte.size())));
    ls << oneEleSpanByte;

    // Empty core::Span< const core::Byte >
    const ara::core::Span<const ara::core::Byte> emptySpanByte;
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteRawFormatted(emptySpanByte.data(),
                                                                   static_cast<std::uint16_t>(emptySpanByte.size())));
    ls << emptySpanByte;

    ls.Flush();
}

/// @addtogroup logstream_UT LogStream Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for ArgumentWrapperType_ar_21_11
///      :file: data/logstream_UT.xml
///      :suite: LogStreamTest_UT
///      :case: ArgumentWrapperType_ar_21_11
///      :id: LOGSTREAMTEST_ARGUMENTWRAPPERTYPE_ar_21_11
///
///      **Expected Result:**
///
///      | Verify that the LogStream insertion operator << is invoked for
///      | ara::log::Argument type
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00203}
 */
TEST_F(LogStreamTest_UT, ArgumentWrapperType_ar_21_11) {
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    // ara::log::Argument
    // bool
    const bool bool_value1 = true;
    auto bool_arg1 = ara::log::Arg(bool_value1);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteBoolAttr(bool_value1, NULL));
    ls << bool_arg1;

    const bool bool_value2 = false;
    auto bool_arg2 = ara::log::Arg(bool_value2, "boolean");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteBoolAttr(bool_value2, "boolean"));
    ls << bool_arg2;

    // Argument with std::uint
    const std::uint8_t ui8 = 127;
    auto uint_arg1 = ara::log::Arg(ui8, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8Attr(ui8, "speed", "m/s"));
    ls << uint_arg1;

    auto uint_arg2 = ara::log::Arg(ui8, "speed");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8Attr(ui8, "speed", NULL));
    ls << uint_arg2;

    auto uint_arg3 = ara::log::Arg(ui8);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8Attr(ui8, NULL, NULL));
    ls << uint_arg3;

    const std::uint16_t ui16 = 32767;
    auto uint_arg4 = ara::log::Arg(ui16, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint16Attr(ui16, "speed", "m/s"));
    ls << uint_arg4;

    const std::uint32_t ui32 = 2147483647;
    auto uint_arg5 = ara::log::Arg(ui32, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint32Attr(ui32, "speed", "m/s"));
    ls << uint_arg5;

    const std::uint64_t ui64 = 9223372036854775807;
    auto uint_arg6 = ara::log::Arg(ui64, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64Attr(ui64, "speed", "m/s"));
    ls << uint_arg6;

    auto uint_temporary_object = ara::log::Arg(22, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32Attr(22, "speed", "m/s"));
    ls << uint_temporary_object;

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32Attr(22, "speed", "m/s"));
    ls << ara::log::Arg(22, "speed", "m/s");

    // Argument with int
    const std::int8_t i8 = -127;
    auto int_arg1 = ara::log::Arg(i8, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt8Attr(i8, "speed", "m/s"));
    ls << int_arg1;

    const std::int16_t i16 = -32767;
    auto int_arg2 = ara::log::Arg(i16, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt16Attr(i16, "speed", "m/s"));
    ls << int_arg2;

    const std::int32_t i32 = -2147483647;
    auto int_arg3 = ara::log::Arg(i32, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32Attr(i32, "speed", "m/s"));
    ls << int_arg3;

    const std::int64_t i64 = -9223372036854775807;
    auto int_arg4 = ara::log::Arg(i64, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64Attr(i64, "speed", "m/s"));
    ls << int_arg4;

    auto int_arg5 = ara::log::Arg(i8, "speed");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt8Attr(i8, "speed", NULL));
    ls << int_arg5;

    auto int_arg6 = ara::log::Arg(i8);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt8Attr(i8, NULL, NULL));
    ls << int_arg6;

    // Argument with float
    const float f = 12.7f;
    auto float_arg1 = ara::log::Arg(f, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32Attr(f, "speed", "m/s"));
    ls << float_arg1;

    auto float_arg2 = ara::log::Arg(f, "speed");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32Attr(f, "speed", NULL));
    ls << float_arg2;

    auto float_arg3 = ara::log::Arg(f);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32Attr(f, NULL, NULL));
    ls << float_arg3;

    // Argument with double
    const double d = 127.235;
    auto double_arg1 = ara::log::Arg(d, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64Attr(d, "speed", "m/s"));
    ls << double_arg1;

    auto double_arg2 = ara::log::Arg(d, "speed");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64Attr(d, "speed", NULL));
    ls << double_arg2;

    auto double_arg3 = ara::log::Arg(d);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64Attr(d, NULL, NULL));
    ls << double_arg3;

    // Argument with const char*
    const char* str = "This data is used for testing";
    auto char_arg1 = ara::log::Arg(str, "Description");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8StringAttr(str, "Description"));
    ls << char_arg1;

    auto char_arg2 = ara::log::Arg(str);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8StringAttr(str, NULL));
    ls << char_arg2;

    // Argument with ara::core::StringView
    const ara::core::StringView stringView("StringView");
    auto stringview_arg1 = ara::log::Arg(stringView, "Description");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8StringAttr("StringView", "Description"));
    ls << stringview_arg1;

    auto stringview_arg2 = ara::log::Arg(stringView);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8StringAttr("StringView", NULL));
    ls << stringview_arg2;

    // Argument with ara::core::Span<ara::core::Byte>
    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    const ara::core::Span<const ara::core::Byte> spanByte(byteArr);
    auto span_byte_arg1 = ara::log::Arg(spanByte, "Bytes");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteRawFormattedAttr(spanByte.data(), spanByte.size(), "Bytes"));
    ls << span_byte_arg1;

    auto span_byte_arg2 = ara::log::Arg(spanByte);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteRawFormattedAttr(spanByte.data(), spanByte.size(), NULL));
    ls << span_byte_arg2;

    ls.Flush();
}
