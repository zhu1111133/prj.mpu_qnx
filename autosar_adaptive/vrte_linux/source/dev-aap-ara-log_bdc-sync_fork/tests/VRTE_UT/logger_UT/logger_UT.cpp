//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include <ara/log/logger.h>

#include "core/log_channel.h"
#undef private

#include "LogStreamStub.h"
#include "core/log_message_data.h"
#include "core/matcher_operators.h"
#include "interface/mocks/i_logger_mock.h"
#include "mocks/i_log_channel_mock.h"
#include "mocks/i_log_factory_mock.h"
#include "mocks/i_log_sink_mock.h"

using namespace ara::log;
using namespace bosch::vrte::log;

using testing::_;
using testing::ByMove;
using testing::Return;
using testing::ReturnRef;

TEST(Logger_UT, IsEnabled) {
    LogChannelMock lc;
    Logger lgr{&lc};

    EXPECT_CALL(lc, IsEnabled(LogLevel::kOff)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kOff);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kFatal)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kFatal);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kError)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kError);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kWarn)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kWarn);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kInfo)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kInfo);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kDebug)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kDebug);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kVerbose)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kVerbose);
}

TEST(LogChannel_UT, IsEnabled_debug) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};

    EXPECT_EQ(lgr->IsEnabled(LogLevel::kOff), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kFatal), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kError), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kWarn), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kInfo), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kDebug), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kVerbose), false);

    delete lgr;
}

TEST(LogChannel_UT, IsEnabled_info) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kError}};

    EXPECT_EQ(lgr->IsEnabled(LogLevel::kOff), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kFatal), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kError), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kWarn), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kInfo), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kDebug), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kVerbose), false);

    delete lgr;
}

TEST(LogChannel_UT, IsEnabled_off) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kOff}};

    EXPECT_EQ(lgr->IsEnabled(LogLevel::kOff), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kFatal), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kError), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kWarn), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kInfo), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kDebug), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kVerbose), false);

    delete lgr;
}

TEST(Logger_UT, CreateLogStream) {
    LogChannelMock lc;
    Logger lgr{&lc};

    EXPECT_CALL(lc, Log(LogLevel::kFatal)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogFatal();

    EXPECT_CALL(lc, Log(LogLevel::kError)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogError();

    EXPECT_CALL(lc, Log(LogLevel::kWarn)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogWarn();

    EXPECT_CALL(lc, Log(LogLevel::kInfo)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogInfo();

    EXPECT_CALL(lc, Log(LogLevel::kDebug)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogDebug();

    EXPECT_CALL(lc, Log(LogLevel::kVerbose)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogVerbose();
}

TEST(Logger_UT, GetId) {
    LogChannelMock lc;
    Logger lgr{&lc};

    EXPECT_CALL(lc, GetId).Times(1);
    lgr.GetId();
}

TEST(Common_UT, StringStream) {
    std::stringstream ssObj_Off, ssObj_fatal, ssObj_error, ssObj_warn, ssObj_info, ssObj_debug, ssObj_verbose;
    ssObj_Off << LogLevel::kOff;
    EXPECT_EQ(ssObj_Off.str(), "Off");

    ssObj_fatal << LogLevel::kFatal;
    EXPECT_EQ(ssObj_fatal.str(), "Fatal");

    ssObj_error << LogLevel::kError;
    EXPECT_EQ(ssObj_error.str(), "Error");

    ssObj_warn << LogLevel::kWarn;
    EXPECT_EQ(ssObj_warn.str(), "Warn");

    ssObj_info << LogLevel::kInfo;
    EXPECT_EQ(ssObj_info.str(), "Info");

    ssObj_debug << LogLevel::kDebug;
    EXPECT_EQ(ssObj_debug.str(), "Debug");

    ssObj_verbose << LogLevel::kVerbose;
    EXPECT_EQ(ssObj_verbose.str(), "Verbose");
}

TEST(Common_UT, StringStream_invalid) {
    std::stringstream ss;
    ss << static_cast<LogLevel>(80);
    EXPECT_EQ(ss.str(), "Invalid log level");
}

TEST(LogChannel_UT, GetId) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetId(), "LOG1");

    delete lgr;
}

TEST(Logger_UT, GetContext) {
    LogChannelMock lc;
    Logger lgr{&lc};

    EXPECT_CALL(lc, GetContext).Times(1);
    lgr.GetContext();
}

TEST(LogChannel_UT, GetContext) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_NE(lgr->GetContext(), nullptr);

    delete lgr;
}

TEST(LogChannel_UT, SetConsoleLogLevel_ConsoleLogLevelIsSetSuccessfully) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kInfo);
    lgr->SetConsoleLogLevel(LogLevel::kWarn);
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kWarn);
    lgr->SetConsoleLogLevel(LogLevel::kDebug);
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kDebug);

    delete lgr;
}

