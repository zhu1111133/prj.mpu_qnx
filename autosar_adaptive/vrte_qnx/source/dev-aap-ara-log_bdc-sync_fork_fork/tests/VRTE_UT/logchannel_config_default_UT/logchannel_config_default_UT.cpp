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
#include "core/mocks/i_log_config_mock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/log_channel_config_default.h"
#undef private

using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;

/// @brief LogChannelConfig class Unit-Tests
///
/// @page LogChannelConfigUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogChannelDefaultConfig_UT
///    :id: TS_UT_LogChannelDefaultConfig
///    :status: accepted
///    :tests: SC_LOG_CONFIG
///    :satisfied_by: UT_TESTFILE_LOGCHANNEL_CONFIG_DEFAULT
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogChannelConfigDefault` class and its members are validated for the logical correctness of their implementation.
///    - Various parameters of default LogChannelConfig are created and checked for the configuration values.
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

class LogChannelDefaultConfig_UT : public ::testing::Test {
   public:
};
namespace logchannel_config_default_ut {

TEST_F(LogChannelDefaultConfig_UT, ctor) {
    LogConfigMock cm{};
    ILogChannelConfig *cfg = new LogChannelConfigDefault<LogConfigMock>{&cm};
    EXPECT_NE(cfg, nullptr);
    delete cfg;
}

TEST_F(LogChannelDefaultConfig_UT, GetNonVerboseMode) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetNonVerboseMode(), kLogDefaultChannelNonVerboseMode);
}

TEST_F(LogChannelDefaultConfig_UT, GetSessionId) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetSessionId(), kLogDefaultChannelSessionId);
}

TEST_F(LogChannelDefaultConfig_UT, GetLogLevel) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetDefaultLogLevel(), kLogDefaultChannelLogLevel);
}

TEST_F(LogChannelDefaultConfig_UT, GetContextId) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetContextId(), kLogDefaultChannelContextId);
}

TEST_F(LogChannelDefaultConfig_UT, GetContextDescription) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetContextDescription(), kLogDefaultChannelContextDescription);
}

TEST_F(LogChannelDefaultConfig_UT, GetLogMode) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetLogMode(), kLogDefaultChannelLogMode);
}

} //namespace logchannel_config_default_ut

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
