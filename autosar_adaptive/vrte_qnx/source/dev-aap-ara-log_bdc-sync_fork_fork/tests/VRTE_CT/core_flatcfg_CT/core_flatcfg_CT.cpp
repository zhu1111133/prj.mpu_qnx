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

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include <core/log_channel_config_flatcfg.h>
#include <core/log_config_flatcfg.h>
#undef private

using ara::log::LogLevel;
using ara::log::LogMode;
using bosch::vrte::log::core::LogConfigFlatcfg;

/// @brief This test checks an empty LOG ecucfg configuration
TEST(Core_Flatcfg_CT, no_config) {
    const char* ecufcg_env = "ECUCFG_ENV_VAR_ROOTFOLDER";
    char* ecucfg_value = strdup(getenv(ecufcg_env));
    unsetenv(ecufcg_env);

    LogConfigFlatcfg lc{};

    EXPECT_TRUE(lc.GetAllLogChannelConfig("NONE").empty());

    EXPECT_EQ(lc.GetDisableLogging().HasValue(), false);
    EXPECT_EQ(lc.GetLibQueueSize().HasValue(), false);
    EXPECT_EQ(lc.GetApplicationId().HasValue(), false);
    EXPECT_EQ(lc.GetApplicationDescription().HasValue(), false);

    setenv(ecufcg_env, ecucfg_value, 1);
    free(ecucfg_value);
}

/// @brief This test checks the well written LOG ecucfg configuration
TEST(loadingEcuCfg, wellWrittenEcucfg) {
    LogConfigFlatcfg lc{};
    ASSERT_EQ(lc.is_load_success_, true);

    EXPECT_EQ(lc.GetDisableLogging(), false);
    EXPECT_EQ(lc.GetDisableLogging().Value(), false);
    EXPECT_EQ(lc.GetApplicationId().Value(), ara::core::String("DIAG"));
    EXPECT_EQ(lc.GetApplicationDescription().Value(), ara::core::String("dia-aap-diagnostic-manager"));

    auto cc_map = lc.GetAllLogChannelConfig("CTXT");
    ASSERT_FALSE(cc_map.empty());

    for (auto mode_it : cc_map) {
        auto cc = mode_it.second;
        ASSERT_NE(cc, nullptr);

        EXPECT_EQ(cc->GetNonVerboseMode().Value(), false);
        EXPECT_EQ(cc->GetContextId().Value(), "CTXT");
        EXPECT_EQ(cc->GetDefaultLogLevel().Value(), LogLevel::kVerbose);
        EXPECT_EQ(cc->GetContextDescription().Value(), "Some description");
        EXPECT_EQ(cc->GetLogMode().Value(), LogMode::kRemote);
    }

    cc_map = lc.GetAllLogChannelConfig("OTHR");
    ASSERT_FALSE(cc_map.empty());

    for (auto mode_it : cc_map) {
        auto cc = mode_it.second;
        ASSERT_NE(cc, nullptr);

        EXPECT_EQ(cc->GetNonVerboseMode().Value(), false);
        EXPECT_EQ(cc->GetContextId().Value(), "OTHR");
        EXPECT_EQ(cc->GetDefaultLogLevel().Value(), LogLevel::kInfo);
        EXPECT_EQ(cc->GetContextDescription().Value(), "Bla");
        EXPECT_EQ(cc->GetLogMode().Value(), LogMode::kConsole);
    }
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
