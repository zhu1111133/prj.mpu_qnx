//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
EXCLUDE_COVERAGE_END

#include <ara/core/core_error_domain.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string_view.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/pmr/safe_memory_resource.h>

#define private public
#include "ara/log/log_stream.h"
#include "core/pool_allocator.h"
#undef private

#include "ara/log/logger.h"
#include "LogMessageMock.h"
#include "interface/mocks/i_logger_mock.h"
#include "mocks/i_log_channel_mock.h"

using namespace bosch::vrte::log;
using namespace ara::log;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Return;
using ::testing::StrEq;
using ::testing::Eq;

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

// see comment about "The big five." in ara/log/log_stream.h
LogStream::LogStream(LogStream&&) {
}

/// @brief LogStream class Unit-Tests
///
/// @page LogStreamUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogStreamTest_UT
///    :id: TS_UT_LOGSTREAM_AR2111
///    :status: accepted
///    :tests: SWS_LOG_00040, SWS_LOG_00041, SWS_LOG_00042, SWS_LOG_00043, SWS_LOG_00044, SWS_LOG_00045,
///            SWS_LOG_00046, SWS_LOG_00047, SWS_LOG_00048, SWS_LOG_00049, SWS_LOG_00050, SWS_LOG_00051,
///            SWS_LOG_00062, SWS_LOG_00053, SWS_LOG_00054, SWS_LOG_00055, SWS_LOG_00056, SWS_LOG_00057,
///            SWS_LOG_00058, SWS_LOG_00059, SWS_LOG_00060, SWS_LOG_00063, SWS_LOG_00124, SWS_LOG_00125,
///            SWS_LOG_00126, SWS_LOG_00127, SWS_LOG_00128, SWS_LOG_00129, SWS_LOG_00173, SWS_LOG_00203,
///            SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM
///    :satisfied_by: UT_TESTFILE_LOGSTREAM
///    :tags: test_interface, test_req_based, test_equi_class, no_test_boundary
///
///    Test Design
///    """""""""""
///
///    - Verify the existence and finality trait of :cpp:class:`ara::log::LogStream` class. This tests all its members
///      and methods for logical correctness.
///    - Verify that the LogStream insertion operator << is invoked for ``ara::core::StringView``, ``char *const``,
///      built-in operators for natively supported types and conversion types (equivalence class partitions).
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    Since the LogStream APIs are overloaded for each type tested as part of the equivalence class, there are no specific
///    boundary values that need to be additionally considered. Hence, it is excluded from this unit-test.
///
///    Test Cases
///    """"""""""
///
///    .. doxygenpage:: LogStreamUnitTestCases
///       :project: dev-aap-ara-log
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

namespace log_stream_ut {

/// @page LogStreamUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify LogStream class existence and finality trait i.e it cannot be inherited.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Crete a LogStream instance.                       | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check if the underlying msg buffer is not null    | | All assertions hold, message buffer is |
/// |          | and that the LogStream class is final with a      | | initialized and the final type-trait   |
/// |          | type-trait check.                                 | | check passes.                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(LogStreamTest_UT, CheckExistence_Finality_Success) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};
    EXPECT_NE(ls.impl_, nullptr);

    EXPECT_TRUE(std::is_final<LogStream>::value);
}

