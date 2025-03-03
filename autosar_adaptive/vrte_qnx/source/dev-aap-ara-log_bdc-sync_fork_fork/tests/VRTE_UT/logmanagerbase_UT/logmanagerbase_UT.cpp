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

#include "core/log_level_conversion.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/log/common.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <unordered_map>

#include "LogSemaphoreMock.h"
#include "LogStreamStub.h"
#include "RemoteSinkMock.h"
#include "RingBufferMock.h"
#include "core/config.h"
#include "core/log_channel.h"
#include "core/mocks/i_log_buffer_mock.h"
#include "core/mocks/i_log_channel_config_mock.h"
#include "core/mocks/i_log_config_mock.h"
#include "core/mocks/i_log_consumer_mock.h"
#include "core/mocks/i_log_receiver_mock.h"
#include "interface/mocks/i_logger_mock.h"
#include "mocks/i_log_channel_mock.h"
#include "mocks/i_log_factory_mock.h"
#include "mocks/i_log_sink_mock.h"
EXCLUDE_COVERAGE_END
#define private public
#include "core/log_manager_base.h"
#undef private


using namespace ara::core;
using namespace ara::log;
using namespace bosch::vrte::log;
using namespace bosch::vrte::log::core;

using testing::_;
using testing::ByMove;
using testing::HasSubstr;
using testing::Invoke;
using testing::Return;
using testing::ReturnRefOfCopy;
using testing::internal::CaptureStderr;
using testing::internal::GetCapturedStderr;
using LogManagerTest = LogManagerBase<LogConfigMock>;

// Example of GetLogManager for LogConfigMock
LogManagerBase<LogConfigMock>& GetLogManager() {
    static LogManagerBase<LogConfigMock> instance;
    return instance;
}

