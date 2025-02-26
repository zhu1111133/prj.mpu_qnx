//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "flatcfg/flatcfg.h"
#include "mock_flatbuffer.h"
#define private public
#include "core/log_config_flatcfg.cpp"
#undef private
#include "core/mocks/i_log_channel_config_mock.h"
#include "unmock_flatbuffer.h"

#define xstr(s) str_(s)
#define str_(s) #s

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Return;

using namespace ara::core;
using namespace bosch::vrte::log;
using bosch::vrte::log::core::LogConfigFlatcfg;

class LogConfigFlatcfg_UT : public ::testing::Test {
   protected:
    LogConfigFlatcfg_UT() : sbuf{nullptr} {
    }

    ~LogConfigFlatcfg_UT() override = default;

    static void SetUpTestCase() {
    }

    static void TearDownTestCase() {
    }

    // Called before each test
    void SetUp() override {
        // Save cerr's buffer
        sbuf = std::cerr.rdbuf();

        // Redirect cerr to our stringstream buffer or any other stream
        std::cerr.rdbuf(buffer.rdbuf());

        buffer.clear();
        buffer.str(std::string());

        is_log_flatbuffer_mocked = false;
    }

    // called after each test
    void TearDown() override {
        // When done redirect cerr to its old self
        std::cerr.rdbuf(sbuf);
        sbuf = nullptr;
    }

    std::streambuf* sbuf;
    std::stringstream buffer{};
};

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_LoadFlatBufferFails_WithNoConfig) {
    // Arrange
    const std::string expected_log = "FlatCfg::getSwClusterList failed, cannot load config. Error: ";

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_FALSE(cfg.is_load_success_);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_ProcessFlatBufferFails_WithNoUserConfig) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_DEFAULT);
    putenv(path);

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_FALSE(cfg.is_load_success_);
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_ProcessFlatBufferFails_WithWrongConfigVersion) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_WRONG_VERSION);
    putenv(path);
    const std::string expected_log = "LoadFlatBuffer: FlatCfg::load failed, cannot load config, Error: Unexpected minor version";

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_FALSE(cfg.is_load_success_);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_ProcessFlatBufferFails_WithEmptyUserConfig) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_EMPTY_USERCONFIG);
    putenv(path);
    const std::string expected_log = "Expected exactly one userConfig, got 0, using defaults.";

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_FALSE(cfg.is_load_success_);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_ProcessFlatBufferFails_WithInvalidLOGEcuCfg) {
    // Arrange
    const std::string expected_log = "Could not parse flatbuffer";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    is_log_flatbuffer_mocked = true;

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_FALSE(cfg.is_load_success_);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_ProcessFlatBufferSucceeds_WithNoDltSinkUser) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_NO_DLTSINK);
    putenv(path);
    const std::string expected_log =
        "no DLT-LOG-SINK set (check if DLT-LOG-SINK-TO-PORT-PROTOTYPE-MAPPING exists for this Process)";

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_TRUE(cfg.is_load_success_);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_ProcessFlatBufferSucceeds_WithNoDltContext) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_NO_DLTCONTEXT);
    putenv(path);
    String empty_ctx_id = "";

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_TRUE(cfg.is_load_success_);
    ASSERT_TRUE(cfg.ctx_mode_channels_map_.find(empty_ctx_id) != cfg.ctx_mode_channels_map_.end());
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_LoadAndProcessFlatBufferSuccessfully_WithValidConfig) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_TRUE(cfg.is_load_success_);
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_PopulateLogChannelMap_WithMultipleLogSinks) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    const String& ctid = "LTOF";
    const LogMode& remote_mode = LogMode::kRemote;
    const LogMode& console_mode = LogMode::kConsole;

    // Act
    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Assert
    // verify if one inner map (with ctid = LTOF) is added
    ASSERT_TRUE(cfg.ctx_mode_channels_map_.size() == 1);
    ASSERT_TRUE(cfg.ctx_mode_channels_map_.begin()->first == ctid);

    // verify two log channels are added with modes (kRemote and kConsole)
    auto inner_map_it = cfg.ctx_mode_channels_map_.begin()->second;
    ASSERT_TRUE(inner_map_it.size() == 2);
    ASSERT_TRUE(inner_map_it.find(remote_mode) != inner_map_it.end());
    ASSERT_TRUE(inner_map_it.find(console_mode) != inner_map_it.end());
}

