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
#include "RingBufferMock.h"
#include "core/mocks/i_log_config_mock.h"
#include "interface/mocks/i_logger_mock.h"
#include "mocks/i_log_channel_mock.h"
#include "LogMessageMock.h"
#include "LogStreamStub.h"
#include "core/log_manager.h"
EXCLUDE_COVERAGE_END

using namespace ara::log;
using namespace bosch::vrte::log;

#define private public
#include "core/log_stream_impl.h"
#undef private

using namespace bosch::vrte::log;
using ::testing::_;
using ::testing::Return;

/// @brief LogStreamImpl class Unit-Tests
///
/// @page LogStreamImplUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogStreamImpl_UT
///    :id: TS_UT_LogStreamImpl
///    :status: accepted
///    :tests: SC_LOG_MSG_PARSER
///    :satisfied_by: UT_TESTFILE_LOGSTREAM_IMPL
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogStreamImpl` class and its members are validated for the logical correctness of their implementation.
///    - Check the implemenation of LogStreamImpl and its various return values.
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

class LogStreamImpl_UT : public ::testing::Test {
   public:
    LogMessageMockWrapper logmessage_;
};

namespace logstreamimpl_ut {

TEST_F(LogStreamImpl_UT, isActive_True_LoggerIsEnabled) {
    // Arrange
    LogChannelMock lgrim{};
    DltContext ctxt;

    EXPECT_CALL(lgrim, GetContext()).Times(1).WillOnce(Return(&ctxt));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart(_, _)).Times(1);
    LogStreamImpl lsi{LogLevel::kInfo, &lgrim};

    EXPECT_CALL(lgrim, IsEnabled(LogLevel::kInfo)).Times(1).WillOnce(Return(true));

    // Act & Assert
    EXPECT_TRUE(lsi.isActive());
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(1).WillRepeatedly(Return(0));
}

TEST_F(LogStreamImpl_UT, dtor) {
    LogChannelMock lgrim{};
    DltContext ctxt;

    EXPECT_CALL(lgrim, GetContext()).Times(1).WillOnce(Return(&ctxt));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart(_, _)).Times(1);
    auto lsi = new LogStreamImpl{LogLevel::kInfo, &lgrim};

    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(1).WillRepeatedly(Return(0));
    delete lsi;
}

TEST_F(LogStreamImpl_UT, flush) {
    LogChannelMock lgrim{};
    DltContext ctxt;

    EXPECT_CALL(lgrim, GetContext()).Times(1).WillOnce(Return(&ctxt));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart(_, _)).Times(1);
    auto lsi = new LogStreamImpl{LogLevel::kInfo, &lgrim};

    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteStart()).Times(1);

    lsi->Flush();
    delete lsi;
}

TEST_F(LogStreamImpl_UT, operator_output_filter_nullptr) {
    LogChannelMock lc{};
    LogStreamImpl ls{LogLevel::kInfo, &lc};

    EXPECT_CALL(logmessage_.get(), UserLogMessageWriteUtf8String(_)).Times(0);

    ls << static_cast<const char*>(nullptr);
    ls.Flush();
}

TEST_F(LogStreamImpl_UT, dispatchMsg_UserLogMessageGetLogMessage_Fail) {
    LogChannelMock lc{};
    LogStreamImpl ls{LogLevel::kInfo, &lc};
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).WillRepeatedly(Return(1));
    EXPECT_CALL(logmessage_.get(), UserLogMessageGetLogMessage(_, _, _)).WillRepeatedly(Return(false));

    ls.dispatchMsg();
    SUCCEED();
}

TEST_F(LogStreamImpl_UT, dispatchMsg_UserLogMessageGetLogMessage_Success) {
    LogChannelMock lc{};
    LogStreamImpl ls{LogLevel::kInfo, &lc};
    EXPECT_CALL(logmessage_.get(), getLogBufferLength()).WillRepeatedly(Return(1));
    EXPECT_CALL(logmessage_.get(), UserLogMessageGetLogMessage(_, _, _)).WillRepeatedly(Return(true));

    auto& lm = bosch::vrte::log::GetLogManager();
		lm.Deinitialize();

    ls.dispatchMsg();
    SUCCEED();
}

TEST_F(LogStreamImpl_UT, OperatorOutput_TooBigValue_Success) {
    LogChannelMock lc{};
    LogStreamImpl ls{LogLevel::kInfo, &lc};

    std::ostringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65536) << "Value";

    ls << ara::core::StringView{ss.str().c_str()};
    ls.Flush();
}

} //namespace logstreamimpl_ut
