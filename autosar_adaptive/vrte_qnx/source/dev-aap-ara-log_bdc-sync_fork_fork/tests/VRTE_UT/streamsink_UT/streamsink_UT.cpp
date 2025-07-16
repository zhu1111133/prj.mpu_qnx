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
#include "i_log_sink.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <memory>

#include "LogStreamStub.h"
#include "mocks/i_log_channel_mock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/stream_sink.h"
#undef private

using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;

/// @brief StreamSink class Unit-Tests
///
/// @page StreamSinkUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StreamSink_UT
///    :id: TS_UT_StreamSink
///    :status: accepted
///    :tests: SC_LOG_MSG_HANDLER, SWS_AUTOSAR_LOGANDTRACE_EXT_10015, SWS_AUTOSAR_LOGANDTRACE_EXT_10016, DD_LOG_TIMESTAMP_OVERFLOW
///    :satisfied_by: UT_TESTFILE_STREAMSINK
///    :tags: test_interface, test_boundary, test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::StreamSink` class and its members are validated for the logical correctness of their implementation.
///    - Create various instance of StreamSink & OrderedSinkSet and check for the validity of the returned values.
///    - The generated console logs are then captured and validated for correctness according to the expected log message string
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

namespace log_streamsink_ut {

TEST(StreamSink_UT, ctor) {
    std::stringstream ss{};
    std::ofstream null_fs{"/dev/null"};

    ILogSink *sink0 = new StreamSink{ss};
    delete sink0;

    StreamSink sink1{std::cout};
    StreamSink sink2{std::cerr};
    StreamSink sink3{null_fs};
}

TEST(StreamSink_UT, sendMessage) {
    std::stringstream ss{};
    std::ofstream null_fs{"/dev/null"};

    auto sink0 = std::make_shared<StreamSink>(ss);
    auto sink1 = std::make_shared<StreamSink>(std::cout);
    auto sink2 = std::make_shared<StreamSink>(std::cerr);
    auto sink3 = std::make_shared<StreamSink>(null_fs);

    auto lgr_sink = std::make_shared<OrderedSinkSet>(sink0, sink1);
    lgr_sink = std::make_shared<OrderedSinkSet>(sink2, lgr_sink);
    lgr_sink = std::make_shared<OrderedSinkSet>(sink3, lgr_sink);
    lgr_sink = std::make_shared<OrderedSinkSet>(nullptr, lgr_sink);
    lgr_sink = std::make_shared<OrderedSinkSet>(lgr_sink, nullptr);

    LogChannelMock lgr;
    EXPECT_CALL(lgr, GetConsoleLogLevel()).WillRepeatedly(Return(ara::log::LogLevel::kWarn));
    EXPECT_CALL(lgr, ReserveMcnt())  // reserveMnct should probably be called by deque
        .WillRepeatedly(Return(142));

    EXPECT_CALL(lgr, GetId()).WillRepeatedly(Return("CTID"));

    LogMessageData msg{};
    msg.mcnt_ = 123;
    msg.logger_ = &lgr;
    msg.log_level_ = DLT_LOG_WARN;
    msg.buf_size_ = 123;
    msg.args_num_ = 0;

    setenv("TZ", "UTC", 1);
    lgr_sink->SendMessage(msg);

    EXPECT_EQ(ss.str(), "1970/01/01 00:00:00.000000          0 123 ECU1 DUMY CTID log warn V 0 []\n");
}

TEST(StreamSink_UT, sendMessage_LogLevelkOff) {
    std::stringstream ss{};
    std::ofstream null_fs{"/dev/null"};

    auto sink0 = std::make_shared<StreamSink>(ss);
    auto sink1 = std::make_shared<StreamSink>(std::cout);
    auto sink2 = std::make_shared<StreamSink>(std::cerr);
    auto sink3 = std::make_shared<StreamSink>(null_fs);

    auto lgr_sink = std::make_shared<OrderedSinkSet>(sink0, sink1);
    lgr_sink = std::make_shared<OrderedSinkSet>(sink2, lgr_sink);
    lgr_sink = std::make_shared<OrderedSinkSet>(sink3, lgr_sink);
    lgr_sink = std::make_shared<OrderedSinkSet>(nullptr, lgr_sink);
    lgr_sink = std::make_shared<OrderedSinkSet>(lgr_sink, nullptr);

    LogChannelMock lgr;
    EXPECT_CALL(lgr, GetConsoleLogLevel()).WillRepeatedly(Return(ara::log::LogLevel::kOff));
    EXPECT_CALL(lgr, ReserveMcnt())  // reserveMnct should probably be called by deque
        .WillRepeatedly(Return(142));

    EXPECT_CALL(lgr, GetId()).WillRepeatedly(Return("CTID"));

    LogMessageData msg{};
    msg.mcnt_ = 123;
    msg.logger_ = &lgr;
    msg.log_level_ = DLT_LOG_WARN;
    msg.buf_size_ = 123;
    msg.args_num_ = 0;

    setenv("TZ", "UTC", 1);
    lgr_sink->SendMessage(msg);

    EXPECT_EQ(ss.str(), "");
}

TEST(StreamSink_UT, timeStampPadding) {
    /*
    2021/07/28 09:17:11.213171 1574573617 020 ECU1 ---- TPRI log warn V 1 [0b0000 0101 1001 1111]
    2021/08/01 08:08:08.180234   54829962 020 ECU1 ---- TPRI log warn V 1 [0b0000 0101 1001 1111]
     */
    std::stringstream ss{};
    auto sink = std::make_shared<StreamSink>(ss);

    LogChannelMock lgr;
    EXPECT_CALL(lgr, GetConsoleLogLevel()).WillRepeatedly(Return(ara::log::LogLevel::kWarn));
    EXPECT_CALL(lgr, ReserveMcnt())  // reserveMnct should probably be called by deque
        .WillRepeatedly(Return(142));

    EXPECT_CALL(lgr, GetId()).WillRepeatedly(Return("CTID"));

    LogMessageData msg{};
    msg.mcnt_ = 142;
    msg.logger_ = &lgr;
    msg.log_level_ = DLT_LOG_WARN;
    msg.buf_size_ = 123;
    msg.args_num_ = 0;
    std::chrono::steady_clock::time_point tp{std::chrono::microseconds{0}};
    msg.steady_time_ = tp;

    setenv("TZ", "UTC", 1);
    sink->SendMessage(msg);

    EXPECT_EQ(ss.str(), "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 0 []\n");
}

TEST(StreamSink_UT, SendAll_ReturnsTrue_NotImplemented) {
    std::stringstream ss{};
    auto sink = std::make_shared<StreamSink>(ss);
    const static size_t msg_len = 50;
    char msg1[msg_len] = "fly-me-to-the-moon";
    char msg2[msg_len] = "blabla";

    EXPECT_TRUE(sink->SendAll(msg1, msg_len, msg2, msg_len, "dummy msg"));
}

TEST(StreamSink_UT, ConnectIPC_ReturnsFalse_NotImplemented) {
    std::stringstream ss{};
    auto sink = std::make_shared<StreamSink>(ss);

    EXPECT_FALSE(sink->ConnectIPC());
}

class StreamSinkPayload_UT : public ::testing::Test {
   public:
    StreamSinkPayload_UT() {
        setenv("TZ", "UTC", 1);

        EXPECT_CALL(lgr, GetConsoleLogLevel()).WillRepeatedly(Return(ara::log::LogLevel::kWarn));

        EXPECT_CALL(lgr, ReserveMcnt()).WillRepeatedly(Return(142));

        EXPECT_CALL(lgr, GetId()).WillRepeatedly(Return("CTID"));
    }

