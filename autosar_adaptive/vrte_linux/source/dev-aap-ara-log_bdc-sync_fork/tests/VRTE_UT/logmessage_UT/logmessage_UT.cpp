//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/log/common.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstring>
#include <thread>

#include "ara/core/span.h"
#include "core/mocks/i_log_config_mock.h"
#include "core/mocks/i_log_stream_impl_mock.h"

#define private public
#include "core/log_message.h"
#undef private

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;

class LogMessage_UT : public ::testing::Test {};

TEST_F(LogMessage_UT, isActive) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};

    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(true));
    lm.UserLogInit();
    EXPECT_EQ(lm.isActive(), true);

    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(false));
    lm.UserLogInit();
    EXPECT_EQ(lm.isActive(), false);
}

TEST_F(LogMessage_UT, getLogBufferLength_bufferlength) {
    // Arrange
    std::uint16_t buffer_length = 500;
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.log_buf_len_ = buffer_length;

    // Act & Assert
    EXPECT_EQ(lm.getLogBufferLength(), buffer_length);
}

TEST_F(LogMessage_UT, UserLogMessageWriteStart) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};

    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(true));
    lm.UserLogMessageWriteStart();

    DltContext ctx;
    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(true));
    lm.UserLogMessageWriteStart(&ctx, DLT_LOG_INFO);
    EXPECT_EQ(lm.handle_, &ctx);
    EXPECT_EQ(lm.logLevel_, DLT_LOG_INFO);
}

TEST_F(LogMessage_UT, UserLogMessageGetLogMessage) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    char *buf;
    size_t buf_size;
    std::int32_t args_num;
    std::chrono::steady_clock::time_point steady_time;
    std::chrono::system_clock::time_point system_time;

    const char *str = "Test string";
    std::strncpy(lm.buffer_, str, sizeof(lm.buffer_));
    lm.buf_size_ = 20;
    lm.args_num_ = 1;

    EXPECT_TRUE(lm.UserLogMessageGetLogMessage(&buf, &buf_size, &args_num));

    EXPECT_STREQ(lm.buffer_, buf);
    EXPECT_EQ(lm.buf_size_, buf_size);
    EXPECT_EQ(lm.args_num_, args_num);
}

TEST_F(LogMessage_UT, UserLogMessageGetLogMessage_not_active) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    char *buf;
    size_t buf_size;
    std::int32_t args_num;
    std::chrono::steady_clock::time_point steady_time;
    std::chrono::system_clock::time_point system_time;

    const char *str = "Test string";
    std::strncpy(lm.buffer_, str, sizeof(lm.buffer_));
    lm.buf_size_ = 20;
    lm.args_num_ = 1;

    lm.isActive_ = false;

    EXPECT_FALSE(lm.UserLogMessageGetLogMessage(&buf, &buf_size, &args_num));
}

TEST_F(LogMessage_UT, UserLogInit) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};

    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(true));
    lm.UserLogInit();
    EXPECT_EQ(lm.log_buf_len_, kLogBufMaxMsgSize);

    EXPECT_EQ(setenv("DLT_LOG_MSG_BUF_LEN", "256", 1), 0);
    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(true));
    lm.UserLogInit();
    EXPECT_EQ(lm.log_buf_len_, 256);

    unsetenv("DLT_LOG_MSG_BUF_LEN");
}

TEST_F(LogMessage_UT, UserLogInit_env_long) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};

    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(true));
    lm.UserLogInit();
    EXPECT_EQ(lm.log_buf_len_, kLogBufMaxMsgSize);

    EXPECT_EQ(setenv("DLT_LOG_MSG_BUF_LEN", "500", 1), 0);
    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(true));
    lm.UserLogInit();
    EXPECT_EQ(lm.log_buf_len_, kLogBufMaxMsgSize);

    unsetenv("DLT_LOG_MSG_BUF_LEN");
}

TEST_F(LogMessage_UT, UserLogMessageWriteBool) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    lm.log_buf_len_ = 0x200;

    lm.UserLogMessageWriteBool(true);
}

TEST_F(LogMessage_UT, UserLogMessageWriteUint) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteUint8(8);
    lm.UserLogMessageWriteUint16(16);
    lm.UserLogMessageWriteUint32(32);
    lm.UserLogMessageWriteUint64(64);
}

TEST_F(LogMessage_UT, UserLogMessageWriteInt) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteInt8(-8);
    lm.UserLogMessageWriteInt16(-16);
    lm.UserLogMessageWriteInt32(-32);
    lm.UserLogMessageWriteInt64(-64);
}

