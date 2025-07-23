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
#include "LogStreamStub.h"
#include "mocks/i_log_channel_mock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/log_message_data.h"
#undef private

using namespace bosch::vrte::log;
using ara::log::LogLevel;

using ::testing::_;
using ::testing::Return;

/// @brief LogMessageData class Unit-Tests
///
/// @page LogMessageDataUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogMessageData_UT
///    :id: TS_UT_LogMessageData_UT
///    :status: accepted
///    :tests: SC_LOG_MSG_PARSER
///    :satisfied_by: UT_TESTFILE_LOGMESSAGEDATA
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogMessageData` class and its methods are validated for the logical correctness of their implementation.
///    - The correctness of LogMessageData is checked with its various parameters like loglever, buffer, buffer size etc.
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

class LogMessageData_UT : public ::testing::Test {
   public:
    LogMessageData_UT() {
        /* Use UTC for localtime */
        setenv("TZ", "UTC", 1);
    }

    std::string cxtId = "LOG1";
    DltLogLevelType logLevel = static_cast<DltLogLevelType>(LogLevel::kWarn);
    char buffer[20] = "Test message";
    size_t bufSize = 20;
    std::uint8_t argsNum = 1;
    std::chrono::steady_clock::time_point steadyTime = std::chrono::steady_clock::now();
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
};

namespace log_messagedata_ut {
TEST_F(LogMessageData_UT, SetLogMessageData) {
    LogMessageData lmd{};
    LogChannelMock lgr{};

    lmd.SetLogMessageData(&lgr, logLevel, buffer, bufSize, argsNum, steadyTime, systemTime);
    EXPECT_EQ(&lgr, lmd.logger_);
    EXPECT_EQ(logLevel, lmd.log_level_);
    EXPECT_STREQ(buffer, lmd.buffer_);
    EXPECT_EQ(bufSize, lmd.buf_size_);
    EXPECT_EQ(argsNum, lmd.args_num_);
    EXPECT_EQ(steadyTime.time_since_epoch().count(), lmd.steady_time_.time_since_epoch().count());
    EXPECT_EQ(systemTime.time_since_epoch().count(), lmd.system_time_.time_since_epoch().count());
}

TEST_F(LogMessageData_UT, SetLogMessageData_no_buffer) {
    LogMessageData lmd{};
    LogChannelMock lgr{};

    lmd.SetLogMessageData(&lgr, logLevel, nullptr, bufSize, argsNum, steadyTime, systemTime);
    EXPECT_EQ(&lgr, lmd.logger_);
    EXPECT_EQ(logLevel, lmd.log_level_);
    EXPECT_EQ(bufSize, lmd.buf_size_);
    EXPECT_EQ(argsNum, lmd.args_num_);
    EXPECT_EQ(steadyTime.time_since_epoch().count(), lmd.steady_time_.time_since_epoch().count());
    EXPECT_EQ(systemTime.time_since_epoch().count(), lmd.system_time_.time_since_epoch().count());
}

TEST_F(LogMessageData_UT, SetLogMessageData_CopiesUptoSourceBufSize_SourceBufSizeLessThanDestinationBufSize) {
    // Arrange
    LogMessageData lmd{};
    const size_t src_size = 100;
    char src_buf[src_size];
    std::memset(src_buf, 'A', src_size);

    // Act
    lmd.SetLogMessageData(nullptr, logLevel, src_buf, src_size, argsNum, steadyTime, systemTime);

    // Assert
    EXPECT_EQ(lmd.buf_size_, src_size);

    // Verify that the first src_size bytes of buffer are equal to the first src_size bytes of src_buf
    EXPECT_TRUE(std::memcmp(lmd.buffer_, src_buf, src_size) == 0);

    // Verify that the remaining bytes of buffer are zeroed out
    EXPECT_TRUE(std::memcmp(lmd.buffer_ + src_size, std::string(ara::log::kLogBufMaxMsgSize - src_size, '\0').c_str(),
                            ara::log::kLogBufMaxMsgSize - src_size) == 0);
}

TEST_F(LogMessageData_UT, SetLogMessageData_CopiesUptoDestBufSize_SourceBufSizeGreaterThanDestinationBufSize) {
    // Arrange
    LogMessageData lmd{};
    const size_t extra_size = 100;
    const size_t src_size = ara::log::kLogBufMaxMsgSize + extra_size;
    char src_buf[src_size];
    std::memset(src_buf, 'A', src_size);

    // Act
    lmd.SetLogMessageData(nullptr, logLevel, src_buf, src_size, argsNum, steadyTime, systemTime);

    // Assert
    EXPECT_EQ(lmd.buf_size_, ara::log::kLogBufMaxMsgSize);

    // Verify that only the first 300 bytes are copied
    EXPECT_TRUE(std::memcmp(lmd.buffer_, src_buf, ara::log::kLogBufMaxMsgSize) == 0);
}

} //namespace log_messagedata_ut