/// @brief LogManagerBase class Unit-Tests
///
/// @page LogManagerBaseUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogManagerBase_UT
///    :id: TS_UT_LogManagerBase
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_LOGMANAGERBASE
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogManagerBase` class and its methods are validated for the logical correctness of their implementation.
///    - A wrapper Argument object with the user-supplied arguments is created using the ``ara::log::Arg()`` API.
///    - The result Argument object's contents are then logged via the Stream Operator overload for the Argument type.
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

class LogManagerBase_UT : public ::testing::Test {
   protected:
    void SetUp() override {
        cfg_ = std::make_unique<LogConfigMock>();
        lm_ = std::make_unique<LogManagerTest>();
        /// @todo: After dynamic allocation has been completely deprecated,
        /// check whether this line and the corresponding function can be removed
        // SetUpConfigDefaultExpectations();
    }

    void TearDown() override {
        cfg_.reset();
        lm_.reset();
    }

    const std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>&
    GetAllLogChannelDefaultConfig(LogMode mode) {
        res.clear();
        res.emplace(mode, nullptr);
        return res;
    }

    void SetUpConfigDefaultExpectations() {
        ON_CALL(*cfg_, GetAllLogChannelConfig)
            .WillByDefault(ReturnRefOfCopy(GetAllLogChannelDefaultConfig(kLogDefaultChannelLogMode)));
        ON_CALL(*cfg_, GetDisableLogging).WillByDefault(Return(Result<bool>(false)));
        ON_CALL(*cfg_, GetLibQueueSize).WillByDefault(Return(Result<std::uint32_t>(100)));
        ON_CALL(*cfg_, GetApplicationId).WillByDefault(Return(Result<StringView>("TEST")));
        ON_CALL(*cfg_, GetApplicationDescription).WillByDefault(Return(Result<StringView>("App Description")));
        ON_CALL(*cfg_, IsConsoleUsed).WillByDefault(Return(false));
        ON_CALL(*cfg_, IsDLTDUsed).WillByDefault(Return(false));
    }

    core::LogReceiverMock* LogReceiverMockPtr(const std::unique_ptr<LogManagerTest>& lm, int index = 0) {
        return dynamic_cast<core::LogReceiverMock*>(lm->log_receivers_[index].get());
    };

    ipc::RemoteSinkMockWrapper rsmw_;
    LogSemaphoreMockWrapper lsmw_;
    std::unique_ptr<LogManagerTest> lm_;
    std::unique_ptr<LogConfigMock> cfg_;
    LogConfigDefault default_cfg_;

    public:
    std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>> res{};

};

namespace logmanagerbase_ut {

TEST_F(LogManagerBase_UT, SecondInit_AppIsRegisteredSuccessfully_WithDLTDUsed) {
    // Arrange
    auto lr = std::make_unique<core::LogReceiverMock>();
    lm_->AddLogReceiver(std::move(lr));

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    EXPECT_CALL(*mock_ptr, IsDLTDUsed()).WillOnce(Return(true));
    EXPECT_CALL(rsmw_.get(), RegisterApp(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mock_ptr, GetApplicationDescription()).Times(1).WillOnce(Return(ara::core::StringView("AppDesc")));
    EXPECT_CALL(*(LogReceiverMockPtr(lm_)), Start()).Times(1);
    EXPECT_CALL(lsmw_.get(), unlock()).Times(1);

    // Act & Assert
    lm_->SecondInit();
}

TEST_F(LogManagerBase_UT, SecondInit_AppRegistrationFailed_WithDLTDUsed) {
    // Arrange
    auto lr = std::make_unique<core::LogReceiverMock>();
    lm_->AddLogReceiver(std::move(lr));

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    EXPECT_CALL(*mock_ptr, IsDLTDUsed()).WillOnce(Return(true));
    EXPECT_CALL(rsmw_.get(), RegisterApp(_, _)).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*mock_ptr, GetApplicationDescription()).Times(1).WillOnce(Return(ara::core::StringView("AppDesc")));
    EXPECT_CALL(*(LogReceiverMockPtr(lm_)), Start()).Times(1);
    EXPECT_CALL(lsmw_.get(), unlock()).Times(1);

    // Act & Assert
    lm_->SecondInit();
}

TEST_F(LogManagerBase_UT, SecondInit_AppIsNotRegistered_WithConsoleMode) {
    // Arrange
    auto lr = std::make_unique<core::LogReceiverMock>();
    lm_->AddLogReceiver(std::move(lr));

    EXPECT_CALL(rsmw_.get(), RegisterApp(_, _)).Times(0);
    EXPECT_CALL(*cfg_, GetApplicationDescription()).Times(0);
    EXPECT_CALL(*(LogReceiverMockPtr(lm_)), Start()).Times(1);
    EXPECT_CALL(lsmw_.get(), unlock()).Times(1);

    // Act & Assert
    lm_->SecondInit();
}

TEST_F(LogManagerBase_UT, SecondInit_AppIsNotRegistered_WithConsoleModeAndNoReceiverAdded) {
    // Arrange
    EXPECT_CALL(rsmw_.get(), RegisterApp(_, _)).Times(0);
    EXPECT_CALL(*cfg_, GetApplicationDescription()).Times(0);
    EXPECT_CALL(lsmw_.get(), unlock()).Times(1);

    // Act & Assert
    lm_->SecondInit();
}

TEST_F(LogManagerBase_UT, SecondDeinit) {
    // Arrange
    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("ONE", std::unique_ptr<ILogChannel>(lc));

    EXPECT_CALL(*lc, IsRegistered()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lc, SetRegistered(false)).Times(1);
    EXPECT_CALL(rsmw_.get(), UnregisterContext(_, _)).Times(1);

    // Act & Assert
    lm_->SecondDeinit();
}

TEST_F(LogManagerBase_UT, SecondDeinit_no_ctx) {
    // Arrange
    // no context at all
    // auto lc = new (std::nothrow) LogChannelMock{};
    lm_->SecondDeinit();

    // there is context but logChannel is nullptr
    lm_->contexts_->emplace("ONE", nullptr);

    // Act & Assert
    lm_->SecondDeinit();
}

TEST_F(LogManagerBase_UT, SecondDeinit_lc_not_registered) {
    // Arrnge
    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("ONE", std::unique_ptr<ILogChannel>(lc));

    EXPECT_CALL(*lc, IsRegistered()).Times(1).WillOnce(Return(false));

    // Act & Assert
    lm_->SecondDeinit();
}

TEST_F(LogManagerBase_UT, LogLevelChangedCb_LogLevelIsNotSet_ContextIDIsNotFound) {
    // Arrange
    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("ONE", std::unique_ptr<ILogChannel>(lc));

    // Act & Assert
    lm_->LogLevelChangedCb("SOME", DLT_LOG_OFF, false);
}

TEST_F(LogManagerBase_UT, LogLevelChangedCb_ConsoleLogLevelIsSet_WithValidContextID) {
    // Arrange
    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("SOME", std::unique_ptr<ILogChannel>(lc));

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    EXPECT_CALL(*mock_ptr, IsDLTDUsed()).WillOnce(Return(false));
    EXPECT_CALL(*mock_ptr, IsConsoleUsed()).WillOnce(Return(true));
    EXPECT_CALL(*lc, SetConsoleLogLevel(LogLevel::kOff)).Times(1);

    // Act & Assert
    lm_->LogLevelChangedCb("SOME", DLT_LOG_OFF, false);
}

TEST_F(LogManagerBase_UT, LogLevelChangedCb_RemoteLogLevelIsSet_WithValidContextID) {
    // Arrange
    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("SOME", std::unique_ptr<ILogChannel>(lc));

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    EXPECT_CALL(*mock_ptr, IsDLTDUsed()).WillOnce(Return(true));
    EXPECT_CALL(*mock_ptr, IsConsoleUsed()).WillOnce(Return(false));
    EXPECT_CALL(*lc, SetRemoteLogLevel(LogLevel::kOff)).Times(1);
    EXPECT_CALL(*lc, SetFileLogLevel(LogLevel::kOff)).Times(1);

    // Act & Assert
    lm_->LogLevelChangedCb("SOME", DLT_LOG_OFF, false);
}
} //namespace logmanagerbase_ut

class LogLevelChangedCbTest : public LogManagerBase_UT,
                              public ::testing::WithParamInterface<std::tuple<std::uint8_t, LogLevel>> {
   protected:
    void SetUp() override {
        LogManagerBase_UT::SetUp();
    }

    void TearDown() override {
        LogManagerBase_UT::TearDown();
    }

    const std::string ctx_id = "SOME";
};

TEST_P(LogLevelChangedCbTest, LogLevelChangedCb_AllLogLevelsAreSet_WithValidContextID) {
    // Arrange
    auto lc = new (std::nothrow) LogChannelMock{};
    std::uint8_t log_level = std::get<0>(GetParam());
    LogLevel expected_console_log_level = std::get<1>(GetParam());

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    lm_->contexts_->emplace(ctx_id, std::unique_ptr<ILogChannel>(lc));

    EXPECT_CALL(*mock_ptr, IsDLTDUsed()).WillOnce(Return(false));
    EXPECT_CALL(*mock_ptr, IsConsoleUsed()).WillOnce(Return(true));

    EXPECT_CALL(*lc, SetConsoleLogLevel(expected_console_log_level)).Times(1);

    // Act & Assert
    lm_->LogLevelChangedCb(ctx_id.c_str(), log_level, false);
}

INSTANTIATE_TEST_SUITE_P(AllLogLevels, LogLevelChangedCbTest,
                         ::testing::Values(std::make_tuple(DLT_LOG_FATAL, LogLevel::kFatal),
                                           std::make_tuple(DLT_LOG_ERROR, LogLevel::kError),
                                           std::make_tuple(DLT_LOG_WARN, LogLevel::kWarn),
                                           std::make_tuple(DLT_LOG_INFO, LogLevel::kInfo),
                                           std::make_tuple(DLT_LOG_DEBUG, LogLevel::kDebug),
                                           std::make_tuple(DLT_LOG_VERBOSE, LogLevel::kVerbose)));

TEST_F(LogManagerBase_UT, LogLevelChangedCb_LevelIsNotSet_WithInvalidLogLevel) {
    // Arrange
    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("SOME", std::unique_ptr<ILogChannel>(lc));

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, IsDLTDUsed()).Times(0);
    EXPECT_CALL(*mock_ptr, IsConsoleUsed()).Times(0);
    EXPECT_CALL(*lc, SetConsoleLogLevel(_)).Times(0);
    EXPECT_CALL(*lc, SetRemoteLogLevel(_)).Times(0);
    CaptureStderr();

    // Act
    lm_->LogLevelChangedCb("SOME", 42, false);

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr("Callback with invalid log_level"));
}

TEST_F(LogManagerBase_UT, LogLevelChange_UpdateLogLevel_WithValidOffset) {
    // Arrange
    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("SOME", std::unique_ptr<ILogChannel>(lc));
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, IsDLTDUsed()).WillOnce(Return(false));
    EXPECT_CALL(*mock_ptr, IsConsoleUsed()).WillOnce(Return(true));
    EXPECT_CALL(*lc, GetOffset()).Times(1).WillOnce(Return(0));

    EXPECT_CALL(*lc, SetConsoleLogLevel(LogLevel::kInfo)).Times(1);
    EXPECT_CALL(*lc, SetRemoteLogLevel(_)).Times(0);

    // Act & Assert
    lm_->LogLevelChange(0, DLT_LOG_INFO, 0);
}

TEST_F(LogManagerBase_UT, LogLevelChange_LogLevelIsNotUpdated_WithUnKnownOffset) {
    // Arrange
    CaptureStderr();

    // Act
    lm_->LogLevelChange(77, DLT_LOG_INFO, 0);

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr("Could not find context id for log_level_pos=77"));
}

void callback(ClientState cs) {
    (void)cs;
}

TEST_F(LogManagerBase_UT, LogStateChange) {
    lm_->SetConnectionStateHandler(callback);
    EXPECT_EQ(lm_->client_state_, ara::log::ClientState::kUnknown);
    lm_->LogStateChange(ara::log::ClientState::kConnected);
    EXPECT_EQ(lm_->client_state_, ara::log::ClientState::kConnected);

    lm_->LogStateChange(ara::log::ClientState::kConnected);
    EXPECT_EQ(lm_->client_state_, ara::log::ClientState::kConnected);
}

TEST(UtilityTest, dltId_DefaultId_EmptyString) {
    // Arrange
    const ara::core::String id = "";
    const ara::core::String default_id = "XXXX";

    // Act & Assert
    EXPECT_EQ(ara::log::internal::dltId(id), default_id);
}

TEST(UtilityTest, dltId_SubStrOfFirstFourCharacters_NotEmptyString) {
    // Arrange
    const ara::core::String id = "longlong";

    // Act & Assert
    EXPECT_EQ(ara::log::internal::dltId(id), id.substr(0, 4));
}

TEST(UtilityTest, dltId_FullString_StringLessThanFourCharacters) {
    // Arrange
    const ara::core::String id = "ok";

    // Act & Assert
    EXPECT_EQ(ara::log::internal::dltId(id), id);
}

TEST_F(LogManagerBase_UT, EnqueueLogMessage_InvokesRingBufferEnqueueLogMessage_BeforeDeinitialize) {
    // Arrange
    LogChannelMock lgri{};
    DltLogLevelType log_level = static_cast<DltLogLevelType>(LogLevel::kWarn);
    auto lb = new LogBufferMock{};
    auto lbs = std::shared_ptr<ILogBuffer>(lb);
    char buf[20] = "Test message";
    size_t buf_size = 20;
    std::uint8_t args_num = 1;

    lm_->buffer_ = lbs;
    EXPECT_CALL(*lb, EnqueueLogMessage(_, _, _, _, _)).Times(1);

    // Act & Assert
    lm_->EnqueueLogMessage(&lgri, log_level, buf, buf_size, args_num);
}

TEST_F(LogManagerBase_UT, EnqueueLogMessage_LogsErrorMessage_AfterDeinitialize) {
    // Arrange
    DltLogLevelType log_level = static_cast<DltLogLevelType>(LogLevel::kWarn);
    char buf[20] = "Test message";
    size_t buf_size = 20;
    std::uint8_t args_num = 1;
    lm_->is_deinitializing_ = true;
    testing::internal::CaptureStderr();

    // Act
    lm_->EnqueueLogMessage(nullptr, log_level, buf, buf_size, args_num);

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr("cannot enqueue data after ara::core::Deinitialize was called"));
}

TEST_F(LogManagerBase_UT, EnqueueSyncMessage_LogsErrorMessage_WithoutInitialize) {
    // Arrange
    const ara::core::String error_msg = "cannot Sync before ara::core::Initialize was called";
    testing::internal::CaptureStderr();

    // Act
    lm_->EnqueueSyncMessage();

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr(error_msg.c_str()));
}

TEST_F(LogManagerBase_UT, EnqueueSyncMessage_LogsErrorMessage_AfterDeinitialize) {
    // Arrange
    const ara::core::String error_msg = "cannot Sync after ara::core::Deinitialize was called";
    testing::internal::CaptureStderr();
    lm_->isInitialized_ = true;
    lm_->is_deinitializing_ = true;

    // Act
    lm_->EnqueueSyncMessage();

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr(error_msg.c_str()));
}

TEST_F(LogManagerBase_UT, EnqueueSyncMessage_InvokesRingBuffersEnqueueSyncMessageAndFlush) {
    // Arrange
    auto lb = new LogBufferMock{};
    auto lbs = std::shared_ptr<ILogBuffer>(lb);

    lm_->isInitialized_ = true;
    lm_->config_ = std::move(cfg_);
    lm_->buffer_ = lbs;

    EXPECT_CALL(*lb, EnqueueSyncMessage).Times(1);

    // Act & Assert
    lm_->EnqueueSyncMessage();
}

TEST_F(LogManagerBase_UT, AddLogConsumer_multiple_fail) {
    // Arrange
    auto log_consumer_thread1 = std::make_unique<LogConsumerMock>();
    auto log_consumer_thread2 = std::make_unique<LogConsumerMock>();

    EXPECT_EQ(lm_->log_consumers_.size(), 0);

    // Act & Assert
    lm_->AddLogConsumer(std::move(log_consumer_thread1));
    EXPECT_CALL(*dynamic_cast<LogConsumerMock*>(lm_->log_consumers_[0].get()), DrainLogBufferAndStop()).Times(1);

    EXPECT_EQ(lm_->log_consumers_.size(), 1);
    lm_->AddLogConsumer(std::move(log_consumer_thread2));

    EXPECT_EQ(lm_->log_consumers_.size(), 1);
}

TEST_F(LogManagerBase_UT, AddLogReceiver_multiple_fail) {
    auto lr1 = std::make_unique<core::LogReceiverMock>();
    auto lr2 = std::make_unique<core::LogReceiverMock>();

    EXPECT_EQ(lm_->log_receivers_.size(), 0);
    lm_->AddLogReceiver(std::move(lr1));
    EXPECT_EQ(lm_->log_receivers_.size(), 1);
    lm_->AddLogReceiver(std::move(lr2));
    EXPECT_EQ(lm_->log_receivers_.size(), 1);
    EXPECT_CALL(*(LogReceiverMockPtr(lm_)), Stop()).Times(1);
}

TEST_F(LogManagerBase_UT, Initialize_SetupReceiver_WithReceiverAdded) {
    // Arrange
    auto lb = new LogBufferMock{};
    EXPECT_CALL(*lb, Resize(_)).Times(1).WillOnce(Return(false));
    auto lbs = std::shared_ptr<ILogBuffer>(lb);
    lm_->buffer_ = lbs;

    auto lr = std::make_unique<core::LogReceiverMock>();
    EXPECT_EQ(lm_->log_receivers_.size(), 0);
    lm_->AddLogReceiver(std::move(lr));

    EXPECT_CALL(*(LogReceiverMockPtr(lm_)), Setup()).Times(1);
    EXPECT_EQ(lm_->log_receivers_.size(), 1);

    EXPECT_CALL(rsmw_.get(), SetApid(_, _)).Times(1);
    EXPECT_CALL(lsmw_.get(), lock()).Times(1);

    // Act & Assert
    lm_->Initialize();
}

TEST_F(LogManagerBase_UT, Initialize_with_consumer) {
    // Arrange
    std::string x{"DUMY"};
    auto lb = new LogBufferMock{};
    auto lbs = std::shared_ptr<ILogBuffer>(lb);
    auto log_consumer_thread = std::make_unique<LogConsumerMock>();

    lm_->buffer_ = lbs;

    EXPECT_CALL(*lb, Resize(_)).Times(1).WillOnce(Return(false));
    EXPECT_EQ(lm_->log_consumers_.size(), 0);

    lm_->AddLogConsumer(std::move(log_consumer_thread));

    EXPECT_EQ(lm_->log_consumers_.size(), 1);
    EXPECT_CALL(*dynamic_cast<LogConsumerMock*>(lm_->log_consumers_[0].get()), DrainLogBufferAndStop()).Times(1);
    EXPECT_CALL(*dynamic_cast<LogConsumerMock*>(lm_->log_consumers_[0].get()), SetLogBuffer(_)).Times(1);
    EXPECT_CALL(*dynamic_cast<LogConsumerMock*>(lm_->log_consumers_[0].get()), Start(_)).Times(1);
    EXPECT_CALL(*dynamic_cast<LogConsumerMock*>(lm_->log_consumers_[0].get()), SetLogSink(_)).Times(1);
    EXPECT_CALL(rsmw_.get(), SetApid(_, _)).Times(1);
    EXPECT_CALL(lsmw_.get(), lock()).Times(1);

    // Act & Assert
    lm_->Initialize();
}

TEST_F(LogManagerBase_UT, Initialize_with_receiver_and_context) {
    ON_CALL(*cfg_, GetAllLogChannelConfig)
        .WillByDefault(ReturnRefOfCopy(GetAllLogChannelDefaultConfig(kLogDefaultChannelLogMode)));
    lm_->isInitialized_ = false;
    auto lb = new LogBufferMock{};
    EXPECT_CALL(*lb, Resize(_)).Times(1).WillOnce(Return(false));
    auto lbs = std::shared_ptr<ILogBuffer>(lb);
    lm_->buffer_ = lbs;

    auto lr = std::make_unique<core::LogReceiverMock>();
    EXPECT_EQ(lm_->log_receivers_.size(), 0);
    lm_->AddLogReceiver(std::move(lr));

    EXPECT_CALL(*(LogReceiverMockPtr(lm_)), Setup()).Times(1);
    EXPECT_CALL(*(LogReceiverMockPtr(lm_)), Stop()).Times(1);
    EXPECT_EQ(lm_->log_receivers_.size(), 1);

    EXPECT_CALL(rsmw_.get(), SetApid(_, _)).Times(1);

    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("TEST", std::unique_ptr<ILogChannel>(lc));
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    EXPECT_CALL(*mock_ptr, GetLibQueueSize()).WillOnce(Return(7887));
    EXPECT_CALL(*mock_ptr, GetApplicationId()).WillOnce(Return(ara::core::StringView("APID")));
    EXPECT_CALL(*mock_ptr, GetApplicationDescription())
        .WillOnce(Return(ara::core::StringView("application desciption")));

    EXPECT_CALL(*lc, GetId()).Times(1);
    EXPECT_CALL(*lc, setSink(_)).Times(1);
    EXPECT_CALL(lsmw_.get(), lock()).Times(1);
    lm_->Initialize();
}

TEST_F(LogManagerBase_UT, Initialize_again) {
    lm_->isInitialized_ = true;

    std::string x{"DUMY"};
    lm_->Initialize();
}

TEST_F(LogManagerBase_UT, deinitialize_again) {
    lm_->is_deinitializing_ = true;
    lm_->Deinitialize();
}

TEST_F(LogManagerBase_UT, SetupSink_SuccessfullySetsConsoleSink_WithInvalidLogMode) {
    // Arrange
    LogChannelMock li{};
    auto sccfg_map = GetAllLogChannelDefaultConfig(static_cast<ara::log::LogMode>(0));
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(sccfg_map));
    EXPECT_CALL(li, GetId()).Times(1);
    EXPECT_CALL(li, setSink(_)).Times(1);

    // Act & Assert
    lm_->SetupSink(&li);
}

TEST_F(LogManagerBase_UT, SetupSink_Successfully_WithRemoteMode) {
    // Arrange
    LogChannelMock li{};

    auto sccfg_map = GetAllLogChannelDefaultConfig(LogMode::kRemote);
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(sccfg_map));
    EXPECT_CALL(li, GetId()).Times(1);
    EXPECT_CALL(li, setSink(_)).Times(1);

    // Act & Assert
    lm_->SetupSink(&li);
}

TEST_F(LogManagerBase_UT, SetupSink_Successfully_WithFileMode) {
    // Arrange
    LogChannelMock li{};
    auto sccfg_map = GetAllLogChannelDefaultConfig(LogMode::kFile);
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(sccfg_map));
    EXPECT_CALL(li, GetId()).Times(1);
    EXPECT_CALL(li, setSink(_)).Times(1);

    // Act & Assert
    lm_->SetupSink(&li);
}

TEST_F(LogManagerBase_UT, SetupSink_FailedFailed_nullptrargs) {
    // Arrange
    CaptureStderr();

    // Act
    lm_->SetupSink(nullptr);

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr("Retrieval of Logger cfg arguments failed since pointer is nullptr."));
}

TEST_F(LogManagerBase_UT, CreateLogContext_CreatesNewLogger_WithEmptyContextsMap) {
    // Arrange
    lm_->isInitialized_ = true;
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    auto lc = new (std::nothrow) LogChannelMock{};
    EXPECT_CALL(*lc, GetId()).Times(1).WillRepeatedly(Return(std::string("create_new")));
    EXPECT_CALL(*lc, setSink(_)).Times(1);
    EXPECT_EQ(lm_->contexts_->size(), 0);
    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(1).WillOnce(Return(ByMove(std::unique_ptr<ILogChannel>(lc))));

    // Act
    (void)lm_->CreateLogContext(lfs, "ctid", "Test descr", LogLevel::kOff);

    // Assert
    EXPECT_EQ(lm_->contexts_->size(), 1);
}

TEST_F(LogManagerBase_UT, CreateLogContext_CreatesNewLogger_ContextsMapMax) {
    // Arrange
    lm_->isInitialized_ = true;
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    const char ctid[kExpectedContexts][5] = {"CTXA","CTXB","CTXC","CTXD","CTXE","CTXF","CTXG","CTXH","CTXI","CTXJ","CTXK","CTXL","CTXM","CTXN","CTXO","CTXP","CTXQ","CTXR","CTXS","CTXT"};

    auto lc = new (std::nothrow) LogChannelMock{};
    EXPECT_CALL(*lc, GetId()).Times(1).WillRepeatedly(Return(std::string("create_new")));
    EXPECT_CALL(*lc, setSink(_)).Times(1);
    EXPECT_EQ(lm_->contexts_->size(), 0);
    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(kExpectedContexts).WillOnce(Return(ByMove(std::unique_ptr<ILogChannel>(lc))));

    // Act
    for (auto i = 0U; i < kExpectedContexts; i++) {
        (void)lm_->CreateLogContext(lfs, ctid[i], "Test descr", LogLevel::kOff);
    }

    // Assert
    EXPECT_EQ(lm_->CreateLogContext(lfs, "CTXU", "Test descr", LogLevel::kOff), nullptr);
    EXPECT_EQ(lm_->contexts_->size(), 20);
}

TEST_F(LogManagerBase_UT, CreateLogContext_CreateLogger_WithCtxDesFromCfg) {
    // Arrange
    LogMode mode = LogMode::kConsole;
    std::string ctx_id = "TEST";
    ara::core::StringView ctx_des = "test description";
    lm_->isInitialized_ = true;
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    auto lc = new (std::nothrow) LogChannelMock{};
    auto ccfg = new (std::nothrow) LogChannelConfigMock{};

    auto mock_cfg_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto sccfg_map = GetAllLogChannelDefaultConfig(mode);
    sccfg_map[mode] = std::shared_ptr<ILogChannelConfig>(ccfg);

    EXPECT_CALL(*mock_cfg_ptr, GetDisableLogging()).Times(1).WillOnce(Return(ara::core::Result<bool>(true)));
    EXPECT_CALL(*mock_cfg_ptr, IsConfigLoaded()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mock_cfg_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(sccfg_map));
    EXPECT_CALL(*ccfg, GetContextDescription()).Times(1).WillOnce(Return(ctx_des));

    EXPECT_CALL(*lc, GetId()).Times(1).WillRepeatedly(Return(ctx_id));
    EXPECT_CALL(*lc, setSink(_)).Times(1);
    EXPECT_EQ(lm_->contexts_->size(), 0);
    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(1).WillOnce(Return(ByMove(std::unique_ptr<ILogChannel>(lc))));

    // Act
    (void)lm_->CreateLogContext(lfs, "TEST", "ctx description from CreateLogContext()", LogLevel::kOff);

    // Assert
    EXPECT_EQ(lm_->contexts_->size(), 1);
}

TEST_F(LogManagerBase_UT, CreateLogContext_contexts_emplace_nullptr) {
    lm_->isInitialized_ = true;
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_EQ(lm_->contexts_->size(), 0);
    EXPECT_CALL(*lf, CreateLogChannel(_, _, _))
        .Times(1)
        .WillOnce(Return(ByMove(std::unique_ptr<ILogChannel>(nullptr))));

    EXPECT_EQ(lm_->CreateLogContext(lfs, "CTid", "Test descr", LogLevel::kOff), nullptr);
    EXPECT_EQ(lm_->contexts_->size(), 1);
}

TEST_F(LogManagerBase_UT, CreateLogContext_create_new_id_exist) {
    lm_->isInitialized_ = true;
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    auto lc = new (std::nothrow) LogChannelMock{};
    EXPECT_CALL(*lc, GetId()).Times(1).WillRepeatedly(Return(std::string("create_new")));
    EXPECT_CALL(*lc, setSink(_)).Times(1);
    EXPECT_EQ(lm_->contexts_->size(), 0);
    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(1).WillOnce(Return(ByMove(std::unique_ptr<ILogChannel>(lc))));

    (void)lm_->CreateLogContext(lfs, "CTid", "Test descr", LogLevel::kOff);
    EXPECT_EQ(lm_->contexts_->size(), 1);
}

TEST_F(LogManagerBase_UT, CreateLogContext_create_new_lvl_koff) {
    ON_CALL(*cfg_, GetAllLogChannelConfig)
        .WillByDefault(ReturnRefOfCopy(GetAllLogChannelDefaultConfig(kLogDefaultChannelLogMode)));
    lm_->isInitialized_ = true;
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    auto lc = new (std::nothrow) LogChannelMock{};

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetDisableLogging()).Times(1).WillOnce(Return(ara::core::Result<bool>(true)));
    EXPECT_CALL(*mock_ptr, IsConfigLoaded()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mock_ptr, GetAllLogChannelConfig(_)).Times(2);

    EXPECT_CALL(*lc, GetId()).Times(1).WillRepeatedly(Return(std::string("create_new")));
    EXPECT_CALL(*lc, setSink(_)).Times(1);

    EXPECT_EQ(lm_->contexts_->size(), 0);
    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(1).WillOnce(Return(ByMove(std::unique_ptr<ILogChannel>(lc))));

    (void)lm_->CreateLogContext(lfs, "CTid", "Test descr", LogLevel::kOff);
    EXPECT_EQ(lm_->contexts_->size(), 1);
}

TEST_F(LogManagerBase_UT, CreateLogContext_retrieve_only) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    auto lc = new (std::nothrow) LogChannelMock{};
    lm_->contexts_->emplace("TEST", std::unique_ptr<ILogChannel>(lc));

    auto new_lc = lm_->CreateLogContext(lfs, "TEST", "Test descr", LogLevel::kOff);
    EXPECT_EQ(lc, new_lc);
    EXPECT_EQ(lm_->contexts_->size(), 1);
}

ACTION(ThrowSystemError) {
    throw std::system_error(EACCES, std::generic_category(), "random throw");
}

TEST_F(LogManagerBase_UT, CreateLogContext_throw_system_error) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(1).WillOnce(ThrowSystemError());

    auto ret = lm_->CreateLogContext(lfs, "TEST", "Test descr", LogLevel::kOff);
    EXPECT_EQ(ret, nullptr);
}

ACTION(ThrowBadAlloc) {
    throw std::bad_alloc();
}

TEST_F(LogManagerBase_UT, CreateLogContext_throw_bad_alloc) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(1).WillOnce(ThrowBadAlloc());

    auto ret = lm_->CreateLogContext(lfs, "TEST", "Test descr", LogLevel::kOff);
    EXPECT_EQ(ret, nullptr);
}

ACTION(ThrowLogicError) {
    throw std::bad_cast();
}

TEST_F(LogManagerBase_UT, CreateLogContext_throw_logic_error) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(1).WillOnce(ThrowLogicError());

    auto ret = lm_->CreateLogContext(lfs, "TEST", "Test descr", LogLevel::kOff);
    EXPECT_EQ(ret, nullptr);
}

ACTION(ThrowBaseType) {
    throw 42;
}

TEST_F(LogManagerBase_UT, CreateLogContext_throw_base_type) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogChannel(_, _, _)).Times(1).WillOnce(ThrowBaseType());

    auto ret = lm_->CreateLogContext(lfs, "TEST", "Test descr", LogLevel::kOff);
    EXPECT_EQ(ret, nullptr);
}

namespace ara {
namespace log {
bool operator==(const LogChannelLevel& lhs, const LogChannelLevel& rhs) {
    return lhs.console == rhs.console && lhs.console == rhs.console;
}
}  // namespace log
}  // namespace ara

TEST_F(LogManagerBase_UT, CreateLogContext_default_lvl_Off) {
    // Arrange
    auto ccfg = new (std::nothrow) LogChannelConfigMock();
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    auto lc = new (std::nothrow) LogChannelMock{};
    auto sccfg_map = GetAllLogChannelDefaultConfig(LogMode::kConsole);

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    lm_->isInitialized_ = true;

    auto slc = std::shared_ptr<ILogChannelConfig>(ccfg);
    EXPECT_CALL(*mock_ptr, GetLogChannelConfigWithMode(_, _)).WillRepeatedly(Return(slc));

    EXPECT_CALL(*mock_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(sccfg_map));

    EXPECT_CALL(*mock_ptr, IsConfigLoaded()).WillRepeatedly(Return(true));
    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(false));
    EXPECT_CALL(*ccfg, GetDefaultLogLevel()).WillRepeatedly(Return(LogLevel::kOff));
    EXPECT_CALL(*lf, CreateLogChannel(_, _, LogChannelLevel{LogLevel::kOff}))
        .Times(1)
        .WillOnce(Return(ByMove(std::unique_ptr<ILogChannel>(lc))));
    EXPECT_CALL(*lc, GetId()).Times(1).WillRepeatedly(Return("ID"));
    EXPECT_CALL(*lc, setSink(_)).Times(1);

    // Act & Assert
    lm_->CreateLogContext(lfs, "ID", "desc");
}

TEST_F(LogManagerBase_UT, GetApplicationId) {
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetApplicationId()).WillOnce(Return(ara::core::StringView("ABCD")));
    EXPECT_EQ(lm_->GetApplicationId(), "ABCD");
}

TEST_F(LogManagerBase_UT, GetApplicationId_no_value) {
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    auto err = ara::core::Result<ara::core::StringView>::FromError(
        ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0));

    EXPECT_CALL(*mock_ptr, GetApplicationId()).WillOnce(Return(err));
    EXPECT_EQ(lm_->GetApplicationId(), kLogDefaultApplicationId);
}

TEST_F(LogManagerBase_UT, GetApplicationDescription) {
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetApplicationDescription()).WillOnce(Return(ara::core::StringView("My description")));
    EXPECT_EQ(lm_->GetApplicationDescription(), "My description");
}

TEST_F(LogManagerBase_UT, GetApplicationDescription_no_value) {
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    auto err = ara::core::Result<ara::core::StringView>::FromError(
        ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0));

    EXPECT_CALL(*mock_ptr, GetApplicationDescription()).WillOnce(Return(err));
    EXPECT_EQ(lm_->GetApplicationDescription(), kLogDefaultApplicationDescription);
}

TEST_F(LogManagerBase_UT, GetLibQueueSize) {
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetLibQueueSize()).WillOnce(Return(7887));
    EXPECT_EQ(lm_->GetLibQueueSize(), 7887);
}

TEST_F(LogManagerBase_UT, GetLibQueueSize_no_value) {
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    auto err =
        ara::core::Result<std::uint32_t>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0));

    EXPECT_CALL(*mock_ptr, GetLibQueueSize()).WillOnce(Return(err));
    EXPECT_EQ(lm_->GetLibQueueSize(), kLogDefaultLibQueueSize);
}

TEST_F(LogManagerBase_UT, GetChannelDefaultLogLevelWithMode_DefaultChannelLevel_CannotGetChannelConfig) {
    // Arrange
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto lc = new (std::nothrow) LogChannelConfigMock{};
    auto slc = std::shared_ptr<ILogChannelConfig>(lc);
    auto err = ara::core::Result<ara::log::LogLevel>::FromError(
        ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0));

    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_ptr, IsConfigLoaded()).WillRepeatedly(Return(true));
    EXPECT_CALL(*mock_ptr, GetLogChannelConfigWithMode(_, _)).Times(2).WillRepeatedly(Return(nullptr));

    // Act & Assert
    EXPECT_EQ(lm_->GetChannelDefaultLogLevelWithMode("TEST", kLogDefaultChannelLogMode), kLogDefaultChannelLogLevel);
}

TEST_F(LogManagerBase_UT, GetChannelDefaultLogLevelWithMode_DefaultChannelLevel_WithInvalidContextAndDefaultMode) {
    // Arrange
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto lc = new (std::nothrow) LogChannelConfigMock{};
    auto slc = std::shared_ptr<ILogChannelConfig>(lc);
    auto err = ara::core::Result<ara::log::LogLevel>::FromError(
        ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0));

    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_ptr, IsConfigLoaded()).WillRepeatedly(Return(true));
    EXPECT_CALL(*mock_ptr, GetLogChannelConfigWithMode(_, _)).Times(1).WillRepeatedly(Return(slc));
    EXPECT_CALL(*lc, GetDefaultLogLevel()).WillOnce(Return(err));

    // Act & Assert
    EXPECT_EQ(lm_->GetChannelDefaultLogLevelWithMode("TEST", kLogDefaultChannelLogMode), kLogDefaultChannelLogLevel);
}

TEST_F(LogManagerBase_UT, GetChannelDefaultLogLevelWithMode_DefaultLevel_ChannelConfigReturnsNullPtr) {
    // Arrange
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto lc = new (std::nothrow) LogChannelConfigMock{};
    auto slc = std::shared_ptr<ILogChannelConfig>(lc);
    auto err = ara::core::Result<ara::log::LogLevel>::FromError(
        ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0));

    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_ptr, IsConfigLoaded()).WillRepeatedly(Return(true));
    EXPECT_CALL(*mock_ptr, GetLogChannelConfigWithMode(_, _)).Times(2).WillOnce(Return(nullptr)).WillOnce(Return(slc));

    EXPECT_CALL(*lc, GetDefaultLogLevel()).WillOnce(Return(err));

    // Act & Assert
    EXPECT_EQ(lm_->GetChannelDefaultLogLevelWithMode("TEST", kLogDefaultChannelLogMode), kLogDefaultChannelLogLevel);
}

TEST_F(LogManagerBase_UT, GetChannelDefaultLogLevelWithMode_DebugLevel_ChannelConfigHasDebugLevel) {
    // Arrange
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto lc = new (std::nothrow) LogChannelConfigMock{};
    auto slc = std::shared_ptr<ILogChannelConfig>(lc);

    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_ptr, IsConfigLoaded()).WillRepeatedly(Return(true));
    EXPECT_CALL(*mock_ptr, GetLogChannelConfigWithMode(_, _)).Times(2).WillOnce(Return(nullptr)).WillOnce(Return(slc));
    EXPECT_CALL(*lc, GetDefaultLogLevel()).WillOnce(Return(ara::log::LogLevel::kDebug));

    // Act & Assert
    EXPECT_EQ(lm_->GetChannelDefaultLogLevelWithMode("TEST", kLogDefaultChannelLogMode), ara::log::LogLevel::kDebug);
}

TEST_F(LogManagerBase_UT,
       GetChannelDefaultLogLevelWithMode_DefaultConsoleLevel_WithInvalidChannelConfigsAndConsoleMode) {
    // Arrange
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_ptr, GetLogChannelConfigWithMode(_, _)).WillRepeatedly(Return(nullptr));

    // Act & Assert
    EXPECT_EQ(lm_->GetChannelDefaultLogLevelWithMode("TEST", kLogDefaultChannelLogMode), kLogDefaultChannelLogLevel);
}

TEST_F(LogManagerBase_UT, GetChannelDefaultLogLevelWithMode_DefaultRemoteLevel_WithInvalidChannelConfigsAndRemoteMode) {
    // Arrange
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_ptr, GetLogChannelConfigWithMode(_, _)).WillRepeatedly(Return(nullptr));

    // Act & Assert
    EXPECT_EQ(lm_->GetChannelDefaultLogLevelWithMode("TEST", LogMode::kRemote), ara::log::LogLevel::kOff);
}

TEST_F(LogManagerBase_UT, GetChannelDefaultLogLevelWithMode_NoLogging_WithDisableLogging) {
    // Arrange
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);

    // Act & Assert
    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(true));
    EXPECT_EQ(lm_->GetChannelDefaultLogLevelWithMode("TEST", kLogDefaultChannelLogMode), ara::log::LogLevel::kOff);
}

TEST_F(LogManagerBase_UT, GetAllChannelLogMode_channel_wo_value) {
    // Arrange
    ON_CALL(*cfg_, GetAllLogChannelConfig)
        .WillByDefault(ReturnRefOfCopy(GetAllLogChannelDefaultConfig(kLogDefaultChannelLogMode)));
    lm_->config_ = std::move(cfg_);

    // Act & Assert
    ara::log::LogMode res = lm_->GetAllChannelLogMode(ara::core::StringView("TEST"));
    EXPECT_TRUE(res == kLogDefaultChannelLogMode);  // NOTE: using EXPECT_EQ will mess up, using EXPECT_TRUE instead
}

TEST_F(LogManagerBase_UT, GetAllChannelLogMode_fallback_channel) {
    // Arrange
    auto slc_map = GetAllLogChannelDefaultConfig(LogMode::kFile);
    auto empty_map = std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>();

    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    EXPECT_CALL(*mock_ptr, GetAllLogChannelConfig(_)).Times(2).WillOnce(ReturnRefOfCopy(empty_map)).WillOnce(ReturnRefOfCopy(slc_map));

    // Act & Assert
    EXPECT_TRUE(lm_->GetAllChannelLogMode("TEST") == ara::log::LogMode::kFile);
}

TEST_F(LogManagerBase_UT, GetAllChannelLogMode_no_channel_configs) {
    // Arrange
    auto mock_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto empty_map = std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>();

    EXPECT_CALL(*mock_ptr, GetDisableLogging()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(empty_map));

    // Act & Assert
    EXPECT_TRUE(lm_->GetAllChannelLogMode("TEST") == kLogDefaultChannelLogMode);
}

TEST_F(LogManagerBase_UT, GetChannelDescription_DefaultChannelDescription) {
    // Arrange, Act & Assert
    EXPECT_TRUE(lm_->GetChannelDescription("TEST") == ara::log::internal::StringType(kLogDefaultChannelContextDescription));
}

TEST_F(LogManagerBase_UT, GetChannelDescription_DefaultChannelDescription_ConfigLoadedAndMapEmpty) {
    // Arrange
    ara::core::String ctx_id = "TEST";

    auto mock_cfg_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto sccfg_map = std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>();

    EXPECT_CALL(*mock_cfg_ptr, IsConfigLoaded()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mock_cfg_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(sccfg_map));

    // Act & Assert
    EXPECT_TRUE(lm_->GetChannelDescription(ctx_id) == ara::log::internal::StringType(kLogDefaultChannelContextDescription));
}

TEST_F(LogManagerBase_UT, GetChannelDescription_DefaultChannelDescription_ConfigLoadedAndMapNotEmptyAndFirstValueNull) {
    // Arrange
    LogMode mode = LogMode::kConsole;
    ara::core::String ctx_id = "TEST";

    auto mock_cfg_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto sccfg_map = GetAllLogChannelDefaultConfig(mode);

    EXPECT_CALL(*mock_cfg_ptr, IsConfigLoaded()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mock_cfg_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(sccfg_map));

    // Act & Assert
    EXPECT_TRUE(lm_->GetChannelDescription(ctx_id) == ara::log::internal::StringType(kLogDefaultChannelContextDescription));
}

TEST_F(LogManagerBase_UT,
       GetChannelDescription_ChannelDescriptionFromCfg_ConfigLoadedAndMapNotEmptyAndFirstValueNotNull) {
    // Arrange
    LogMode mode = LogMode::kConsole;
    ara::core::String ctx_id = "TEST";
    ara::core::StringView ctx_des = "test description";
    auto ccfg = new (std::nothrow) LogChannelConfigMock{};

    auto mock_cfg_ptr = cfg_.get();
    lm_->config_ = std::move(cfg_);
    auto sccfg_map = GetAllLogChannelDefaultConfig(mode);
    sccfg_map[mode] = std::shared_ptr<ILogChannelConfig>(ccfg);

    EXPECT_CALL(*mock_cfg_ptr, IsConfigLoaded()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mock_cfg_ptr, GetAllLogChannelConfig(_)).WillRepeatedly(ReturnRefOfCopy(sccfg_map));
    EXPECT_CALL(*ccfg, GetContextDescription()).WillRepeatedly(Return(ctx_des));

    // Act & Assert
    EXPECT_TRUE(lm_->GetChannelDescription(ctx_id) == ctx_des);
}

TEST_F(LogManagerBase_UT, IsConsoleUsed_True_DefaultConfigUsed) {
    // Arrange, Act, Assert
    // since we are not provding flatcfg configuration, default config is loaded
    EXPECT_TRUE(lm_->IsConsoleUsed());
}

TEST_F(LogManagerBase_UT, IsConfigLoaded_False_WithoutValidFlatcfgConfig) {
    // Arrange, Act, Assert
    EXPECT_FALSE(lm_->IsConfigLoaded());
}

TEST_F(LogManagerBase_UT, SetAndFireConnectionStateHandler) {
    ClientState cs = ClientState::kUnknown;

    lm_->SetConnectionStateHandler([&cs](ClientState client_state) { cs = client_state; });

    lm_->client_state_ = ara::log::ClientState::kConnected;
    lm_->FireConnectionStateHandler();
    EXPECT_EQ(cs, ara::log::ClientState::kConnected);
}

TEST_F(LogManagerBase_UT, FireConnectionStateHandler_EmptyHandler_Success) {
    // Arrange, Act
    lm_->connection_state_handler_ = nullptr;
    lm_->FireConnectionStateHandler();

    // Assert
    SUCCEED();
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
