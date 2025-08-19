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

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#define private public
#include "src/core/log_cfg_adaptor_flatcfg.cpp"
#undef private
#include "src/ar-21-11/log_cfg_adaptor.cpp"

#define xstr(s) str_(s)
#define str_(s) #s

using namespace bosch::vrte::log::core;
using ::testing::HasSubstr;

char cfg_good[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
char cfg_default[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_DEFAULT);

class LogCfgAdaptorFlatCfg_UT : public ::testing::Test {
   protected:
    LogCfgAdaptorFlatCfg_UT() : sbuf{nullptr} {
    }

    ~LogCfgAdaptorFlatCfg_UT() override = default;

    // Called before each test
    void SetUp() override {
        // Save cerr's buffer
        sbuf = std::cerr.rdbuf();

        // Redirect cerr to our stringstream buffer or any other stream
        std::cerr.rdbuf(buffer.rdbuf());

        buffer.clear();
        buffer.str(std::string());
    }

    // called after each test
    void TearDown() override {
        // When done redirect cerr to its old self
        std::cerr.rdbuf(sbuf);
        sbuf = nullptr;
    }

    std::streambuf* sbuf;
    std::stringstream buffer{};
    LogCfgAdaptorFlatcfg config_adaptor;
};

TEST_F(LogCfgAdaptorFlatCfg_UT, FreeCStr_Succeeds_WithNullString) {
    // Arrange & Act
    config_adaptor.FreeCStr(nullptr);

    // Assert
    SUCCEED();
}

TEST_F(LogCfgAdaptorFlatCfg_UT, AssignCharPtr_Succeeds_WithNullConfigValue) {
    // Arrange
    const char* string1 = "hello batman";
    const char* string2 = "dark knight";

    // Act
    bool result = config_adaptor.AssignCharPtr(&string1, nullptr, string2);

    // Assert
    ASSERT_TRUE(result);
    ASSERT_STREQ(string1, string2);
}

TEST_F(LogCfgAdaptorFlatCfg_UT, GetTotalLogSinks_ReturnsZeroSinks_WithInvalidClusters) {
    // Arrange
    const std::string expected_log = "Wrong parameters, flatbuffer is empty for SWCluster[0]. Skip loading...";
    config_adaptor.clusters_config_.push_back(nullptr);

    // Act
    uint32_t result = config_adaptor.GetTotalLogSinks();

    // Assert
    ASSERT_EQ(result, 0);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

TEST_F(LogCfgAdaptorFlatCfg_UT, LoadMachineConfig_InvalidParameterError_WithInvalidMachineBuffer) {
    // Arrange
    config_adaptor.machine_config_ = nullptr;
    LogCfgLogAndTraceInstantiation outcfg;

    // Act
    auto result = config_adaptor.LoadMachineConfig(&outcfg);

    // Assert
    ASSERT_EQ(result.Error().Value(), static_cast<int32_t>(log_cfg_adaptor_errc::kInvalidParam));
}

TEST_F(LogCfgAdaptorFlatCfg_UT, LoadFlatBufferSWClusters_InvalidParameterError_WithInvalidPtrToSWCLFlatCfgInstance) {
    // Arrange
    const unsigned index = 7;  // random index
    const std::string expected_log = "FlatCfg for SW Cluster is empty for index: 7";
    config_adaptor.flatcfg_cluster_ = nullptr;

    // Act
    auto result = config_adaptor.LoadFlatBufferSWClusters(index);

    // Assert
    ASSERT_EQ(result.Error().Value(), static_cast<int32_t>(log_cfg_adaptor_errc::kInvalidParam));
}

TEST_F(LogCfgAdaptorFlatCfg_UT, LoadSWClusters_InvalidParameterError_WithInvalidPtrToSWCLFlatCfgInstance) {
    // Arrange
    const std::string expected_log = "FlatCfg for cluster is empty";
    config_adaptor.flatcfg_cluster_ = nullptr;

    // Act
    auto result = config_adaptor.LoadSWClusters();

    // Assert
    ASSERT_EQ(result.Error().Value(), static_cast<int32_t>(log_cfg_adaptor_errc::kInvalidParam));
}

TEST_F(LogCfgAdaptorFlatCfg_UT, LoadFlatBufferMachine_InvalidParameterError_WithInvalidPtrToMachineFlatCfgInstance) {
    // Arrange
    const std::string expected_log = "FlatCfg for machine is empty";
    config_adaptor.flatcfg_machine_ = nullptr;

    // Act
    auto result = config_adaptor.LoadFlatBufferMachine();

    // Assert
    ASSERT_EQ(result.Error().Value(), static_cast<int32_t>(log_cfg_adaptor_errc::kInvalidParam));
}

TEST_F(LogCfgAdaptorFlatCfg_UT, LoadSWClusters_InvalidParameterError_WithInvalidPtrToMachineFlatCfgInstance) {
    // Arrange
    const std::string expected_log = "FlatCfg for machine is empty";
    config_adaptor.flatcfg_machine_ = nullptr;

    // Act
    auto result = config_adaptor.LoadMachine();

    // Assert
    ASSERT_EQ(result.Error().Value(), static_cast<int32_t>(log_cfg_adaptor_errc::kInvalidParam));
}