TEST(LogChannel_UT, SetRemoteLogLevel_RemoteLogLevelIsSetSuccessfully) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo, LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kInfo);
    lgr->SetRemoteLogLevel(LogLevel::kWarn);
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kWarn);
    lgr->SetRemoteLogLevel(LogLevel::kDebug);
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kDebug);

    delete lgr;
}

TEST(LogChannel_UT, GetConsoleLogLevel_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kInfo);

    lgr->console_level_ = LogLevel::kWarn;
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kWarn);

    lgr->console_level_ = LogLevel::kDebug;
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kDebug);

    delete lgr;
}

TEST(LogChannel_UT, GetRemoteLogLevel_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo, LogLevel::kInfo}};
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kInfo);

    lgr->remote_level_ = LogLevel::kWarn;
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kWarn);

    lgr->remote_level_ = LogLevel::kDebug;
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kDebug);

    delete lgr;
}

TEST(LogChannel_UT, ReserveMcnt) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    for (int i = 0; i < 300; i++) {
        auto mcnt = lgr->ReserveMcnt();
        EXPECT_EQ(mcnt, i % 256);
    }

    delete lgr;
}

TEST(LogChannel_UT, GetSink) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};
    auto sink = std::make_shared<LogSinkMock>();
    lgr->setSink(sink);

    auto sink_chain = lgr->GetSink();
    EXPECT_EQ(sink_chain, sink);

    delete lgr;
}

TEST(LogChannel_UT, GetIsRegistered) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};
    lgr->is_registered_ = true;

    auto ir = lgr->IsRegistered();
    EXPECT_TRUE(ir);

    delete lgr;
}

TEST(LogChannel_UT, SetIsRegistered) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    lgr->SetRegistered(true);
    EXPECT_TRUE(lgr->is_registered_);

    delete lgr;
}

TEST(LogChannel_UT, dtor_not_registered) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};
    lgr->is_registered_ = false;
    delete lgr;
}

TEST(LogChannel_UT, GetLogger) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    auto lgr_m = new LoggerMock{};

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1).WillOnce(Return(ByMove(std::unique_ptr<ILogger>(lgr_m))));
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(&lgr->GetLogger(), lgr_m);

    delete lgr;
}

TEST(LogChannel_UT, IsRegistered) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    auto lgr_m = new LoggerMock{};

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1).WillOnce(Return(ByMove(std::unique_ptr<ILogger>(lgr_m))));
    auto lgr = new LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_FALSE(lgr->IsRegistered());
    lgr->SetRegistered(true);
    EXPECT_TRUE(lgr->IsRegistered());
    lgr->SetRegistered(false);
    EXPECT_FALSE(lgr->IsRegistered());

    delete lgr;
}

TEST(LogChannel_UT, GetDesc) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new LogChannel{lfs, "LOG1", "desc", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetDesc(), "desc");

    delete lgr;
}

TEST(LogChannel_UT, Log) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    EXPECT_CALL(*lf, CreateLogStream(_, LogLevel::kInfo))
        .Times(1)
        .WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    auto lgr = new LogChannel{lfs, "LOG1", "desc", LogChannelLevel{LogLevel::kInfo}};
    lgr->Log(LogLevel::kInfo);

    delete lgr;
}