TEST_F(LogConfigFlatcfg_UT, GetAllLogChannelConfig_EmptyMap_WithInValidContextId) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "FAKE";

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config_map = cfg.GetAllLogChannelConfig(ctx_id);

    // Assert
    ASSERT_TRUE(channel_config_map.empty());
}

TEST_F(LogConfigFlatcfg_UT, GetAllLogChannelConfig_Succeeds_WithValidContextId) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config_map = cfg.GetAllLogChannelConfig(ctx_id);

    // Assert
    ASSERT_FALSE(channel_config_map.empty());
}

TEST_F(LogConfigFlatcfg_UT, IsConsoleUsed_ReturnsTrue_ConsoleLogging) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto result = cfg.IsConsoleUsed();

    // Assert
    ASSERT_TRUE(result);
}

TEST_F(LogConfigFlatcfg_UT, IsDLTDUsed_ReturnsTrue_RemoteLogging) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto result = cfg.IsDLTDUsed();

    // Assert
    ASSERT_TRUE(result);
}

TEST_F(LogConfigFlatcfg_UT, IsConfigLoaded_ReturnsTrue_ValidConfig) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);

    LogConfigFlatcfg cfg{};

    // Act
    auto result = cfg.IsConfigLoaded();

    // Assert
    ASSERT_TRUE(result);
}

TEST_F(LogConfigFlatcfg_UT, GetDisableLogging_HasError_BufferIsNotLoaded) {
    // Arrange
    LogConfigFlatcfg cfg{};
    ASSERT_FALSE(cfg.is_load_success_);

    // Act
    auto result = cfg.GetDisableLogging();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST_F(LogConfigFlatcfg_UT, GetDisableLogging_HasValue_BufferIsLoadedAndLoggingIsEnabled) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto result = cfg.GetDisableLogging();

    // Assert
    ASSERT_TRUE(result.HasValue());
    ASSERT_FALSE(result.Value());
}

TEST_F(LogConfigFlatcfg_UT, GetLibQueueSize_HasError_BufferIsNotLoaded) {
    // Arrange
    LogConfigFlatcfg cfg{};
    ASSERT_FALSE(cfg.is_load_success_);

    // Act
    auto result = cfg.GetLibQueueSize();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST_F(LogConfigFlatcfg_UT, GetLibQueueSize_HasValue_BufferIsLoadedAndQueueSizeIsNonZero) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    const std::uint32_t expected_queue_size = 50000;

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto result = cfg.GetLibQueueSize();

    // Assert
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(expected_queue_size, result.Value());
}

TEST_F(LogConfigFlatcfg_UT, GetApplicationId_HasError_BufferIsNotLoaded) {
    // Arrange
    LogConfigFlatcfg cfg{};
    ASSERT_FALSE(cfg.is_load_success_);

    // Act
    auto result = cfg.GetApplicationId();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST_F(LogConfigFlatcfg_UT, GetApplicationId_HasValue_BufferIsLoadedAndIdIsNotEmpty) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String expected_app_id = "RSBT";

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto result = cfg.GetApplicationId();

    // Assert
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(expected_app_id, result.Value());
}

TEST_F(LogConfigFlatcfg_UT, GetApplicationDescription_HasError_BufferIsNotLoaded) {
    // Arrange
    LogConfigFlatcfg cfg{};
    ASSERT_FALSE(cfg.is_load_success_);

    // Act
    auto result = cfg.GetApplicationDescription();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST_F(LogConfigFlatcfg_UT, GetApplicationDescription_HasValue_BufferIsLoadedAndDescriptionIsNotEmpty) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String expected_desc = "RSBT_applicationDescription";

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto result = cfg.GetApplicationDescription();

    // Assert
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(expected_desc, result.Value());
}

TEST_F(LogConfigFlatcfg_UT, GetAllLogChannelConfig_ReturnNotEmpty_WithValidContextId) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetAllLogChannelConfig(ctx_id);

    // Assert
    ASSERT_TRUE(!channel_config.empty());
}

