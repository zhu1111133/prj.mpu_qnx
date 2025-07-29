//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// (c) 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "mock_flatcfg.h"
#include "log_cfg_adaptor.h"

#define xstr(s) str_(s)
#define str_(s) #s

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Mock;
using ::testing::Return;

using namespace ara::core;

/// @brief Component Test of LogCfgAdaptor
///
/// @page LogCfgAdaptor_CT LogCfgAdaptor Component Tests
/// @{
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: CT_LogCfgAdaptorExtFixture
///      :id: TS_COMPONENT_LOGCFGADAPTOR
///      :status: accepted
///      :tests: SC_FLATCFG_ADAPTER_R21-11, PUB_LOG_CFG_IFACE
///      :satisfied_by: CT_TESTFILE_LOGCFGADAPTOR
///
///      **Test Scope**
///
///          | Verify the behaviour of LogCfgAdaptor. This tests behavior of the LogCfgAdaptor regarding SWCL list and machine.
///
///      **Test Design**
///
///          | Googletest Framework is used.
///
///      **Expected Test Result**
///
///          | All test-cases must pass successfully, without reporting any errors.
///
///      **Test Cases:**
///
///          .. doxygenpage:: LogCfgAdaptor_CT_cases
///              :project: log-cfg-adaptor
///
/// @endverbatim
/// @}

class CT_LogCfgAdaptorExtFixture : public ::testing::Test {
   protected:
    CT_LogCfgAdaptorExtFixture() : sbuf{nullptr} {
    }

    ~CT_LogCfgAdaptorExtFixture() override = default;

    static void SetUpTestCase() {
        mockFlatCfgPtr = new MockFlatCfg();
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
    }

    // called after each test
    void TearDown() override {
        // When done redirect cerr to its old self
        std::cerr.rdbuf(sbuf);
        sbuf = nullptr;

        Mock::VerifyAndClearExpectations(mockFlatCfgPtr);
    }

    std::streambuf* sbuf;
    std::stringstream buffer{};
};

/// @page LogCfgAdaptor_CT_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_InitializationError_WithNoMachine
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns initialization error when no machine is found.
/// @endverbatim
/// @}

TEST_F(CT_LogCfgAdaptorExtFixture, LogCfgLoad_InitializationError_WithNoMachine) {
    // Arrange
    const std::string expected_log = "No Machine found";

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>())));

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_INIT);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

/// @page LogCfgAdaptor_CT_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_InitializationError_WithMultipleProcessesInPathForMachineConfig
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns initialization error when FlatCfg::getSwClusterList()
///      | fails for machine config
/// @endverbatim
/// @}

TEST_F(CT_LogCfgAdaptorExtFixture, LogCfgLoad_InitializationError_WithMultipleProcessesInPathForMachineConfig) {
    // Arrange
    const std::string expected_log =
        "FlatCfg::getSwClusterList failed, cannot load machine config. Error: Configuration folder contains configurations for more than one process";

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromError(flatcfg::FlatCfgErrorCode::kMultipleProcessesInPath)));

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_INIT);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

/// @page LogCfgAdaptor_CT_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_LoadConfigError_WithInvalidMachine
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns loading error when invalid machine is found.
/// @endverbatim
/// @}

TEST_F(CT_LogCfgAdaptorExtFixture, LogCfgLoad_LoadConfigError_WithInvalidMachine) {
    // Arrange
    const std::string expected_log1 =
        "The number of machines configured is more than one, Size: 2. Reading configuration from first machine only...";
    const std::string expected_log2 = "FlatCfg::load failed, cannot load machine config. Error: Invalid SWCluster name";

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"Machine1", "Machine2"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("Machine1")))
        .WillOnce(Return(Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidSWCLName)));

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_LOAD);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log1));
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log2));
}
