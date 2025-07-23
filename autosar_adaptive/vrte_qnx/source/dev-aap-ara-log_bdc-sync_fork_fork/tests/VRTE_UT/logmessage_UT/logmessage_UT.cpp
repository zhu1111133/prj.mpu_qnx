//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <ara/log/common.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <cstring>
#include <thread>
#include <ara/core/span.h>
#include "core/mocks/i_log_config_mock.h"
#include "core/mocks/i_log_stream_impl_mock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/log_message.h"
#undef private

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;
using testing::HasSubstr;
using testing::internal::CaptureStderr;
using testing::internal::GetCapturedStderr;

class LogMessage_UT : public ::testing::Test {};

/// @brief LogMessage class Unit-Tests
///
/// @page LogMessageUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogMessage_UT
///    :id: TS_UT_LogMessage
///    :status: accepted
///    :tests: SC_LOG_MSG_PARSER
///    :satisfied_by: UT_TESTFILE_LOGMESSAGE
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogMessage` class and its members are validated for the logical correctness of their implementation.
///    - The instance of LogMessage is created and checked for the activeness and the length of the buffer.
///    - The generated console logs are then captured and validated for correctness according to the expected log message string.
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

namespace log_message_ut {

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

TEST_F(LogMessage_UT, getCurrentMsgBufferSize_buffersize) {
    // Arrange
    size_t buffer_size = 500;
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.buf_size_ = buffer_size;

    // Act & Assert
    EXPECT_EQ(lm.getCurrentMsgBufferSize(), buffer_size);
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
    EXPECT_EQ(lm.log_level_, DLT_LOG_INFO);
}

TEST_F(LogMessage_UT, UserLogMessageGetLogMessage) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
    char *buf;
    size_t buf_size;
    std::uint8_t args_num;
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
    lm.is_active_ = true;
    char *buf;
    size_t buf_size;
    std::uint8_t args_num;
    std::chrono::steady_clock::time_point steady_time;
    std::chrono::system_clock::time_point system_time;

    const char *str = "Test string";
    std::strncpy(lm.buffer_, str, sizeof(lm.buffer_));
    lm.buf_size_ = 20;
    lm.args_num_ = 1;

    lm.is_active_ = false;

    EXPECT_FALSE(lm.UserLogMessageGetLogMessage(&buf, &buf_size, &args_num));
}

TEST_F(LogMessage_UT, UserLogMessageGetLogMessage_Failed_nullptrargs) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    char *buf = nullptr;
    size_t buf_size = 0;
    std::uint8_t args_num = 0;

    EXPECT_FALSE(lm.UserLogMessageGetLogMessage(nullptr, &buf_size, &args_num));
    EXPECT_FALSE(lm.UserLogMessageGetLogMessage(&buf, nullptr, &args_num));
    EXPECT_FALSE(lm.UserLogMessageGetLogMessage(&buf, &buf_size, nullptr));
}

TEST_F(LogMessage_UT, WriteNameUnitInfoIntoBuffer_Failed_nullptrargs) {
    // Arrange
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    CaptureStderr();

    // Act
    lm.WriteNameUnitInfoIntoBuffer(nullptr, 0U, 0U);

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr("get argument failed since pointer is nullptr."));
}

TEST_F(LogMessage_UT, UserLogInit) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};

    EXPECT_CALL(lsm, isActive()).Times(1).WillOnce(Return(true));
    lm.UserLogInit();
    EXPECT_EQ(lm.log_buf_len_, kLogBufMaxMsgSize);
}

TEST_F(LogMessage_UT, UserLogMessageWriteBool) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
    lm.log_buf_len_ = 0x200;

    lm.UserLogMessageWriteBool(true);
}

TEST_F(LogMessage_UT, UserLogMessageWriteUint) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteUint8(8);
    lm.UserLogMessageWriteUint16(16);
    lm.UserLogMessageWriteUint32(32);
    lm.UserLogMessageWriteUint64(64);
}

TEST_F(LogMessage_UT, UserLogMessageWriteInt) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteInt8(-8);
    lm.UserLogMessageWriteInt16(-16);
    lm.UserLogMessageWriteInt32(-32);
    lm.UserLogMessageWriteInt64(-64);
}

TEST_F(LogMessage_UT, UserLogMessageWriteFloat) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteFloat32(32.32f);
    lm.UserLogMessageWriteFloat64(64.64);
}

TEST_F(LogMessage_UT, UserLogMessageWriteUtf8) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteUtf8String("Hello World \u270c \u2190 \u2191");

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.UserLogMessageWriteUtf8String("Hello World \u270c \u2190 \u2191");
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogMessageWriteUtf8_OverloadLength_Success) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteUtf8String("Hello World \u270c \u2190 \u2191", 16);

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.UserLogMessageWriteUtf8String("Hello World \u270c \u2190 \u2191", 16);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogMessageWriteRawFormatted) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    std::uint64_t data[10] = {1, 2, 3, 4};

    lm.UserLogMessageWriteRawFormatted(ara::core::as_bytes(ara::core::MakeSpan(data)).data(), sizeof(data));
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogMessageWriteRawFormatted_sizeOverUint16_t) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    std::uint64_t data[10] = {1, 2, 3, 4};
    lm.UserLogMessageWriteRawFormatted(ara::core::as_bytes(ara::core::MakeSpan(data)).data(), USHRT_MAX + 1);
}

TEST_F(LogMessage_UT, UserLogMessageWriteFormattedHex) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteUint8FormattedHex8(0xA);
    lm.UserLogMessageWriteUint16FormattedHex16(0xB);
    lm.UserLogMessageWriteUint32FormattedHex32(0xC);
    lm.UserLogMessageWriteUint64FormattedHex64(0xD);
}

TEST_F(LogMessage_UT, UserLogMessageWriteFormattedBin) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteUint8FormattedBin8(0x1);
    lm.UserLogMessageWriteUint16FormattedBin16(0x2);
}


TEST_F(LogMessage_UT, UserLogWriteData) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteData(1, 1, nullptr);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);

    lm.log_buf_len_ = sizeof(decltype(1)) + sizeof(std::uint32_t);
    lm.UserLogWriteData(1, 1, nullptr);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);

    testing::internal::CaptureStderr();
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 100;
    lm.UserLogWriteData(1, 1, nullptr);

    lm.log_buf_len_ = 100;
    lm.buf_size_ = 96;
    lm.UserLogWriteData(1, 1, nullptr);

    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because data size exceeded the max-size of the buffer. max-size:") != std::string::npos);
    ASSERT_TRUE(capture.find("Skipped function because only verbose mode is supported now, and verbose mode requires type_info to be set.") != std::string::npos);
}

TEST_F(LogMessage_UT, UserLogWriteFormattedData) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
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

    testing::internal::CaptureStderr();
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 100;
    lm.UserLogWriteFormattedData(1u, DLT_FORMAT_DEFAULT, 1u);
    lm.log_buf_len_ = 100;
    lm.buf_size_ = 96;
    lm.UserLogWriteFormattedData(1u, DLT_FORMAT_DEFAULT, 1u);

    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because data size exceeded the max-size of the buffer. max-size:") != std::string::npos);
    ASSERT_TRUE(capture.find("Skipped function because only verbose mode is supported now, and verbose mode requires type_info to be set.") != std::string::npos);
}

TEST_F(LogMessage_UT, UserLogWriteFormattedData_lmsg_not_active) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = false;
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
    lm.is_active_ = true;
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
    lm.is_active_ = true;
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    const bosch::vrte::log::VarInfo var_info1 = {"name", "unit", true};
    lm.UserLogWriteData(1, 1, &var_info1);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);

    lm.log_buf_len_ = static_cast<std::uint16_t>(sizeof(decltype(1)) + sizeof(std::uint32_t) + sizeof(std::uint16_t) + sizeof(std::uint16_t) +
                      strnlen("name", 4) + 1 + strnlen("unit", 4) + 1);

    lm.UserLogWriteData(1, 1, &var_info1);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);

    // To improve code coverage
    lm.is_active_ = false;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteData(1, 1, &var_info1);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);

    const bosch::vrte::log::VarInfo var_info2 = {nullptr, nullptr, false};
    lm.is_active_ = true;

    lm.UserLogWriteData(1, 1, &var_info2);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);
}

TEST_F(LogMessage_UT, UserLogWriteData_NameSizeOver_GetErrMsg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    std::ostringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65536) << "Name";
    char name[65544]{0};
    strcpy(name, ss.str().c_str());

    const bosch::vrte::log::VarInfo var_info1{name, nullptr, true};

    testing::internal::CaptureStderr();
    lm.UserLogWriteData(1, 1, &var_info1);
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because only verbose mode is supported now, and verbose mode requires type_info to be set.") != std::string::npos);
}

TEST_F(LogMessage_UT, UserLogWriteData_UnitSizeOver_GetErrMsg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
    lm.log_buf_len_ = sizeof(decltype(1));
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    std::ostringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65536) << "Unit";
    char unit[65544]{0};
    strcpy(unit, ss.str().c_str());

    const bosch::vrte::log::VarInfo var_info1{nullptr, unit, true};

    testing::internal::CaptureStderr();
    lm.UserLogWriteData(1, 1, &var_info1);
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because only verbose mode is supported now, and verbose mode requires type_info to be set.") != std::string::npos);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        nullptr, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_ValueSizeUint16Over_GetErrMsg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 44;
    lm.args_num_ = 1;

    testing::internal::CaptureStderr();
    std::stringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65536) << "value";

    lm.UserLogWriteUtf8StringData(ss.str().c_str(), nullptr, false);
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because buffer is full.") != std::string::npos);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_WithVarInfo_NameLenSizeOver_GetErrMsg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    testing::internal::CaptureStderr();
    std::stringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65536) << "Name";

    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        ss.str().c_str(), true);
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because data size exceeded the max-size of the buffer. max-size:") != std::string::npos);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_BufferFull_GetErrMsg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 44;
    lm.args_num_ = 0;

    testing::internal::CaptureStderr();
    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        nullptr, false);
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because buffer is full.") != std::string::npos);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_TrancateMsgSizeEqualBufferSize_EmptyBuffer) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 3;
    lm.args_num_ = 1;

    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        nullptr, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_WithVarInfo_Success) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        nullptr, true);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_OverloadLength_Success) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    lm.UserLogWriteUtf8StringData(
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message",
        nullptr, false, 16);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_not_enough_space) {
    testing::internal::CaptureStderr();
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = 45;
    lm.buf_size_ = 40;
    lm.args_num_ = 0;
    std::string msg_pattern =
        "soooooooooooooooooooooooooo loooooooooooooooooong\
            way longer than the truncation warning message";

    // msg reduces size by 1
    std::string msg_reduce_size_by_one = msg_pattern;
    msg_reduce_size_by_one[2] = msg_reduce_size_by_one[2] | static_cast<char>(0x80);
    msg_reduce_size_by_one[2] = msg_reduce_size_by_one[2] | static_cast<char>(0x40);
    const char *msg_const_case_one = msg_reduce_size_by_one.c_str();

    lm.UserLogWriteUtf8StringData(msg_const_case_one, nullptr, false);
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because data size exceeded the max-size of the buffer. max-size:") != std::string::npos);

}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_truncate_by_one) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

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

    lm.UserLogWriteUtf8StringData(msg_const_case_one, nullptr, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_truncate_by_two) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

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

    lm.UserLogWriteUtf8StringData(msg_const_case_two, nullptr, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_truncate_by_three) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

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

    lm.UserLogWriteUtf8StringData(msg_const_case_three, nullptr, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteUtf8StringData_no_truncate) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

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

    lm.UserLogWriteUtf8StringData(msg_const, nullptr, false);
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, CalcTruncatedSize) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
    // Act and Assert
    ASSERT_TRUE(lm.CalcTruncatedSize("test", 0) == 0);
}

TEST_F(LogMessage_UT, UserLogMessageWriteBoolAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteBoolAttr(false, "bool_false");
    lm.UserLogMessageWriteBoolAttr(true, "bool_true");
}

TEST_F(LogMessage_UT, UserLogMessageWriteUintAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteUint8Attr(8, "ui8", "units");
    lm.UserLogMessageWriteUint16Attr(16, "ui16", "units");
    lm.UserLogMessageWriteUint32Attr(32, "ui32", "units");
    lm.UserLogMessageWriteUint64Attr(64, "ui64", "units");
}

TEST_F(LogMessage_UT, UserLogMessageWriteIntAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteInt8Attr(-8, "i8", "units");
    lm.UserLogMessageWriteInt16Attr(-16, "i16", "units");
    lm.UserLogMessageWriteInt32Attr(-32, "i32", "units");
    lm.UserLogMessageWriteInt64Attr(-64, "i64", "units");
}

TEST_F(LogMessage_UT, UserLogMessageWriteFloatAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteFloat32Attr(32.32f, "float", "units");
    lm.UserLogMessageWriteFloat64Attr(64.64, "double", "units");
}

TEST_F(LogMessage_UT, UserLogMessageWriteUtf8Attr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.UserLogMessageWriteUtf8StringAttr("Hello World \u270c \u2190 \u2191", "String");

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.UserLogMessageWriteUtf8StringAttr("Hello World \u270c \u2190 \u2191", "String");
    EXPECT_GT(lm.buf_size_, 0);
}

TEST_F(LogMessage_UT, UserLogMessageWriteRawFormattedAttr) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;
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
    lm.is_active_ = true;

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
        nullptr, true);
    EXPECT_EQ(lm.args_num_, 2);

    lm.is_active_ = false;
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
    lm.is_active_ = true;

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    const ara::core::Span<const ara::core::Byte> spanByte(byteArr);
    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), "Bytes", true);
    EXPECT_GT(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 1);

    // To improve code coverage
    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), nullptr, true);
    EXPECT_EQ(lm.args_num_, 2);

    lm.log_buf_len_ = 0;
    lm.args_num_ = 0;
    lm.buf_size_ = 0;

    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), "Bytes", true);
    EXPECT_EQ(lm.args_num_, 0);

    lm.log_buf_len_ = static_cast<std::uint16_t>(sizeof(std::uint32_t) + sizeof(std::uint16_t) + sizeof(std::uint16_t) + strnlen("Bytes", 5));
    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), "Bytes", true);

    EXPECT_EQ(lm.args_num_, 0);

    lm.is_active_ = false;

    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), "Bytes", true);
    EXPECT_EQ(lm.buf_size_, 0);
    EXPECT_EQ(lm.args_num_, 0);
}

TEST_F(LogMessage_UT, UserLogWriteRawFormattedData_NameSizeOver_GetErrMsg) {
    LogStreamImplMock lsm{};
    LogMessage lm{&lsm};
    lm.is_active_ = true;

    lm.log_buf_len_ = DLT_USER_BUF_MAX_SIZE;
    lm.buf_size_ = 0;
    lm.args_num_ = 0;

    testing::internal::CaptureStderr();
    std::ostringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65536) << "Name";

    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    const ara::core::Span<const ara::core::Byte> spanByte(byteArr);
    lm.UserLogWriteRawFormattedData(spanByte.data(), spanByte.size(), ss.str().c_str(), true);
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Skipped function because only verbose mode is supported now, and verbose mode requires type_info to be set.") != std::string::npos);

}

} //namespace log_message_ut
