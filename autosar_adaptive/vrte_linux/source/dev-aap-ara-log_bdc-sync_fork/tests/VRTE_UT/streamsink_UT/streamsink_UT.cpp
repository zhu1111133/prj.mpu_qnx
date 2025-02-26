//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <memory>

#include "LogStreamStub.h"
#include "mocks/i_log_channel_mock.h"

#define private public
#include "core/stream_sink.h"
#undef private

using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;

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
    msg.mcnt = 123;
    msg.logger = &lgr;
    msg.logLevel = DLT_LOG_WARN;
    msg.bufSize = 123;
    msg.argsNum = 0;

    setenv("TZ", "UTC", 1);
    lgr_sink->SendMessage(msg);

    EXPECT_EQ(ss.str(), "1970/01/01 00:00:00.000000          0 123 ECU1 DUMY CTID log warn V 0 []\n");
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
    msg.mcnt = 142;
    msg.logger = &lgr;
    msg.logLevel = DLT_LOG_WARN;
    msg.bufSize = 123;
    msg.argsNum = 0;
    std::chrono::steady_clock::time_point tp{std::chrono::microseconds{0}};
    msg.steadyTime = tp;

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
        msg.mcnt = 142;
        msg.logger = &lgr;
        msg.logLevel = DLT_LOG_WARN;
        msg.bufSize = 123;
        msg.argsNum = 0;
        ss.str().clear();
    }

    LogMessageData msg;
    std::stringstream ss;
    std::shared_ptr<ILogSink> lgr_sink = std::make_shared<StreamSink>(ss);
    LogChannelMock lgr;
};

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYPE_INFO_STRG_not_UTF8) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYPE_INFO_STRG | ((~DLT_SCOD_UTF8) & DLT_TYPE_INFO_SCOD);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[4]) = 1;
    size_t sz = 0;
    std::string res = sink->ParseLogMessagePayloadValue(msg.buffer, sz);
    EXPECT_TRUE(res.empty());
}

// TODO [AZB #43412]: StreamSink class needs to be analysed
TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYPE_INFO_RAWD) {
    GTEST_SKIP() << "Skipping ParseLogMessagePayloadValue_DLT_TYPE_INFO_RAWD test";
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYPE_INFO_RAWD | DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[2]) = 5;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[4]) = 1;
    size_t sz = 0;
    sink->ParseLogMessagePayloadValue(msg.buffer, sz);
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValueDLT_TYPE_INFO_UINT_default) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) =
        DLT_TYPE_INFO_UINT | DLT_SCOD_HEX | (0x00000006 & DLT_TYPE_INFO_TYLE);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[4]) = 1;
    size_t sz = 0;
    std::string res = sink->ParseLogMessagePayloadValue(msg.buffer, sz);
    EXPECT_TRUE(strcmp(res.c_str(), "0x") == 0);
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYLE_32BIT) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYLE_32BIT | DLT_TYPE_INFO_FLOA;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[4]) = 1;
    size_t sz = 0;
    sink->ParseLogMessagePayloadValue(msg.buffer, sz);
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYLE_64BIT) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYLE_64BIT | DLT_TYPE_INFO_FLOA;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[4]) = 1;
    size_t sz = 0;
    sink->ParseLogMessagePayloadValue(msg.buffer, sz);
}

TEST_F(StreamSinkPayload_UT, ParseLogMessagePayloadValue_DLT_TYLE_128BIT) {
    auto sink = std::make_shared<StreamSink>(ss);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYLE_128BIT | DLT_TYPE_INFO_FLOA;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[4]) = 1;
    size_t sz = 0;
    sink->ParseLogMessagePayloadValue(msg.buffer, sz);
}