/*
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

TEST_F(LogStreamTest_UT, StreamPODType_Boolean_Success) {
    LogChannelMock lgr;
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteBool(true));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteBool(false));
    ls << true << false;

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    ls.Flush();
}

TEST_F(LogStreamTest_UT, StreamPODType_UnsignedInt_Success) {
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

TEST_F(LogStreamTest_UT, StreamPODType_Integer_Success) {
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

TEST_F(LogStreamTest_UT, StreamPODType_FloatingPoint_Success) {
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

TEST_F(LogStreamTest_UT, StreamStringType_DifferentStringPermutations_EquivalenceClass) {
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
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(strView.data()), Eq(static_cast<std::uint16_t>(strView.length()))));
    ls << strView;
    ls.Flush();

    // ara::core::String
    const ara::core::String str = "some string";
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(str.c_str())));
    ls << str;
    ls.Flush();
}

TEST_F(LogStreamTest_UT, StreamLogHexType_AllSizeTypes_Success) {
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

TEST_F(LogStreamTest_UT, StreamLogBinType_AllSizeTypes_Success) {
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

TEST_F(LogStreamTest_UT, LogStreamInstance_CreateWithAllLogLevels_Success) {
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

/// @page LogStreamUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify LogStream support for ara::log::LogLevel type.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a LogStream instance & stream all possible | |                                        |
/// |          | ara::Log::LogLevel values as chained arguments.   | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check if the LogLevel value is streamed and that  | | The LogStream operator << overload is  |
/// |          | the underlying parsing function is called as many | | invoked for the 8 LogLevel values sent |
/// |          | times as the number of arguments passed.          | | and the message parsing function is    |
/// |          |                                                   | | also invoked 8 times.                  |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(LogStreamTest_UT, StreamLogLevelValues_ChainedAsMultipleArguments_BoundaryValue) {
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

/// @page LogStreamUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify LogStream support for the ara::core::ErrorCode/ErrorDomain types.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a LogStream instance and stream an         | |                                        |
/// |          | ErrorCode instance.                               | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check if the ErrorCode value is streamed.         | | The LogStream operator << overload is  |
/// |          |                                                   | | invoked for the passed ErrorCode value |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(LogStreamTest_UT, StreamErrorCode_AssociatedErrorDomainAttributesAreLogged_Success) {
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

TEST_F(LogStreamTest_UT, StreamMultilineMessage_UsingSameLogStreamObject_Success) {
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

TEST(LogStream_UT, DeprecatedCtor_Aborts) {
    signal(SIGABRT, &abort_handler);
    ASSERT_DEATH({ LogStream ls(ara::log::LogLevel::kInfo, *static_cast<Logger*>(nullptr)); },
                 "\\[ARA::LOG\\]\\[LIB\\] This LogStream constructor should never be called!");
}

TEST_F(LogStreamTest_UT, LogStream_StreamRValueType_Success) {
    LogChannelMock lgr{};
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(_)).Times(1);
    LogStream{LogLevel::kInfo, &lgr} << LogLevel::kOff;
}

/// @page LogStreamUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify LogStream support for const void* const (pointer) type.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a LogStream instance and stream a          | |                                        |
/// |          | const void* const (pointer) value.                | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check if the constVoidPtrConst is streamed.       | | The LogStream operator << overload is  |
/// |          |                                                   | | invoked for the passed const void*     |
/// |          |                                                   | | const type.                            |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(LogStreamTest_UT, StreamPointerValue_OutputAsFormattedHex_Success) {
    LogChannelMock lgr{};
    const void* const ptr = new int(5);
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64FormattedHex64(_)).Times(1);
    ls << ptr;
    ls.Flush();
    delete static_cast<const int*>(ptr);
}

/// @page LogStreamUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify LogStream support for adding the source file & line number of a message into the log.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a LogStream instance and call WithLocation | |                                        |
/// |          | by passing test file and line number arguments.   | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check if the expected underlying methods were     | | The WithLocation API must call the     |
/// |          | called.                                           | | underlying StringMessageFormat method. |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(LogStreamTest_UT, WithLocation_OuputDataInStringFormat_Success) {
    int line = __LINE__;
    ara::core::StringView file = __FILE__;
    ara::core::String test_str =
        ara::core::String(file) + ":" + static_cast_extend<ara::core::String>(ara::core::to_string(line));
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), getCurrentMsgBufferSize()).Times(1).WillRepeatedly(Return(0));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq(test_str.data()), Eq(static_cast<std::uint16_t>(test_str.length())))).Times(1);

    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    ls.WithLocation(file, line);
    ls.Flush();
}

TEST_F(LogStreamTest_UT, WithLocation_StoredMessage_Before_Calling_Ignored) {
    int line = __LINE__;
    ara::core::StringView file = __FILE__;
    ara::core::String test_str =
        ara::core::String(file) + ":" + static_cast_extend<ara::core::String>(ara::core::to_string(line));

    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String("Message before calling WithLocation()."));
    EXPECT_CALL(logmessage_.get(), getCurrentMsgBufferSize()).Times(1).WillRepeatedly(Return(38));

    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    ls << "Message before calling WithLocation().";
    ls.WithLocation(file, line);
    ls.Flush();
}

/// @page LogStreamUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify LogStream support for non-standard AUTOSAR (ara::core::InstanceSpecifier) and non-POD (std::chrono) types.
///
/// +----------+---------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                         |
/// +==========+===================================================+============================================+
/// |  1       | Create a test LogStream instance, together with   | |                                          |
/// |          | InstanceSpecifier & std::chrono::duration<Rep,    | |                                          |
/// |          | Period> objects. Log all the test object values   | |                                          |
/// |          | through the LogStream interface.                  | |                                          |
/// +----------+---------------------------------------------------+--------------------------------------------+
/// |  2       | Check if their respective underlying methods      | | The LogStream operator<< should stream   |
/// |          | according to their type were called.              | | the InstanceSpecifier value as String,   |
/// |          |                                                   | | while the std::chrono test values are    |
/// |          |                                                   | | logged as their respective integer type  |
/// |          |                                                   | | (Rep) & their SI unit as String (Period) |
/// +----------+---------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(LogStreamTest_UT, StreamInstanceSpecifierAndStdChrono_DifferentPermutations_EquivalenceClass) {
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("InstanceSpecifier"), _));
    ara::core::InstanceSpecifier ins_spe("InstanceSpecifier");
    ls << ins_spe;

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64(1));  // std::int64_t is the default Rep
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("ns"), _));
    ls << std::chrono::nanoseconds(1);  // ns

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64(2));  // std::int64_t is the default Rep
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("us"), _));
    ls << std::chrono::microseconds(2);  // us

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt64(3));  // std::int64_t is the default Rep
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("ms"), _));
    ls << std::chrono::milliseconds(3);  // ms

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32(4));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("cs"), _));
    ls << std::chrono::duration<int, std::centi>(4);  // cs

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt16(-42));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("ds"), _));
    ls << std::chrono::duration<std::int16_t, std::deci>(-42);  // ds

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32(314));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("s"), _));
    ls << std::chrono::duration<std::int32_t, std::ratio<1>>(314);  // s

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint32(4));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("min"), _));
    ls << std::chrono::duration<std::uint32_t, std::ratio<60>>(4);  // min

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64(3));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("h"), _));
    ls << std::chrono::duration<std::uint64_t, std::ratio<3600>>(3);  // h

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32(-3.14f));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("d"), _));
    ls << std::chrono::duration<float, std::ratio<86400>>(-3.14f);  // d

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64(42.42));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("weeks"), _));
    ls << std::chrono::duration<double, std::ratio<604800>>(42.42);  // weeks

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64(3.2));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("mo"), _));
    ls << std::chrono::duration<double, std::ratio<2629746>>(3.2);  // mo

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64(1.234));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("a"), _));
    ls << std::chrono::duration<double, std::ratio<31556952>>(1.234);  // a

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint64(1));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(StrEq("a"), _));
    ls << std::chrono::duration<unsigned long long, std::ratio<31556952>>(1);  // a

    ls.Flush();
}

/// @page LogStreamUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify LogStream support for ara::core::Span data-type with valid and empty contents.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a test LogStream instance, together with   | |                                        |
/// |          | core::Span objects with core::Byte & empty string | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check if their respective underlying methods      | | The core::Span<core::Byte> type is now |
/// |          | were invoked with the contents of the test        | | logged as a raw formatted byte-stream. |
/// |          | object.                                           | | For the empty Span object, an empty    |
/// |          |                                                   | | String shall be printed in the message |
/// |          |                                                   | | payload.                               |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(LogStreamTest_UT, StreamSpanType_ValidAndEmptyData_BoundaryValue) {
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

/// @page LogStreamUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify LogStream support for the custom-defined ``ArgumentWrapperType`` objects.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a test LogStream instance together with    | |                                        |
/// |          | multiple different data-types wrapped within a    | |                                        |
/// |          | ara::log::Argument object and stream them as log  | |                                        |
/// |          | messages via the LogStream interface.             | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check if their respective underlying methods      | | The LogStream operator<< should stream |
/// |          | according to their type were called.              | | the ara::log::Argument value according |
/// |          |                                                   | | to the underlying type, together with  |
/// |          |                                                   | | the unit attribute as a formatted      |
/// |          |                                                   | | string. The respective TypeFormatted   |
/// |          |                                                   | | function is called to format the msg.  |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(LogStreamTest_UT, ArgumentWrapperType_RangeOfDataValues_NameAndUnitPermutations_EquivalenceClass) {
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    LogChannelMock lgr{};
    LogStream ls{LogLevel::kInfo, &lgr};

    // Argument with boolean type, without name and unit attributes
    const bool bool_value1 = true;
    auto bool_arg1 = ara::log::Arg(bool_value1);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteBoolAttr(bool_value1, nullptr));
    ls << bool_arg1;

    // Argument with boolean type & name, without unit attributes
    const bool bool_value2 = false;
    auto bool_arg2 = ara::log::Arg(bool_value2, "boolean");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteBoolAttr(bool_value2, "boolean"));
    ls << bool_arg2;

    // Argument with different std::uint range values & name, unit attributes
    const std::uint8_t ui8 = 127;
    auto uint_arg1 = ara::log::Arg(ui8, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8Attr(ui8, "speed", "m/s"));
    ls << uint_arg1;

    auto uint_arg2 = ara::log::Arg(ui8, "speed");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8Attr(ui8, "speed", nullptr));
    ls << uint_arg2;

    auto uint_arg3 = ara::log::Arg(ui8);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUint8Attr(ui8, nullptr, nullptr));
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

    // Argument with rvalue std::uint
    auto uint_temporary_object = ara::log::Arg(22, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32Attr(22, "speed", "m/s"));
    ls << uint_temporary_object;

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt32Attr(22, "speed", "m/s"));
    ls << ara::log::Arg(22, "speed", "m/s");

    // Argument with different std::int range values & name, unit attributes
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

    // Argument with std::int & name, without unit attribute
    auto int_arg5 = ara::log::Arg(i8, "speed");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt8Attr(i8, "speed", nullptr));
    ls << int_arg5;

    // Argument with std::int, without name and unit attributes
    auto int_arg6 = ara::log::Arg(i8);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteInt8Attr(i8, nullptr, nullptr));
    ls << int_arg6;

    // Argument with float type, name and unit attributes
    const float f = 12.7f;
    auto float_arg1 = ara::log::Arg(f, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32Attr(f, "speed", "m/s"));
    ls << float_arg1;

    // Argument with float type & name, without unit attribute
    auto float_arg2 = ara::log::Arg(f, "speed");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32Attr(f, "speed", nullptr));
    ls << float_arg2;

    // Argument with float type, without name & unit attributes
    auto float_arg3 = ara::log::Arg(f);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat32Attr(f, nullptr, nullptr));
    ls << float_arg3;

    // Argument with double type, name and unit attributes
    const double d = 127.235;
    auto double_arg1 = ara::log::Arg(d, "speed", "m/s");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64Attr(d, "speed", "m/s"));
    ls << double_arg1;

    // Argument with double type & name, without unit attribute
    auto double_arg2 = ara::log::Arg(d, "speed");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64Attr(d, "speed", nullptr));
    ls << double_arg2;

    // Argument with double type, without name & unit attributes
    auto double_arg3 = ara::log::Arg(d);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteFloat64Attr(d, nullptr, nullptr));
    ls << double_arg3;

    // Argument with const char* & name, without unit attributes
    const char* str = "This data is used for testing";
    auto char_arg1 = ara::log::Arg(str, "Description");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8StringAttr(str, "Description"));
    ls << char_arg1;

    // Argument with const char*, without name and unit attributes
    auto char_arg2 = ara::log::Arg(str);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8StringAttr(str, nullptr));
    ls << char_arg2;

    // Argument with ara::core::StringView and name, without unit attribute
    const ara::core::StringView stringView("StringView");
    auto stringview_arg1 = ara::log::Arg(stringView, "Description");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8StringAttr("StringView", "Description"));
    ls << stringview_arg1;

    // Argument with ara::core::StringView, without name and unit attributes
    auto stringview_arg2 = ara::log::Arg(stringView);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8StringAttr("StringView", nullptr));
    ls << stringview_arg2;

    // Argument with ara::core::Span<ara::core::Byte> & name, without unit attribute
    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    const ara::core::Span<const ara::core::Byte> spanByte(byteArr);
    auto span_byte_arg1 = ara::log::Arg(spanByte, "Bytes");
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteRawFormattedAttr(spanByte.data(), spanByte.size(), "Bytes"));
    ls << span_byte_arg1;

    // Argument with ara::core::Span<ara::core::Byte>, without name and unit attributes
    auto span_byte_arg2 = ara::log::Arg(spanByte);
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteRawFormattedAttr(spanByte.data(), spanByte.size(), nullptr));
    ls << span_byte_arg2;

    ls.Flush();
}
}  // namespace log_stream_ut

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
