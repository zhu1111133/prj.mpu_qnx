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

#include "LogMessageMock.h"
#include "LogStreamStub.h"
#include "RingBufferMock.h"
#include "core/mocks/i_log_config_mock.h"
#include "interface/mocks/i_logger_mock.h"
#include "mocks/i_log_channel_mock.h"

using namespace ara::log;
using namespace bosch::vrte::log;

#define private public
#include "core/log_stream_impl.h"
#undef private

using namespace bosch::vrte::log;
using ::testing::_;
using ::testing::Return;

class LogStreamImpl_UT : public ::testing::Test {
   public:
    LogMessageMockWrapper logmessage_;
};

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