    void SetUp() override {
        msg.mcnt_ = 142;
        msg.logger_ = &lgr;
        msg.log_level_ = DLT_LOG_WARN;
        msg.buf_size_ = 123;
        msg.args_num_ = 0;
        ss.str().clear();
    }

    LogMessageData msg;
    std::stringstream ss{};
    std::shared_ptr<ILogSink> lgr_sink = std::make_shared<StreamSink>(ss);
    LogChannelMock lgr;
};

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYPE_INFO_STRG_not_UTF8) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_STRG | ((~DLT_SCOD_UTF8) & DLT_TYPE_INFO_SCOD);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 1;
    size_t sz = 0;
    ara::log::internal::StringType res = sink->ParseLogMessagePayloadValue(msg, sz);
    EXPECT_TRUE(res.empty());
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYPE_INFO_RAWD) {
    std::uint8_t data[] = {0x1, 0x23, 0x4, 0x56, 0x78, 0x90, 0x0};
    auto len = static_cast<std::uint16_t>(sizeof(data));
    size_t off = 0;
    auto sink = std::make_shared<StreamSink>(ss);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_RAWD | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = len;
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = 6;
    off += sizeof(std::uint16_t);
    std::memcpy(&msg.buffer_[off], "bytes", 6);
    off += 6;
    std::memcpy(&msg.buffer_[off], data, len);

    size_t sz = 0;
    sink->ParseLogMessagePayloadValue(msg, sz);
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValueDLT_TYPE_INFO_UINT_default) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) =
        DLT_TYPE_INFO_UINT | DLT_SCOD_HEX | (0x00000006 & DLT_TYPE_INFO_TYLE);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 1;
    size_t sz = 0;
    ara::log::internal::StringType res = sink->ParseLogMessagePayloadValue(msg, sz);
    EXPECT_TRUE(strcmp(res.c_str(), "0x") == 0);
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYLE_32BIT) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYLE_32BIT | DLT_TYPE_INFO_FLOA;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 1;
    size_t sz = 0;
    sink->ParseLogMessagePayloadValue(msg, sz);
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYLE_64BIT) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYLE_64BIT | DLT_TYPE_INFO_FLOA;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 1;
    size_t sz = 0;
    sink->ParseLogMessagePayloadValue(msg, sz);
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYLE_128BIT) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYLE_128BIT | DLT_TYPE_INFO_FLOA;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 1;
    size_t sz = 0;
    sink->ParseLogMessagePayloadValue(msg, sz);
}