TEST_F(LogConfigFlatcfg_UT, GetAllLogChannelConfig_ReturnEmpty_WithInValidContextId) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "FAKE";

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetAllLogChannelConfig(ctx_id);

    // Assert
    ASSERT_TRUE(channel_config.empty());
}

TEST_F(LogConfigFlatcfg_UT, GeAlltLogChannelConfigWithMode_ReturnsValidptr_WithValidContextIdInConsole) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";
    auto mode = ara::log::LogMode::kConsole;

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetLogChannelConfigWithMode(ctx_id, mode);

    // Assert
    ASSERT_TRUE(channel_config != nullptr);
}

TEST_F(LogConfigFlatcfg_UT, GetLogChannelConfigWithMode_ReturnsValidptr_WithValidContextIdInRemote) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";
    auto mode = ara::log::LogMode::kRemote;

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetLogChannelConfigWithMode(ctx_id, mode);

    // Assert
    ASSERT_TRUE(channel_config != nullptr);
    auto lvl = channel_config->GetDefaultLogLevel();
    ASSERT_TRUE(lvl.HasValue() && lvl.Value() == LogLevel::kInfo);
}

TEST_F(LogConfigFlatcfg_UT, GetLogChannelConfigWithMode_ReturnsNullptr_WithInValidContextId) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "FAKE";
    auto mode = ara::log::LogMode::kRemote;

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetLogChannelConfigWithMode(ctx_id, mode);

    // Assert
    ASSERT_TRUE(channel_config == nullptr);
}

TEST_F(LogConfigFlatcfg_UT, GetLogChannelConfigWithMode_ReturnsNullptr_WithInValidLogMode) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";
    auto mode = ara::log::LogMode::kFile;

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetLogChannelConfigWithMode(ctx_id, mode);

    // Assert
    ASSERT_TRUE(channel_config == nullptr);
}

TEST_F(LogConfigFlatcfg_UT, GetLogChannelConfigWithMode_ReturnsExpectedConfig_DuplicatedMode) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_DUP_MODE);
    putenv(path);
    String ctx_id = "LTOF";
    auto mode = ara::log::LogMode::kRemote;

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetLogChannelConfigWithMode(ctx_id, mode);

    // Assert
    ASSERT_TRUE(channel_config != nullptr);
    auto lvl = channel_config->GetDefaultLogLevel();
    ASSERT_TRUE(lvl.HasValue() && lvl.Value() == LogLevel::kInfo);
}

TEST_F(LogConfigFlatcfg_UT, GetAllLogChannelConfig_ReturnsExpectedConfig_DuplicatedMode) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_DUP_MODE);
    putenv(path);
    String ctx_id = "LTOF";

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetAllLogChannelConfig(ctx_id);

    // Assert
    ASSERT_TRUE(channel_config.size() == 2);
}

TEST_F(LogConfigFlatcfg_UT, GetAllLogChannelConfig_ReturnsAllAssociatedConfigWithContextID_NoDuplicatedMode) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";

    LogConfigFlatcfg cfg{};
    ASSERT_TRUE(cfg.is_load_success_);

    // Act
    auto channel_config = cfg.GetAllLogChannelConfig(ctx_id);

    // Assert
    ASSERT_TRUE(channel_config.size() == 2);
}

std::shared_ptr<ILogChannelConfig> ConvertToILogChannelConfig(std::shared_ptr<LogChannelConfigMock> mock_log_channel) {
    return std::static_pointer_cast<ILogChannelConfig>(mock_log_channel);
}

TEST(LogConfigFlatcfgTest, UpdateExistingLogChannel_ExistingLogChannelIsUpdated_HigherLogLevel) {
    // Arange
    LogConfigFlatcfg cfg{};

    std::shared_ptr<LogChannelConfigMock> existing_channel = std::make_shared<LogChannelConfigMock>();
    EXPECT_CALL(*existing_channel, GetDefaultLogLevel()).WillOnce(Return(LogLevel::kError));

    std::shared_ptr<LogChannelConfigMock> new_channel = std::make_shared<LogChannelConfigMock>();
    EXPECT_CALL(*new_channel, GetDefaultLogLevel()).WillOnce(Return(LogLevel::kWarn));

    std::shared_ptr<ILogChannelConfig> existing_channel_casted = ConvertToILogChannelConfig(existing_channel);

    // Act
    cfg.UpdateExistingLogChannel(existing_channel_casted, new_channel);

    // Assert
    // Verify that the existing log channel has been updated
    EXPECT_EQ(existing_channel_casted, new_channel);
}