TEST_F(StreamSinkPayload_UT, payloadBoolTrue) {
    msg.argsNum = 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYPE_INFO_BOOL;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[4]) = 1;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "1"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBoolTrue_Arg) {
    msg.argsNum = 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYPE_INFO_BOOL | DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[4]) = 5;
    memcpy(&msg.buffer[6], "bool", 5);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[11]) = 1;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "bool:1"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBoolFalse) {
    msg.argsNum = 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYPE_INFO_BOOL;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[4]) = 0;
    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "0"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBoolFalse_Arg) {
    msg.argsNum = 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[0]) = DLT_TYPE_INFO_BOOL | DLT_TYPE_INFO_VARI;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[4]) = 5;
    memcpy(&msg.buffer[6], "bool", 5);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[11]) = 0;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "bool:0"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBoolMulti) {
    msg.argsNum = 5;
    std::vector<std::uint8_t> v{0, 1, 0, 1, 1};

    size_t off = 0;
    for (auto &e : v) {
        *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_BOOL;
        off += 4;
        *reinterpret_cast<std::uint8_t *>(&msg.buffer[off]) = e;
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
    msg.argsNum = 4;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_8BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[off]) = 8;  // 0x8 - V1
    off += sizeof(std::uint8_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_16BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = 1616;  // 0x650 - V2
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_32BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = 323232;  // 0x4eea0 - V3
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_64BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint64_t *>(&msg.buffer[off]) = 64646464;  // 0x3da6d40 - V4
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
    msg.argsNum = 4;
    size_t off = 0;
    const char *types[] = {"ui8", "ui16", "ui32", "ui64"};
    const char *unit = "unit";

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_8BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[0]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[0], strlen(types[0]) + 1);
    off += strlen(types[0]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[off]) = 8;  // 0x8 - V1
    off += sizeof(std::uint8_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_16BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[1]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[1], strlen(types[1]) + 1);
    off += strlen(types[1]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = 1616;  // 0x650 - V2
    off += sizeof(std::uint16_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_32BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[2]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[2], strlen(types[2]) + 1);
    off += strlen(types[2]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = 323232;  // 0x4eea0 - V3
    off += sizeof(std::uint32_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_64BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[3]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[3], strlen(types[3]) + 1);
    off += strlen(types[3]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<std::uint64_t *>(&msg.buffer[off]) = 64646464;  // 0x3da6d40 - V4
    off += sizeof(std::uint64_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "ui8:8:unit ui16:1616:unit ui32:323232:unit ui64:64646464:unit"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadSint) {
    msg.argsNum = 4;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_8BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[off]) = -8;
    off += sizeof(std::uint8_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_16BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = -1616;
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_32BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = -323232;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_64BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint64_t *>(&msg.buffer[off]) = -64646464;
    off += sizeof(std::uint64_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "-8 -1616 -323232 -64646464"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadSint_Arg) {
    msg.argsNum = 4;
    size_t off = 0;
    const char *types[] = {"i8", "i16", "i32", "i64"};
    const char *unit = "unit";

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_8BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[0]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[0], strlen(types[0]) + 1);
    off += strlen(types[0]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[off]) = -8;
    off += sizeof(std::uint8_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_16BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[1]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[1], strlen(types[1]) + 1);
    off += strlen(types[1]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = -1616;
    off += sizeof(std::uint16_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_32BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[2]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[2], strlen(types[2]) + 1);
    off += strlen(types[2]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = -323232;
    off += sizeof(std::uint32_t);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_SINT | DLT_TYLE_64BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[3]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[3], strlen(types[3]) + 1);
    off += strlen(types[3]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<std::uint64_t *>(&msg.buffer[off]) = -64646464;
    off += sizeof(std::uint64_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "i8:-8:unit i16:-1616:unit i32:-323232:unit i64:-64646464:unit"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadUTF8) {
    const char *test = "Hello Log";
    auto len = static_cast<std::uint16_t>(strlen(test) + 1);

    msg.argsNum = 1;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_STRG | DLT_SCOD_UTF8;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = len;
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], test, len);
    off += len;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "Hello Log"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadUTF8_Arg) {
    const char *test = "Hello Log";
    auto len = static_cast<std::uint16_t>(strlen(test) + 1);

    msg.argsNum = 1;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_STRG | DLT_SCOD_UTF8 | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = len;
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = 12;
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], "const char*", 12);
    off += 12;
    memcpy(&msg.buffer[off], test, len);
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

    msg.argsNum = 1;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_RAWD;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = len;
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], data, len);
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

    msg.argsNum = 1;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_RAWD | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = len;
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = 6;
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], "bytes", 6);
    off += 6;
    memcpy(&msg.buffer[off], data, len);
    off += len;

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 1 ["
              "bytes:01'23'04'56'78'90'00"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadHex) {
    msg.argsNum = 4;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_8BIT | DLT_SCOD_HEX;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[off]) = 8;  // 0x8 - V1
    off += sizeof(std::uint8_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_16BIT | DLT_SCOD_HEX;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = 1616;  // 0x650 - V2
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_32BIT | DLT_SCOD_HEX;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = 323232;  // 0x4eea0 - V3
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_64BIT | DLT_SCOD_HEX;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint64_t *>(&msg.buffer[off]) = 64646464;  // 0x3da6d40 - V4
    off += sizeof(std::uint64_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 4 ["
              "0x08 0x0650 0x0004eea0 0x0000000003da6d40"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadBin) {
    msg.argsNum = 2;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_8BIT | DLT_SCOD_BIN;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint8_t *>(&msg.buffer[off]) = 8;  // 0x8 - V1
    off += sizeof(std::uint8_t);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_UINT | DLT_TYLE_16BIT | DLT_SCOD_BIN;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = 1616;  // 0x650 - V2
    off += sizeof(std::uint16_t);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 2 ["
              "0b0000 1000 0b0000 0110 0101 0000"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadFloat) {
    msg.argsNum = 2;
    size_t off = 0;
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_FLOA | DLT_TYLE_32BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<float *>(&msg.buffer[off]) = -98.76f;  // 0x4eea0 - V3
    off += sizeof(float);
    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_FLOA | DLT_TYLE_64BIT;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<double *>(&msg.buffer[off]) = -3.56;  // 0x3da6d40 - V4
    off += sizeof(double);

    lgr_sink->SendMessage(msg);
    EXPECT_EQ(ss.str(),
              "1970/01/01 00:00:00.000000          0 142 ECU1 DUMY CTID log warn V 2 ["
              "-98.76 -3.56"
              "]\n");
}

TEST_F(StreamSinkPayload_UT, payloadFloat_Arg) {
    msg.argsNum = 2;
    size_t off = 0;
    const char *types[] = {"float", "double"};
    const char *unit = "unit";

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_FLOA | DLT_TYLE_32BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[0]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[0], strlen(types[0]) + 1);
    off += strlen(types[0]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<float *>(&msg.buffer[off]) = -98.76f;  // 0x4eea0 - V3
    off += sizeof(float);

    *reinterpret_cast<std::uint32_t *>(&msg.buffer[off]) = DLT_TYPE_INFO_FLOA | DLT_TYLE_64BIT | DLT_TYPE_INFO_VARI;
    off += sizeof(std::uint32_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(types[1]) + 1);
    off += sizeof(std::uint16_t);
    *reinterpret_cast<std::uint16_t *>(&msg.buffer[off]) = static_cast<std::uint16_t>(strlen(unit) + 1);
    off += sizeof(std::uint16_t);
    memcpy(&msg.buffer[off], types[1], strlen(types[1]) + 1);
    off += strlen(types[1]) + 1;
    memcpy(&msg.buffer[off], unit, strlen(unit) + 1);
    off += strlen(unit) + 1;
    *reinterpret_cast<double *>(&msg.buffer[off]) = -3.56;  // 0x3da6d40 - V4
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
        msg.logger = &lgr;
        msg.logLevel = DLT_LOG_WARN;
        msg.bufSize = 123;
        msg.argsNum = 0;

        ss.str().clear();
    }

    LogMessageData msg;
    std::stringstream ss;
    std::shared_ptr<StreamSink> lgr_sink = std::make_shared<StreamSink>(ss);
    LogChannelMock lgr;
};

TEST_F(StreamSinkHeader, ConvertTimestamp) {
    EXPECT_EQ(0, lgr_sink->ConvertTimestamp(msg.steadyTime));
}

TEST_F(StreamSinkHeader, ConvertTime) {
    EXPECT_EQ("1970/01/01 00:00:00.000000", lgr_sink->ConvertTime(msg.systemTime));
}

// ParseLogMessagePayload is tested in the StreamSink UT
// ParseLogMessagePayloadValue is tested in the StreamSink UT

TEST_F(StreamSinkHeader, GenerateLogMessageHeader) {
    const std::string app_id = "APP1";

    EXPECT_EQ("1970/01/01 00:00:00.000000          0 142 ECU1 APP1 CTID log warn V 0",
              lgr_sink->GenerateLogMessageHeader(app_id, msg));
}

TEST_F(StreamSinkHeader, GenerateLogMessageToConsole) {
    const std::string app_id = "APP1";

    EXPECT_EQ("1970/01/01 00:00:00.000000          0 142 ECU1 APP1 CTID log warn V 0 []",
              lgr_sink->GenerateLogMessageToConsole(app_id, msg));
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
    all_log_levels["invalid"] =
        DLT_LOG_DEFAULT;  // since map key is unique, we need to test DLT_LOG_MAX in separate case

    for (auto const &x : all_log_levels) {
        EXPECT_EQ(x.first, ara::log::internal::GetLogLevelString(x.second));
    }
    EXPECT_EQ("invalid", ara::log::internal::GetLogLevelString(DLT_LOG_MAX));
}