TEST_F(StreamSinkPayload_UT, payloadBoolTrue) {
    msg.args_num_ = 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_BOOL;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 1;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "1"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBoolTrue_Arg) {
    msg.args_num_ = 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_BOOL | DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[4]) = 5;
    std::memcpy(&msg.buffer_[6], "bool", 5);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[11]) = 1;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "bool:1"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBoolFalse) {
    msg.args_num_ = 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_BOOL;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 0;
    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "0"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBoolFalse_Arg) {
    msg.args_num_ = 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_BOOL | DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[4]) = 5;
    std::memcpy(&msg.buffer_[6], "bool", 5);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[11]) = 0;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "bool:0"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBoolMulti) {
    msg.args_num_ = 5;
    std::vector<std::uint8_t> v{0, 1, 0, 1, 1};

    size_t off = 0;
    for (auto &e : v) {
        *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_BOOL;
        off += 4;
        *reinterpret_cast<std::uint8_t *>(&msg.buffer_[off]) = e;
        off += 1;
    }

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 5 ["
              "0 1 0 1 1"
              "]\n");
}

// #define DLT_TYPE_INFO_BOOL 0x00000010 /**< Boolean data */
// #define DLT_TYPE_INFO_SINT 0x00000020 /**< Signed integer data */
// #define DLT_TYPE_INFO_UINT 0x00000040 /**< Unsigned integer data */
// #define DLT_TYPE_INFO_FLOA 0x00000080 /**< Float data */
// #define DLT_TYPE_INFO_ARAY 0x00000100 /**< Array of standard types */
// #define DLT_TYPE_INFO_STRG 0x00000200 /**< String */
// #define DLT_TYPE_INFO_RAWD 0x00000400 /**< Raw data */
// #define DLT_TYPE_INFO_VARI 0x00000800 /**< Set, if additional information to a variable is available */
// #define DLT_TYPE_INFO_FIXP 0x00001000 /**< Set, if quantization and offset are added */
// #define DLT_TYPE_INFO_TRAI 0x00002000 /**< Set, if additional trace information is added */
// #define DLT_TYPE_INFO_STRU 0x00004000 /**< Struct */
// #define DLT_TYPE_INFO_SCOD 0x00038000 /**< coding of the type string: 0 = ASCII, 1 = UTF-8 */
//
// #define DLT_TYLE_8BIT      0x00000001
// #define DLT_TYLE_16BIT     0x00000002
// #define DLT_TYLE_32BIT     0x00000003
// #define DLT_TYLE_64BIT     0x00000004
// #define DLT_TYLE_128BIT    0x00000005
//
// #define DLT_SCOD_ASCII      0x00000000
// #define DLT_SCOD_UTF8       0x00008000
// #define DLT_SCOD_HEX        0x00010000
// #define DLT_SCOD_BIN        0x00018000

