//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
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
EXCLUDE_COVERAGE_END

#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "core/log_channel_config_flatcfg.h"
#include "flatcfg/flatcfg.h"
#include "mock_flatbuffer.h"

#define private public
#include "core/log_config_flatcfg.cpp"
#undef private

#include "core/mocks/i_log_channel_config_mock.h"
#include "flatcfg_mock.h"
#include "unmock_flatbuffer.h"

#define xstr(s) str_(s)
#define str_(s) #s

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Return;

using namespace ara::core;
using namespace bosch::vrte::log;
using bosch::vrte::log::core::LogConfigFlatcfg;

/// @brief LogConfigFlatcfg class Unit-Tests
///
/// @page LogConfigFlatcfgUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogConfigFlatcfg_UT
///    :id: TS_UT_LogConfigFlatcfg
///    :status: accepted
///    :tests: SC_LOG_CONFIG
///    :satisfied_by: UT_TESTFILE_LOG_CONFIG_FLATCFG
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::core::LogConfigFlatcfg` class and its APIs are verified for their logical correctness.
///    - An instance of ``LogConfigFlatcfg`` is created by the LOG library within the user process to read in and store the LOG configuration.
///    - This test involves verification of the class's APIs and data-members, especially for edge-cases/boundary values.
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

class LogConfigFlatcfg_UT : public ::testing::Test {
   protected:
    LogConfigFlatcfg_UT() : sbuf{nullptr} {
    }

    ~LogConfigFlatcfg_UT() override = default;

    static void SetUpTestCase() {
        mockFlatCfgPtr = new FlatCfgMock;
        is_log_flatbuffer_mocked = false;
    }

    static void TearDownTestCase() {
        delete mockFlatCfgPtr;
    }

    // Called before each test
    void SetUp() override {
        // Save cerr's buffer
        sbuf = std::cerr.rdbuf();

        // Redirect cerr to our stringstream buffer or any other stream
        std::cerr.rdbuf(buffer.rdbuf());

        buffer.clear();
        buffer.str(std::string());

        signal(SIGABRT, &abort_handler);
    }

    // called after each test
    void TearDown() override {
        // When done redirect cerr to its old self

        if (!mockFlatCfgPtr) {
            ::testing::Mock::VerifyAndClearExpectations(mockFlatCfgPtr);
        }

        std::cerr.rdbuf(sbuf);
        sbuf = nullptr;
    }

    /**
     * @brief Create simulate Flat Buffer Data instead of reading from Flatcfg binary file
     *
     */
    void createFilledFlatBuffer() {
        // DltContext builder
        flatbuffers::Offset<LOGFlatBuffer::DltContext> m_dltContext;
        m_dltContext = LOGFlatBuffer::CreateDltContextDirect(m_flatBufBuilder);
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltContext>> m_dltContexts = {m_dltContext};

        // DltSinkUser builder
        flatbuffers::Offset<LOGFlatBuffer::DltSinkUser> m_dltSinkUser;
        m_dltSinkUser = LOGFlatBuffer::CreateDltSinkUserDirect(m_flatBufBuilder);
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltSinkUser>> m_dltSinkUsers = {m_dltSinkUser};

        // DltSinksDaemon builder
        flatbuffers::Offset<LOGFlatBuffer::DltSinkDaemon> m_dltSinkDaemon;
        m_dltSinkDaemon = LOGFlatBuffer::CreateDltSinkDaemonDirect(m_flatBufBuilder);
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltSinkDaemon>> m_dltSinksDaemon = {m_dltSinkDaemon};

        // DltApplications builder
        flatbuffers::Offset<LOGFlatBuffer::DltApplication> m_dltApplication;
        m_dltApplication = LOGFlatBuffer::CreateDltApplicationDirect(m_flatBufBuilder, nullptr, "TEST", "TEST");
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltApplication>> m_dltApplications = {m_dltApplication};

        // Userconfigs builder
        flatbuffers::Offset<LOGFlatBuffer::UserConfig> m_userConfig;
        m_userConfig =
            LOGFlatBuffer::CreateUserConfigDirect(m_flatBufBuilder, nullptr, 0, false, false, nullptr, nullptr, 0,
                                                  nullptr, nullptr, nullptr, nullptr, nullptr, 0, 0, m_dltApplication);
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::UserConfig>> m_userConfigs = {m_userConfig};

        // LOGECUcfg builder
        flatbuffers::Offset<LOGFlatBuffer::LOGEcuCfg> m_logEcucfg;
        m_logEcucfg =
            LOGFlatBuffer::CreateLOGEcuCfgDirect(m_flatBufBuilder, "LOG", 0, 0, &m_dltSinksDaemon, &m_userConfigs,
                                                 &m_dltSinkUsers, &m_dltApplications, &m_dltContexts);
        m_flatBufBuilder.Finish(m_logEcucfg);

        // Copy flatbuffer data to an array
        m_flatBuf = std::make_shared<std::array<uint8_t, 2100>>();
        for (flatbuffers::uoffset_t i = 0; i < std::min(m_flatBufBuilder.GetSize(), 2100U); i++) {
            m_flatBuf->at(i) = m_flatBufBuilder.GetBufferPointer()[i];
        }
    }

    void createCustomFlatBuffer(
        const char *functionCluster = nullptr, int32_t versionMajor = 0, int32_t versionMinor = 0,
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltSinkDaemon>> *dltSinksDaemon = nullptr,
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::UserConfig>> *userConfig = nullptr,
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltSinkUser>> *dltSinksUser = nullptr,
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltApplication>> *dltApplication = nullptr,
        const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltContext>> *dltContext = nullptr) {
        flatbuffers::Offset<LOGFlatBuffer::LOGEcuCfg> m_logEcucfg;
        m_logEcucfg =
            LOGFlatBuffer::CreateLOGEcuCfgDirect(m_flatBufBuilder, functionCluster, versionMajor, versionMinor,
                                                 dltSinksDaemon, userConfig, dltSinksUser, dltApplication, dltContext);
        m_flatBufBuilder.Finish(m_logEcucfg);

        // Copy flatbuffer data to an array
        m_flatBuf = std::make_shared<std::array<uint8_t, 2100>>();
        for (flatbuffers::uoffset_t i = 0; i < std::min(m_flatBufBuilder.GetSize(), 2100U); i++) {
            m_flatBuf->at(i) = m_flatBufBuilder.GetBufferPointer()[i];
        }
    }

    std::streambuf *sbuf;
    std::stringstream buffer{};
    flatbuffers::FlatBufferBuilder m_flatBufBuilder;
    std::shared_ptr<std::array<uint8_t, 2100>> m_flatBuf;
};
namespace logchannelconfigflatcfg_ut {

TEST_F(LogConfigFlatcfg_UT, loadLogFlatBuffer_getSwClusterList_empty) {
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>())));
    EXPECT_CALL(*mockFlatCfgPtr, load(_))
        .WillRepeatedly(Return(Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidSWCLName)));
    LogConfigFlatcfg g_LogConfigFlatcfg;
}
TEST_F(LogConfigFlatcfg_UT, loadLogFlatBuffer_getSwClusterList_fail) {
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidConfigPath)));
    LogConfigFlatcfg g_LogConfigFlatcfg;
}
TEST_F(LogConfigFlatcfg_UT, loadLogFlatBuffer_load_fail) {
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_))
        .WillRepeatedly(Return(Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidSWCLName)));
    LogConfigFlatcfg g_LogConfigFlatcfg;
}
TEST_F(LogConfigFlatcfg_UT, loadLogFlatBuffer_true) {
    createFilledFlatBuffer();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));
    LogConfigFlatcfg g_LogConfigFlatcfg;
}
TEST_F(LogConfigFlatcfg_UT, ProcessFlatBuffer_GetLOGEcuCfg_null) {
    createFilledFlatBuffer();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));
    is_log_flatbuffer_mocked = true;
    LogConfigFlatcfg g_LogConfigFlatcfg;
    is_log_flatbuffer_mocked = false;
}
TEST_F(LogConfigFlatcfg_UT, ProcessFlatBuffer_UserCfg_null) {
    createCustomFlatBuffer("LOG", 0, 0, nullptr, nullptr);
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));
    LogConfigFlatcfg g_LogConfigFlatcfg;
}
TEST_F(LogConfigFlatcfg_UT, ProcessFlatBuffer_UserCfgSize_fail) {
    std::vector<flatbuffers::Offset<LOGFlatBuffer::UserConfig>> p_userConfigs = {};
    createCustomFlatBuffer("LOG", 0, 0, nullptr, &p_userConfigs);
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));
    LogConfigFlatcfg g_LogConfigFlatcfg;
}
TEST_F(LogConfigFlatcfg_UT, ProcessFlatBufferParseSinks_LogLevel_kFile) {
    flatbuffers::Offset<LOGFlatBuffer::LOGEcuCfg> m_logEcucfg_internal;
    flatbuffers::FlatBufferBuilder m_flatBufBuilder_internal;
    std::shared_ptr<std::array<uint8_t, 2100>> m_flatBuf_internal;

    flatbuffers::Offset<LOGFlatBuffer::DltSinkUser> m_dltSinkUser_internal;
    m_dltSinkUser_internal = LOGFlatBuffer::CreateDltSinkUserDirect(m_flatBufBuilder_internal, nullptr, 2);
    const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltSinkUser>> m_dltSinkUsers_internal = {
        m_dltSinkUser_internal};

    flatbuffers::Offset<LOGFlatBuffer::UserConfig> m_userConfig_internal;
    m_userConfig_internal = LOGFlatBuffer::CreateUserConfigDirect(m_flatBufBuilder_internal);
    const std::vector<flatbuffers::Offset<LOGFlatBuffer::UserConfig>> m_userConfigs_internal = {m_userConfig_internal};

    m_logEcucfg_internal = LOGFlatBuffer::CreateLOGEcuCfgDirect(m_flatBufBuilder_internal, "LOG", 0, 0, nullptr,
                                                                &m_userConfigs_internal, &m_dltSinkUsers_internal);
    m_flatBufBuilder_internal.Finish(m_logEcucfg_internal);

    m_flatBuf_internal = std::make_shared<std::array<uint8_t, 2100>>();
    std::copy(m_flatBufBuilder_internal.GetBufferPointer(),
              m_flatBufBuilder_internal.GetBufferPointer() + m_flatBufBuilder_internal.GetSize(),
              m_flatBuf_internal->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_internal);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));
    LogConfigFlatcfg g_LogConfigFlatcfg;
}

TEST_F(LogConfigFlatcfg_UT, ProcessFlatBufferParseSinks_Sinks_NotSet) {
    flatbuffers::Offset<LOGFlatBuffer::LOGEcuCfg> m_logEcucfg_internal;
    flatbuffers::FlatBufferBuilder m_flatBufBuilder_internal;
    std::shared_ptr<std::array<uint8_t, 2100>> m_flatBuf_internal;

    flatbuffers::Offset<LOGFlatBuffer::UserConfig> m_userConfig_internal;
    m_userConfig_internal = LOGFlatBuffer::CreateUserConfigDirect(m_flatBufBuilder_internal, nullptr, 0);
    const std::vector<flatbuffers::Offset<LOGFlatBuffer::UserConfig>> m_userConfigs_internal = {m_userConfig_internal};

    m_logEcucfg_internal =
        LOGFlatBuffer::CreateLOGEcuCfgDirect(m_flatBufBuilder_internal, "LOG", 0, 0, nullptr, &m_userConfigs_internal);
    m_flatBufBuilder_internal.Finish(m_logEcucfg_internal);

    m_flatBuf_internal = std::make_shared<std::array<uint8_t, 2100>>();
    std::copy(m_flatBufBuilder_internal.GetBufferPointer(),
              m_flatBufBuilder_internal.GetBufferPointer() + m_flatBufBuilder_internal.GetSize(),
              m_flatBuf_internal->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_internal);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));
    LogConfigFlatcfg g_LogConfigFlatcfg;
}
TEST_F(LogConfigFlatcfg_UT, UpdateLogChannelMap_ctxid_empty) {
    createFilledFlatBuffer();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));

    LogConfigFlatcfg g_LogConfigFlatcfg{};
    std::unordered_map<LogMode, std::shared_ptr<ILogChannelConfig>> logmode_logchannel{};
    std::shared_ptr<core::LogChannelConfigFlatcfg<LogConfigFlatcfg>> cfg_lc{};
    ara::log::internal::StringType ctid = "";
    ara::log::LogMode mode = LogMode::kFile;
    (void)logmode_logchannel.emplace(mode, cfg_lc);
    (void)g_LogConfigFlatcfg.ctx_mode_channels_map_.emplace(ctid, logmode_logchannel);
    g_LogConfigFlatcfg.UpdateLogChannelMap(ctid, mode, cfg_lc);

    g_LogConfigFlatcfg.GetAllLogChannelConfig("");
    g_LogConfigFlatcfg.GetLogChannelConfigWithMode("", mode);
    g_LogConfigFlatcfg.IsConsoleUsed();
    g_LogConfigFlatcfg.IsDLTDUsed();
    g_LogConfigFlatcfg.IsConfigLoaded();
    g_LogConfigFlatcfg.GetDisableLogging();
    g_LogConfigFlatcfg.GetLibQueueSize();
    g_LogConfigFlatcfg.GetApplicationId();
    g_LogConfigFlatcfg.GetApplicationDescription();
}

TEST_F(LogConfigFlatcfg_UT, UpdateLogChannelMap_LogMode_exist) {
    flatbuffers::Offset<LOGFlatBuffer::LOGEcuCfg> m_logEcucfg_internal;
    flatbuffers::FlatBufferBuilder m_flatBufBuilder_internal;
    std::shared_ptr<std::array<uint8_t, 2100>> m_flatBuf_internal;

    flatbuffers::Offset<LOGFlatBuffer::UserConfig> m_userConfig_internal;
    m_userConfig_internal = LOGFlatBuffer::CreateUserConfigDirect(m_flatBufBuilder_internal);
    const std::vector<flatbuffers::Offset<LOGFlatBuffer::UserConfig>> m_userConfigs_internal = {m_userConfig_internal};

    flatbuffers::Offset<LOGFlatBuffer::DltContext> m_dltContext_internal =
        LOGFlatBuffer::CreateDltContextDirect(m_flatBufBuilder_internal, nullptr, "1", nullptr);

    flatbuffers::Offset<LOGFlatBuffer::DltSinkUser> m_dltSinkUser_internal_1;
    m_dltSinkUser_internal_1 =
        LOGFlatBuffer::CreateDltSinkUserDirect(m_flatBufBuilder_internal, nullptr, 1, false, 0, m_dltContext_internal);

    flatbuffers::Offset<LOGFlatBuffer::DltSinkUser> m_dltSinkUser_internal_2;
    m_dltSinkUser_internal_2 =
        LOGFlatBuffer::CreateDltSinkUserDirect(m_flatBufBuilder_internal, nullptr, 2, false, 0, m_dltContext_internal);

    flatbuffers::Offset<LOGFlatBuffer::DltSinkUser> m_dltSinkUser_internal_3;
    m_dltSinkUser_internal_3 =
        LOGFlatBuffer::CreateDltSinkUserDirect(m_flatBufBuilder_internal, nullptr, 1, false, 1, m_dltContext_internal);
    flatbuffers::Offset<LOGFlatBuffer::DltSinkUser> m_dltSinkUser_internal_4;
    m_dltSinkUser_internal_4 =
        LOGFlatBuffer::CreateDltSinkUserDirect(m_flatBufBuilder_internal, nullptr, 1, false, 2, m_dltContext_internal);

    const std::vector<flatbuffers::Offset<LOGFlatBuffer::DltSinkUser>> m_dltSinkUsers_internal = {
        m_dltSinkUser_internal_1, m_dltSinkUser_internal_2, m_dltSinkUser_internal_3, m_dltSinkUser_internal_4};

    m_logEcucfg_internal = LOGFlatBuffer::CreateLOGEcuCfgDirect(m_flatBufBuilder_internal, "LOG", 0, 0, nullptr,
                                                                &m_userConfigs_internal, &m_dltSinkUsers_internal);
    m_flatBufBuilder_internal.Finish(m_logEcucfg_internal);

    m_flatBuf_internal = std::make_shared<std::array<uint8_t, 2100>>();
    std::copy(m_flatBufBuilder_internal.GetBufferPointer(),
              m_flatBufBuilder_internal.GetBufferPointer() + m_flatBufBuilder_internal.GetSize(),
              m_flatBuf_internal->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_internal);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));

    LogConfigFlatcfg g_LogConfigFlatcfg{};
    (void)g_LogConfigFlatcfg.GetLogChannelConfigWithMode("", LogMode::kFile);
    (void)g_LogConfigFlatcfg.GetApplicationId();
    (void)g_LogConfigFlatcfg.GetApplicationDescription();
}
TEST_F(LogConfigFlatcfg_UT, GetLogChannelConfigWithMode_Channel_null) {
    createFilledFlatBuffer();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));

    LogConfigFlatcfg g_LogConfigFlatcfg{};
    g_LogConfigFlatcfg.is_load_success_ = false;
    (void)g_LogConfigFlatcfg.GetLogChannelConfigWithMode("", LogMode::kFile);
    (void)g_LogConfigFlatcfg.GetAllLogChannelConfig("TEST");

    (void)g_LogConfigFlatcfg.GetDisableLogging();
}
TEST_F(LogConfigFlatcfg_UT, GetLibQueueSize_pass) {
    flatbuffers::Offset<LOGFlatBuffer::LOGEcuCfg> m_logEcucfg_internal;
    flatbuffers::FlatBufferBuilder m_flatBufBuilder_internal;
    std::shared_ptr<std::array<uint8_t, 2100>> m_flatBuf_internal;

    flatbuffers::Offset<LOGFlatBuffer::UserConfig> m_userConfig_internal;
    m_userConfig_internal = LOGFlatBuffer::CreateUserConfigDirect(m_flatBufBuilder_internal, nullptr, 1);
    const std::vector<flatbuffers::Offset<LOGFlatBuffer::UserConfig>> m_userConfigs_internal = {m_userConfig_internal};

    m_logEcucfg_internal =
        LOGFlatBuffer::CreateLOGEcuCfgDirect(m_flatBufBuilder_internal, "LOG", 0, 0, nullptr, &m_userConfigs_internal);
    m_flatBufBuilder_internal.Finish(m_logEcucfg_internal);

    m_flatBuf_internal = std::make_shared<std::array<uint8_t, 2100>>();
    std::copy(m_flatBufBuilder_internal.GetBufferPointer(),
              m_flatBufBuilder_internal.GetBufferPointer() + m_flatBufBuilder_internal.GetSize(),
              m_flatBuf_internal->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_internal);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"LOG"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillRepeatedly(Return(result_ptr));
    LogConfigFlatcfg g_LogConfigFlatcfg;
    g_LogConfigFlatcfg.is_load_success_ = true;

    (void)g_LogConfigFlatcfg.GetLibQueueSize();
}

}  // namespace logchannelconfigflatcfg_ut

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