TEST_F(LogMessage_UT, UserLogMessageWriteFloat) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteFloat32(32.32f);
    lm.UserLogMessageWriteFloat64(64.64);
}

TEST_F(LogMessage_UT, UserLogMessageWriteUtf8) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteUtf8String("Hello World \u270c \u2190 \u2191");

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.UserLogMessageWriteUtf8String("Hello World \u270c \u2190 \u2191");
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogMessageWriteRawFormatted) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    std::uint64_t data[10] = {1, 2, 3, 4};

    lm.UserLogMessageWriteRawFormatted(ara::core::as_bytes(ara::core::MakeSpan(data)).data(), sizeof(data));
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogMessageWriteRawFormatted_sizeOverUint16_t) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    std::uint64_t data[10] = {1, 2, 3, 4};

    EXPECT_THROW(
        lm.UserLogMessageWriteRawFormatted(ara::core::as_bytes(ara::core::MakeSpan(data)).data(), USHRT_MAX + 1),
        std::overflow_error);
}

TEST_F(LogMessage_UT, UserLogMessageWriteFormattedHex) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteUint8FormattedHex8(0xA);
    lm.UserLogMessageWriteUint16FormattedHex16(0xB);
    lm.UserLogMessageWriteUint32FormattedHex32(0xC);
    lm.UserLogMessageWriteUint64FormattedHex64(0xD);
}

TEST_F(LogMessage_UT, UserLogMessageWriteFormattedBin) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteUint8FormattedBin8(0x1);
    lm.UserLogMessageWriteUint16FormattedBin16(0x2);
}

// TODO: Uncomment the following 5 test-cases once undefined ref error is resolved
/*
TEST_F(LogMessage_UT, UserLogWriteData) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteData(1, 1, NULL);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);

    lm.log_buf_len_ = sizeof(decltype(1)) + sizeof(std::uint32_t);
    lm.UserLogWriteData(1, 1, NULL);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);
}

TEST_F(LogMessage_UT, UserLogWriteFormattedData) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteFormattedData(1u, DLT_FORMAT_DEFAULT, 1u);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);

    lm.log_buf_len_ = sizeof(decltype(1)) + sizeof(std::uint32_t);
    lm.UserLogWriteFormattedData(1u, DLT_FORMAT_DEFAULT, 1u);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);
}

TEST_F(LogMessage_UT, UserLogWriteFormattedData_lmsg_not_active) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = false;
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteFormattedData(1u, DLT_FORMAT_DEFAULT, 1u);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteFormattedData_different_dlt_type) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    lm.log_buf_len_ = 1000;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteFormattedData(1u, DLT_FORMAT_HEX64, 1u);
    EXPECT_EQ(lm.buf_size_, 8);
    EXPECT_EQ(lm.args_num_, 1);

    lm.UserLogWriteFormattedData(1u, DLT_FORMAT_BIN16, 1u);
    EXPECT_EQ(lm.buf_size_, 16);
    EXPECT_EQ(lm.args_num_, 2);

    lm.UserLogWriteFormattedData(1u, DLT_FORMAT_MAX, 1u);
    EXPECT_EQ(lm.buf_size_, 24);
    EXPECT_EQ(lm.args_num_, 3);
}

TEST_F(LogMessage_UT, UserLogWriteData_WithArg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    const bosch::vrte::log::VarInfo var_info1 = {"name", "unit", true};
    lm.UserLogWriteData(1, 1, &var_info1);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);

    lm.log_buf_len_ = sizeof(decltype(1)) + sizeof(std::uint32_t) + sizeof(std::uint16_t) + sizeof(std::uint16_t) +
                      static_cast<std::uint16_t>(strlen("name") + 1) + static_cast<std::uint16_t>(strlen("unit") + 1);

    lm.UserLogWriteData(1, 1, &var_info1);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);

    // To improve code coverage
    lm.isActive_ = false;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteData(1, 1, &var_info1);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);

    const bosch::vrte::log::VarInfo var_info2 = {NULL, NULL, false};
    lm.isActive_ = true;

    lm.UserLogWriteData(1, 1, &var_info2);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);
}
*/

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        NULL, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_truncate_by_one) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;
    std::string msg_pattern =
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message";

    // msg reduces size by 1
    std::string msg_reduce_size_by_one = msg_pattern;
    msg_reduce_size_by_one[2] = msg_reduce_size_by_one[2] | static_cast<char>(0x80);
    msg_reduce_size_by_one[2] = msg_reduce_size_by_one[2] | static_cast<char>(0x40);
    const char *msg_const_case_one = msg_reduce_size_by_one.c_str();

    lm.UserLogWriteUtf8StringData(msg_const_case_one, NULL, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_truncate_by_two) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;
    std::string msg_pattern =
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message";

    // msg reduces size by 2
    std::string msg_reduce_size_by_two = msg_pattern;
    msg_reduce_size_by_two[2] = static_cast<char>(0x80);
    msg_reduce_size_by_two[1] = msg_reduce_size_by_two[1] | static_cast<char>(0xe0);
    const char *msg_const_case_two = msg_reduce_size_by_two.c_str();

    lm.UserLogWriteUtf8StringData(msg_const_case_two, NULL, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_truncate_by_three) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;
    std::string msg_pattern =
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message";

    // msg reduces size by 3
    std::string msg_reduce_size_by_three = msg_pattern;
    msg_reduce_size_by_three[2] = static_cast<char>(0x80);
    msg_reduce_size_by_three[1] = static_cast<char>(0x0e);
    msg_reduce_size_by_three[0] = msg_reduce_size_by_three[0] | static_cast<char>(0xf0);
    const char *msg_const_case_three = msg_reduce_size_by_three.c_str();

    lm.UserLogWriteUtf8StringData(msg_const_case_three, NULL, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_no_truncate) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;
    std::string msg_pattern =
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message";

    std::string msg = msg_pattern;
    msg[2] = static_cast<char>(0x80);
    msg[1] = static_cast<char>(0x0e);
    msg[0] = msg[0] | static_cast<char>(0x0f);
    const char *msg_const = msg.c_str();

    lm.UserLogWriteUtf8StringData(msg_const, NULL, false);
    EXPECT_GT(lm.buf_size_, 0);
}