TEST_F(StreamSinkPayload_UT, payloadUint) {
    msg.args_num_ = 4;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_8BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[off]) = 8;  // 0x8 - V1
    off += sizeof(std::uint8_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_16BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = 1616;  // 0x650 - V2
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_32BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = 323232;  // 0x4eea0 - V3
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_64BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint64_t *>(&msg.buffer_[off]) = 64646464;  // 0x3da6d40 - V4
    off += sizeof(std::uint64_t);

    /**
     * (gdb) x/32b msg.buffer
     * 0x5555557e217c: 0x41  0x00  0x00  0x00  0x08  0x42  0x00  0x00
     *                 --------T1-UINT8------  -V1-  -------T2-UINT16->
     * 0x5555557e2184: 0x00  0x50  0x06  0x43  0x00  0x00  0x00  0xa0
     *               <-----  ----V2----  -----T3-UINT32--------  ----->
     * 0x5555557e218c: 0xee  0x04  0x00  0x44  0x00  0x00  0x00  0x40
     *               <----V3-----------  -----T4-UINT64--------  ----->
     * 0x5555557e2194: 0x6d  0xda  0x03  0x00  0x00  0x00  0x00  0x00
     *               <-----V4----------------------------------
     */

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "8 1616 323232 64646464"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadUint_Arg) {
    msg.args_num_ = 4;
    size_t off = 0;
    const char *types[] = {"ui8", "ui16", "ui32", "ui64"};
    const char *unit = "unit";

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_8BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[0], 3) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[0]="ui8", so the number of characters is set to 3.
    std::memcpy(&msg.buffer_[off], types[0], strnlen(types[0], 3) + 1);
    off += strnlen(types[0], 3) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[off]) = 8;  // 0x8 - V1
    off += sizeof(std::uint8_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_16BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[1], 4) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[1]="ui16", so the number of characters is set to 4.
    std::memcpy(&msg.buffer_[off], types[1], strnlen(types[1], 4) + 1);
    off += strnlen(types[1], 4) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = 1616;  // 0x650 - V2
    off += sizeof(std::uint16_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_32BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[2], 4) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[2]="ui32", so the number of characters is set to 4.
    std::memcpy(&msg.buffer_[off], types[2], strnlen(types[2], 4) + 1);
    off += strnlen(types[2], 4) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = 323232;  // 0x4eea0 - V3
    off += sizeof(std::uint32_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_64BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[3], 4) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[3]="ui64", so the number of characters is set to 4.
    std::memcpy(&msg.buffer_[off], types[3], strnlen(types[3], 4) + 1);
    off += strnlen(types[3], 4) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<std::uint64_t *>(&msg.buffer_[off]) = 64646464;  // 0x3da6d40 - V4
    off += sizeof(std::uint64_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "ui8:8:unit ui16:1616:unit ui32:323232:unit ui64:64646464:unit"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadSint) {
    msg.args_num_ = 4;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_8BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[off]) = -8;
    off += sizeof(std::uint8_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_16BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = -1616;
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_32BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = -323232;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_64BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint64_t *>(&msg.buffer_[off]) = -64646464;
    off += sizeof(std::uint64_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "-8 -1616 -323232 -64646464"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadSint_Arg) {
    msg.args_num_ = 4;
    size_t off = 0;
    const char *types[] = {"i8", "i16", "i32", "i64"};
    const char *unit = "unit";

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_8BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[0], 2) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[0]="i8", so the number of characters is set to 2.
    std::memcpy(&msg.buffer_[off], types[0], strnlen(types[0], 2) + 1);
    off += strnlen(types[0], 2) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[off]) = -8;
    off += sizeof(std::uint8_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_16BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[1], 3) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[1]="i16", so the number of characters is set to 3.
    std::memcpy(&msg.buffer_[off], types[1], strnlen(types[1], 3) + 1);
    off += strnlen(types[1], 3) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = -1616;
    off += sizeof(std::uint16_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_32BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[2], 3) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[2]="i32", so the number of characters is set to 3.
    std::memcpy(&msg.buffer_[off], types[2], strnlen(types[2], 3) + 1);
    off += strnlen(types[2], 3) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = -323232;
    off += sizeof(std::uint32_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_64BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[3], 3) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[3]="i64", so the number of characters is set to 3.
    std::memcpy(&msg.buffer_[off], types[3], strnlen(types[3], 3) + 1);
    off += strnlen(types[3], 3) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<std::uint64_t *>(&msg.buffer_[off]) = -64646464;
    off += sizeof(std::uint64_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "i8:-8:unit i16:-1616:unit i32:-323232:unit i64:-64646464:unit"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadUTF8) {
    const char *test = "Hello Log";
    auto len = static_cast<std::uint16_t>(strnlen(test, 9) + 1);

    msg.args_num_ = 1;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_STRG | DLT_SCOD_UTF8;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = len;
    off += sizeof(std::uint16_t);
    std::memcpy(&msg.buffer_[off], test, len);
    off += len;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "Hello Log"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadUTF8_Arg) {
    const char *test = "Hello Log";
    auto len = static_cast<std::uint16_t>(strnlen(test, 9) + 1);

    msg.args_num_ = 1;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_STRG | DLT_SCOD_UTF8 | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = len;
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = 12;
    off += sizeof(std::uint16_t);
    std::memcpy(&msg.buffer_[off], "const char*", 12);
    off += 12;
    std::memcpy(&msg.buffer_[off], test, len);
    off += len;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "const char*:Hello Log"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadRaw) {
    std::uint8_t data[] = {0x1, 0x23, 0x4, 0x56, 0x78, 0x90, 0x0};
    auto len = static_cast<std::uint16_t>(sizeof(data));

    msg.args_num_ = 1;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_RAWD;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = len;
    off += sizeof(std::uint16_t);
    std::memcpy(&msg.buffer_[off], data, len);
    off += len;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "01'23'04'56'78'90'00"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadRaw_Arg) {
    std::uint8_t data[] = {0x1, 0x23, 0x4, 0x56, 0x78, 0x90, 0x0};
    auto len = static_cast<std::uint16_t>(sizeof(data));

    msg.args_num_ = 1;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_RAWD | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = len;
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = 6;
    off += sizeof(std::uint16_t);
    std::memcpy(&msg.buffer_[off], "bytes", 6);
    off += 6;
    std::memcpy(&msg.buffer_[off], data, len);
    off += len;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "bytes:01'23'04'56'78'90'00"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadHex) {
    msg.args_num_ = 4;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_8BIT | DLT_SCOD_HEX;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[off]) = 8;  // 0x8 - V1
    off += sizeof(std::uint8_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_16BIT | DLT_SCOD_HEX;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = 1616;  // 0x650 - V2
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_32BIT | DLT_SCOD_HEX;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = 323232;  // 0x4eea0 - V3
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_64BIT | DLT_SCOD_HEX;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint64_t *>(&msg.buffer_[off]) = 64646464;  // 0x3da6d40 - V4
    off += sizeof(std::uint64_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "0x08 0x0650 0x0004eea0 0x0000000003da6d40"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBin) {
    msg.args_num_ = 2;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_8BIT | DLT_SCOD_BIN;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[off]) = 8;  // 0x8 - V1
    off += sizeof(std::uint8_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_16BIT | DLT_SCOD_BIN;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = 1616;  // 0x650 - V2
    off += sizeof(std::uint16_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 2 ["
              "0b0000 1000 0b0000 0110 0101 0000"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadFloat) {
    msg.args_num_ = 2;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_FLOA | DLT_TYLE_32BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<float *>(&msg.buffer_[off]) = -98.76f;  // 0x4eea0 - V3
    off += sizeof(float);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_FLOA | DLT_TYLE_64BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<double *>(&msg.buffer_[off]) = -3.56;  // 0x3da6d40 - V4
    off += sizeof(double);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 2 ["
              "-98.76 -3.56"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadFloat_Arg) {
    msg.args_num_ = 2;
    size_t off = 0;
    const char *types[] = {"float", "double"};
    const char *unit = "unit";

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_FLOA | DLT_TYLE_32BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[0], 5) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[0]="float", so the number of characters is set to 5.
    std::memcpy(&msg.buffer_[off], types[0], strnlen(types[0], 5) + 1);
    off += strnlen(types[0], 5) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<float *>(&msg.buffer_[off]) = -98.76f;  // 0x4eea0 - V3
    off += sizeof(float);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[off]) = DLT_TYPE_INFO_FLOA | DLT_TYLE_64BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(types[1], 6) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[off]) = static_cast<std::uint16_t>(strnlen(unit, 4) + 1);
    off += sizeof(std::uint16_t);
    // types[1]="double", so the number of characters is set to 6.
    std::memcpy(&msg.buffer_[off], types[1], strnlen(types[1], 6) + 1);
    off += strnlen(types[1], 6) + 1;
    std::memcpy(&msg.buffer_[off], unit, strnlen(unit, 4) + 1);
    off += strnlen(unit, 4) + 1;
    *reinterpret_cast<double *>(&msg.buffer_[off]) = -3.56;  // 0x3da6d40 - V4
    off += sizeof(double);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 2 ["
              "float:-98.76:unit double:-3.56:unit"
              "]\n");
}

// private
class StreamSinkHeader : public ::testing::Test {
   public:
    StreamSinkHeader() {
        setenv("TZ", "UTC", 1);

        EXPECT_CALL(lgr, ReserveMcnt()).WillRepeatedly(Return(142));

        EXPECT_CALL(lgr, GetId()).WillRepeatedly(Return("CTID"));
    }

    void SetUp() override {
        msg.mcnt_ = 142;
        msg.logger_ = &lgr;
        msg.log_level_ = DLT_LOG_WARN;
        msg.buf_size_ = 123;
        msg.args_num_ = 0;

        ss.str().clear();
    }

    LogMessageData msg;
    std::stringstream ss{};
    std::shared_ptr<StreamSink> lgr_sink = std::make_shared<StreamSink>(ss);
    LogChannelMock lgr;
};

TEST_F(StreamSinkHeader, ConvertTimestamp) {
    EXPECT_EQ(0, lgr_sink->ConvertTimestamp(msg.steady_time_));
}

TEST_F(StreamSinkHeader, ConvertTimestamp_NotOverFlowRemainderZero_Success) {
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 0 from 0 μs.
    std::chrono::steady_clock::time_point tp{std::chrono::microseconds{0}};
    EXPECT_EQ(lgr_sink->ConvertTimestamp(tp), 0);
}

TEST_F(StreamSinkHeader, ConvertTimestamp_NotOverFlowRemainderOne_Success) {
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 1 from 100 μs.
    std::chrono::steady_clock::time_point tp{std::chrono::microseconds{100}};
    EXPECT_EQ(lgr_sink->ConvertTimestamp(tp), 1);
}

TEST_F(StreamSinkHeader, ConvertTimestamp_NotOverFlowRemainderMax_Success) {
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 4294967295(UINT32_MAX) from 429496729500 μs.
    // 429496729500[μs] / 100[μs] = 4294967295 = 0xFFFFFFFF
    std::chrono::steady_clock::time_point tp{std::chrono::microseconds{429496729500}};
    EXPECT_EQ(lgr_sink->ConvertTimestamp(tp), UINT32_MAX);
}

TEST_F(StreamSinkHeader, ConvertTimestamp_OverFlowRemainderZero_Success) {
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 0 from 42949672960000 μs.
    // 42949672960000[μs] / 100[μs] = 429496729600 = 0x6400000000
    std::chrono::steady_clock::time_point tp{std::chrono::microseconds{42949672960000}};
    EXPECT_EQ(lgr_sink->ConvertTimestamp(tp), 0);
}

TEST_F(StreamSinkHeader, ConvertTimestamp_OverFlowRemainderOne_Success) {
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 0 from 42949672960100 μs.
    // 42949672960100[μs] / 100[μs] = 429496729601 = 0x6400000001
    std::chrono::steady_clock::time_point tp{std::chrono::microseconds{42949672960100}};
    EXPECT_EQ(lgr_sink->ConvertTimestamp(tp), 1);
}

TEST_F(StreamSinkHeader, ConvertTimestamp_OverFlowRemainderMax_Success) {
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 0 from 42949672959900 μs.
    // 42949672959900[μs] / 100[μs] = 429496729599 = 0x63FFFFFFFF
    std::chrono::steady_clock::time_point tp{std::chrono::microseconds{42949672959900}};
    EXPECT_EQ(lgr_sink->ConvertTimestamp(tp), UINT32_MAX);
}

TEST_F(StreamSinkHeader, ConvertTime) {
    EXPECT_EQ("1970/01/01 00:00:00.000000", lgr_sink->ConvertTime(msg.system_time_));
}

// ParseLogMessagePayload is tested in the StreamSink UT
// ParseLogMessagePayloadValue is tested in the StreamSink UT

TEST_F(StreamSinkHeader, GenerateLogMessageHeader) {
    const std::string app_id = "APP1";
    EXPECT_NE(std::string::npos,
              lgr_sink->GenerateLogMessageHeader(app_id, msg).find("ECU1 APP1 CTID log warn V 0"));
}

TEST_F(StreamSinkHeader, GenerateLogMessageToConsole) {
    const std::string app_id = "APP1";
    EXPECT_NE(std::string::npos,
              lgr_sink->GenerateLogMessageToConsole(app_id, msg).find("ECU1 APP1 CTID log warn V 0 []"));
}

TEST_F(StreamSinkHeader, AllDltLogLevelTypes) {
    std::map<std::string, DltLogLevelType> all_log_levels;
    all_log_levels["off"] = DLT_LOG_OFF;
    all_log_levels["fatal"] = DLT_LOG_FATAL;
    all_log_levels["error"] = DLT_LOG_ERROR;
    all_log_levels["warn"] = DLT_LOG_WARN;
    all_log_levels["info"] = DLT_LOG_INFO;
    all_log_levels["debug"] = DLT_LOG_DEBUG;
    all_log_levels["verbose"] = DLT_LOG_VERBOSE;
    all_log_levels["Invalid Log Level!"] =
        DLT_LOG_DEFAULT;  // since map key is unique, we need to test DLT_LOG_MAX in separate case

    for (auto const &x : all_log_levels) {
        EXPECT_EQ(x.first, ara::log::internal::GetLogLevelString(x.second));
    }
    EXPECT_EQ("Invalid Log Level!", ara::log::internal::GetLogLevelString(DLT_LOG_MAX));
}

TEST_F(StreamSinkHeader, ParseLogMessagePayload_MsgBufferOverflowPrintsEmptyLog_BoundaryValue) {
    msg.buf_size_ = 0;
    msg.args_num_ = 1;
    memset(&msg.buffer_[0], 0x0, ara::log::kLogBufMaxMsgSize);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_BOOL | DLT_TYPE_INFO_VARI;
    ara::log::internal::StringType res = lgr_sink->ParseLogMessagePayload(msg);
    EXPECT_TRUE(strcmp(res.c_str(), "") == 0);
}

TEST_F(StreamSinkHeader, ParseLogMessagePayloadValue_TypeBoolVariNotAddColon_Success) {
    msg.buf_size_ = 4;
    msg.args_num_ = 1;
    memset(&msg.buffer_[0], 0x0, ara::log::kLogBufMaxMsgSize);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_BOOL | DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 0;
    size_t sz = 0;
    ara::log::internal::StringType res = lgr_sink->ParseLogMessagePayloadValue(msg, sz);
    EXPECT_TRUE(strcmp(res.c_str(), "0") == 0);
}

TEST_F(StreamSinkHeader, ParseLogMessagePayloadValue_TypeStrgScodUTF8TVariNotAddColon_Success) {
    msg.buf_size_ = 4;
    msg.args_num_ = 1;
    memset(&msg.buffer_[0], 0x0, ara::log::kLogBufMaxMsgSize);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_STRG | ((DLT_SCOD_UTF8) & DLT_TYPE_INFO_SCOD) | DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 0;
    size_t sz = 0;
    ara::log::internal::StringType res = lgr_sink->ParseLogMessagePayloadValue(msg, sz);
    EXPECT_TRUE(res.empty());
}

TEST_F(StreamSinkHeader, ParseLogMessagePayloadValue_TypeRawdVariNotAddColon_Success) {
    msg.buf_size_ = 4;
    msg.args_num_ = 1;
    memset(&msg.buffer_[0], 0x0, ara::log::kLogBufMaxMsgSize);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_RAWD | DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer_[4]) = 0;
    size_t sz = 0;
    ara::log::internal::StringType res = lgr_sink->ParseLogMessagePayloadValue(msg, sz);
    EXPECT_TRUE(res.empty());
}