TEST(LogConfigFlatcfgTest, UpdateExistingLogChannel_ExistingLogChannelIsNotUpdated_LowerLogLevel) {
    // Arrange
    LogConfigFlatcfg cfg{};

    std::shared_ptr<LogChannelConfigMock> existing_channel = std::make_shared<LogChannelConfigMock>();
    EXPECT_CALL(*existing_channel, GetDefaultLogLevel()).WillOnce(Return(LogLevel::kWarn));

    std::shared_ptr<LogChannelConfigMock> new_channel = std::make_shared<LogChannelConfigMock>();
    EXPECT_CALL(*new_channel, GetDefaultLogLevel()).WillOnce(Return(LogLevel::kError));

    std::shared_ptr<ILogChannelConfig> existing_channel_casted = ConvertToILogChannelConfig(existing_channel);

    // Act
    cfg.UpdateExistingLogChannel(existing_channel_casted, new_channel);

    // Assert
    // Verify that the existing channel is not updated if the new channel has a lower log level
    EXPECT_NE(existing_channel_casted, new_channel);
}

TEST(LogConfigFlatcfgTest,
     UpdateExistingLogChannel_ExistingLogChannelIsUpdated_HigherLevelAndExistingChannelGetLogLevelHasError) {
    // Arange
    LogConfigFlatcfg cfg{};

    std::shared_ptr<LogChannelConfigMock> existing_channel = std::make_shared<LogChannelConfigMock>();
    EXPECT_CALL(*existing_channel, GetDefaultLogLevel())
        .WillOnce(Return(Result<LogLevel>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0))));

    std::shared_ptr<LogChannelConfigMock> new_channel = std::make_shared<LogChannelConfigMock>();
    EXPECT_CALL(*new_channel, GetDefaultLogLevel()).WillOnce(Return(LogLevel::kInfo));

    std::shared_ptr<ILogChannelConfig> existing_channel_casted = ConvertToILogChannelConfig(existing_channel);

    // Act
    cfg.UpdateExistingLogChannel(existing_channel_casted, new_channel);

    // Assert
    // Verify that the existing log channel has been updated
    EXPECT_EQ(existing_channel_casted, new_channel);
}

TEST(LogConfigFlatcfgTest,
     UpdateExistingLogChannel_ExistingLogChannelIsNotUpdated_LowerLevelAndExistingChannelGetLogLevelHasError) {
    // Arange
    LogConfigFlatcfg cfg{};

    std::shared_ptr<LogChannelConfigMock> existing_channel = std::make_shared<LogChannelConfigMock>();
    EXPECT_CALL(*existing_channel, GetDefaultLogLevel())
        .WillOnce(Return(Result<LogLevel>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0))));

    std::shared_ptr<LogChannelConfigMock> new_channel = std::make_shared<LogChannelConfigMock>();
    EXPECT_CALL(*new_channel, GetDefaultLogLevel()).WillOnce(Return(LogLevel::kError));

    std::shared_ptr<ILogChannelConfig> existing_channel_casted = ConvertToILogChannelConfig(existing_channel);

    // Act
    cfg.UpdateExistingLogChannel(existing_channel_casted, new_channel);

    // Assert
    // Verify that the existing channel is not updated if the new channel has a lower log level
    EXPECT_NE(existing_channel_casted, new_channel);
}

TEST(LogConfigFlatcfgTest, UpdateLogChannelMap_InsertsNewLogChannel_ContextIdDoesNotExists) {
    // Arrange
    LogConfigFlatcfg cfg{};
    const ara::core::String& ctid = "";  // empty context id is used for codecoverage
    const ara::log::LogMode& mode = LogMode::kRemote;
    const std::shared_ptr<LogChannelConfigMock>& log_channel = std::make_shared<LogChannelConfigMock>();

    // Act
    cfg.UpdateLogChannelMap(ctid, mode, log_channel);

    // Assert
    // Verify that the log channel was added to the map
    EXPECT_EQ(cfg.ctx_mode_channels_map_.size(), 1);
    EXPECT_EQ(cfg.ctx_mode_channels_map_[ctid][mode], log_channel);
}