TEST_F(LogMessage_UT, UserLogMessageWriteBoolAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteBoolAttr(false, "bool_false");
    lm.UserLogMessageWriteBoolAttr(true, "bool_true");
}

TEST_F(LogMessage_UT, UserLogMessageWriteUintAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteUint8Attr(8, "ui8", "units");
    lm.UserLogMessageWriteUint16Attr(16, "ui16", "units");
    lm.UserLogMessageWriteUint32Attr(32, "ui32", "units");
    lm.UserLogMessageWriteUint64Attr(64, "ui64", "units");
}

TEST_F(LogMessage_UT, UserLogMessageWriteIntAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteInt8Attr(-8, "i8", "units");
    lm.UserLogMessageWriteInt16Attr(-16, "i16", "units");
    lm.UserLogMessageWriteInt32Attr(-32, "i32", "units");
    lm.UserLogMessageWriteInt64Attr(-64, "i64", "units");
}

TEST_F(LogMessage_UT, UserLogMessageWriteFloatAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteFloat32Attr(32.32f, "float", "units");
    lm.UserLogMessageWriteFloat64Attr(64.64, "double", "units");
}

TEST_F(LogMessage_UT, UserLogMessageWriteUtf8Attr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.UserLogMessageWriteUtf8StringAttr("Hello World \u270c \u2190 \u2191", "String");

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.UserLogMessageWriteUtf8StringAttr("Hello World \u270c \u2190 \u2191", "String");
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogMessageWriteRawFormattedAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;
    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    std::uint64_t data[10] = {1, 2, 3, 4};

    lm.UserLogMessageWriteRawFormattedAttr(ara::core::as_bytes(ara::core::MakeSpan(data)).data(), sizeof(data),
                                           "rawData");
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_WithArg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        "name", true);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);

    // To improve code coverage
    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        NULL, true);
    EXPECT_EQ(lm.args_num_, 2);

    lm.isActive_ = false;
    lm.args_num_ = 0;
    lm.buf_size_ = 0;

    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        "name", true);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteRawFormattedData_WithArg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.isActive_ = true;

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    const ara::core::Span<const ara::core::Byte> spanByte(byteArr);
    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), "Bytes", true);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);

    // To improve code coverage
    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), NULL, true);
    EXPECT_EQ(lm.args_num_, 2);

    lm.log_buf_len_ = 0;
    lm.args_num_ = 0;
    lm.buf_size_ = 0;

    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), "Bytes", true);
    EXPECT_EQ(lm.args_num_, 0);

    lm.log_buf_len_ = sizeof(std::uint32_t) + sizeof(std::uint16_t) + sizeof(std::uint16_t) + static_cast<std::uint16_t>(strlen("Bytes"));
    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), "Bytes", true);

    EXPECT_EQ(lm.args_num_, 0);

    lm.isActive_ = false;

    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), "Bytes", true);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);
}