TEST_F(StreamSinkHeader, ParseLogMessagePayloadValue_TypeVariNotAddColon_Success) {
    msg.buf_size_ = 4;
    msg.args_num_ = 1;
    memset(&msg.buffer_[0], 0x0, ara::log::kLogBufMaxMsgSize);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[4]) = 0;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer_[6]) = 0;
    size_t sz = 0;
    ara::log::internal::StringType res = lgr_sink->ParseLogMessagePayloadValue(msg, sz);
    EXPECT_TRUE(res.empty());
}

TEST_F(StreamSinkHeader, ParseLogMessagePayloadValue_TypeUint128BIT_Success) {
    msg.buf_size_ = 4;
    msg.args_num_ = 1;
    memset(&msg.buffer_[0], 0x0, ara::log::kLogBufMaxMsgSize);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_UINT | ((DLT_SCOD_HEX) & DLT_TYPE_INFO_SCOD) | DLT_TYLE_128BIT;
    size_t sz = 0;
    ara::log::internal::StringType res = lgr_sink->ParseLogMessagePayloadValue(msg, sz);
    EXPECT_TRUE(strcmp(res.c_str(), "0x") == 0);
}

TEST_F(StreamSinkHeader, ParseLogMessagePayloadValue_TypeSint128BIT_Success) {
    msg.buf_size_ = 4;
    msg.args_num_ = 1;
    memset(&msg.buffer_[0], 0x0, ara::log::kLogBufMaxMsgSize);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer_[0]) = DLT_TYPE_INFO_SINT | DLT_TYLE_128BIT;
    size_t sz = 0;
    ara::log::internal::StringType res = lgr_sink->ParseLogMessagePayloadValue(msg, sz);
    EXPECT_TRUE(res.empty());
}

} // namespace log_streamsink_ut

#if 0
// This item does not work due to modification by AUTOSAR C++14 M5-0-15.
// Also, since it is known from #62026 that it is inappropriate, I will comment it out.
TEST_F(StreamSinkHeader, ParseLogMessagePayloadValue_TypeVariNameUnitSizeTooBig_ReturnEmptyStr) {
    msg.buf_size_ = 4;
    msg.args_num_ = 1;
    char buffer[131100]{0};
    std::ostringstream ss1;
    ss1 << std::left << std::setfill('0') << std::setw(65540) << "Name";
    std::ostringstream ss2;
    ss2 << std::left << std::setfill('0') << std::setw(65540) << "Unit";
    *reinterpret_cast<std::uint32_t *>(&buffer[0]) = DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint16_t *>(&buffer[4]) = 65535;
    *reinterpret_cast<std::uint16_t *>(&buffer[6]) = 65535;
    strcpy(&buffer[8], ss1.str().c_str());
    strcpy(&buffer[65545], ss2.str().c_str());
    const char* data = buffer;
    size_t sz = 0;
    ara::log::internal::StringType res = lgr_sink->ParseLogMessagePayloadValue(data, sz);
    EXPECT_TRUE(!res.empty());
}
#endif

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        10 * static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