TEST(LogConfigFlatcfgTest, UpdateLogChannelMap_InsertsNewLogChannelAtExistingContextID_ContextIdExists) {
    // Arrange
    LogConfigFlatcfg cfg{};
    const ara::core::String& ctid = "TEST";
    const ara::log::LogMode& mode1 = LogMode::kRemote;
    const ara::log::LogMode& mode2 = LogMode::kConsole;
    const std::shared_ptr<LogChannelConfigMock>& log_channel1 = std::make_shared<LogChannelConfigMock>();
    const std::shared_ptr<LogChannelConfigMock>& log_channel2 = std::make_shared<LogChannelConfigMock>();

    // Act
    // Inserting a new log channel without a context id
    cfg.UpdateLogChannelMap(ctid, mode1, log_channel1);

    // Inserting a second log channel with existing context id
    cfg.UpdateLogChannelMap(ctid, mode2, log_channel2);

    // Assert
    // Verify that the new log channel with an existing context id was added to the map
    EXPECT_EQ(cfg.ctx_mode_channels_map_.size(), 1);
    EXPECT_EQ(cfg.ctx_mode_channels_map_.begin()->second.size(), 2);
    EXPECT_EQ(cfg.ctx_mode_channels_map_[ctid][mode1], log_channel1);
    EXPECT_EQ(cfg.ctx_mode_channels_map_[ctid][mode2], log_channel2);
}

TEST(LogConfigFlatcfgTest,
     UpdateLogChannelMap_InsertsNewLogChannel_NewLogChannelHasHigherLogLevelWithContextIdAndModeExists) {
    // Arrange
    LogConfigFlatcfg cfg{};
    const ara::core::String& ctid = "TEST";
    const ara::log::LogMode& mode = LogMode::kRemote;
    const std::shared_ptr<LogChannelConfigMock>& log_channel1 = std::make_shared<LogChannelConfigMock>();
    const std::shared_ptr<LogChannelConfigMock>& log_channel2 = std::make_shared<LogChannelConfigMock>();

    // first log channel has loglevel LogLevel::kError
    EXPECT_CALL(*log_channel1, GetDefaultLogLevel()).WillRepeatedly(Return(LogLevel::kError));

    // second log channel has loglevel LogLevel::kInfo
    EXPECT_CALL(*log_channel2, GetDefaultLogLevel()).WillRepeatedly(Return(LogLevel::kInfo));

    // Act
    cfg.UpdateLogChannelMap(ctid, mode, log_channel1);
    cfg.UpdateLogChannelMap(ctid, mode, log_channel2);

    // Assert
    // Verify that the second log channel was updated in the map since it has highest log level
    EXPECT_EQ(cfg.ctx_mode_channels_map_[ctid][mode], log_channel2);
}

TEST(LogConfigFlatcfgTest,
     UpdateLogChannelMap_NewSecondLogChannelIsNotAdded_NewLogChannelHasLowerLogLevelWithContextIdAndModeExists) {
    // Arrange
    LogConfigFlatcfg cfg{};
    const ara::core::String& ctid = "TEST";
    const ara::log::LogMode& mode = LogMode::kRemote;
    const std::shared_ptr<LogChannelConfigMock>& log_channel1 = std::make_shared<LogChannelConfigMock>();
    const std::shared_ptr<LogChannelConfigMock>& log_channel2 = std::make_shared<LogChannelConfigMock>();

    // first log channel has loglevel LogLevel::kError
    EXPECT_CALL(*log_channel1, GetDefaultLogLevel()).WillRepeatedly(Return(LogLevel::kInfo));

    // second log channel has loglevel LogLevel::kInfo
    EXPECT_CALL(*log_channel2, GetDefaultLogLevel()).WillRepeatedly(Return(LogLevel::kError));

    // Act
    cfg.UpdateLogChannelMap(ctid, mode, log_channel1);
    cfg.UpdateLogChannelMap(ctid, mode, log_channel2);

    // Assert
    // Verify that the first log channel was updated in the map since it has highest log level
    EXPECT_EQ(cfg.ctx_mode_channels_map_[ctid][mode], log_channel1);
}
