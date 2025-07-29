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

#include "flatcfg/flatcfg.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "mock_new.h"
#include "mock_flatbuffer.h"
#define private public
#include "src/core/log_cfg_adaptor_flatcfg.cpp"
#undef private
#include "src/ar-21-11/log_cfg_adaptor.cpp"
#include "unmock_flatbuffer.h"

#define xstr(s) str_(s)
#define str_(s) #s

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::InSequence;
using ::testing::Mock;
using ::testing::Return;

char cfg_good[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
char cfg_default[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_DEFAULT);

/// @brief Unit Test of LogCfgAdaptor
///
/// @page LogCfgAdaptor_Tests LogCfgAdaptor Unit Tests
/// @{
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: UT_LogCfgAdaptorFixture
///      :id: TS_UNIT_LOGCFGADAPTOR
///      :status: accepted
///      :tests: SWS_LOG_CFG_ADAPTOR_0001, SWS_LOG_CFG_ADAPTOR_0003, SWS_LOG_CFG_ADAPTOR_0004, SC_FLATCFG_ADAPTER_R21-11
///      :satisfied_by: UT_TESTFILE_LOGCFGADAPTOR
///
///      **Test Scope**
///
///          | Verify the behaviour of LogCfgAdaptor. This tests all elements and methods of the LogCfgAdaptor.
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
///          .. doxygenpage:: LogCfgAdaptor_Unit_Test
///              :project: log-cfg-adaptor
///
/// @endverbatim
/// @}

class UT_LogCfgAdaptorFixture : public ::testing::Test {
   protected:
    UT_LogCfgAdaptorFixture() : sbuf{nullptr} {
    }

    ~UT_LogCfgAdaptorFixture() override = default;

    void UnloadConfigAdaptor() {
        ConfigAdaptor.total_log_sinks = 0U;
        ConfigAdaptor.is_load_success_ = false;
        ConfigAdaptor.is_memory_allocation_success_ = false;
        ConfigAdaptor.machine_config_ = nullptr;
        ConfigAdaptor.machine_config_result_ = ara::core::Result<std::shared_ptr<void>>::FromValue(nullptr);
        ConfigAdaptor.flatcfg_machine_.reset();
        ConfigAdaptor.machines_.clear();

        ConfigAdaptor.clusters_config_result_.clear();
        ConfigAdaptor.flatcfg_cluster_.reset();
        ConfigAdaptor.sw_clusters_.clear();

        for (auto ptr : ConfigAdaptor.clusters_config_) {
            if (ptr) {
                ptr = NULL;
            }
        }
        ConfigAdaptor.clusters_config_.clear();
    }

    static void SetUpTestCase() {
        mockNewPtr = new MockNew();
    }

    static void TearDownTestCase() {
        delete mockNewPtr;
    }

    // Called before each test
    void SetUp() override {
        // Save cerr's buffer
        sbuf = std::cerr.rdbuf();

        // Redirect cerr to our stringstream buffer or any other stream
        std::cerr.rdbuf(buffer.rdbuf());
        buffer.clear();
        buffer.str(std::string());

        is_dltd_flatbuffer_mocked = false;
        is_log_flatbuffer_mocked = false;
    }

    // called after each test
    void TearDown() override {
        // When done redirect cerr to its old self
        std::cerr.rdbuf(sbuf);
        sbuf = nullptr;

        Mock::VerifyAndClearExpectations(mockNewPtr);
        UnloadConfigAdaptor();
    }

    std::streambuf *sbuf;
    std::stringstream buffer{};
};

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_InitializationError_WithoutAnyConfig
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns initialization error when configurion is not deployed.
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoad_InitializationError_WithoutAnyConfig) {
    // Arrange
    const std::string expected_warn_log =  //
        "ECUCFG_ENV_VAR_ROOTFOLDER value is not set.";
    const std::string expected_err_log = "FlatCfg::getSwClusterList failed, cannot load machine config. Error: Root path to the configuration files is invalid";

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_INIT);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_warn_log));
    ASSERT_THAT(buffer.str(), HasSubstr(expected_err_log));
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_LoadFlatBufferSuccessfully_WithValidDaemonConfig
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load operation is successful when suitable LOG configuration is deployed.
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoad_LoadFlatBufferSuccessfully_WithValidDaemonConfig) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_InitializationError_WithNoSWCL
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns initialization error when there are no software clusters
///      | in given config path
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoad_InitializationError_WithNoSWCL) {
    // Arrange
    const std::string expected_log = "No SW Cluster found";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_MACHINE);
    putenv(path);

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_INIT);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_InitializationError_WithMultipleProcessesInPathForClustersConfig
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns initialization error when FlatCfg::getSwClusterList()
///      | fails for clusters config if multiple processes exists in config path
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoad_InitializationError_WithMultipleProcessesInPathForClustersConfig) {
    // Arrange
    const std::string expected_log =
        "FlatCfg::getSwClusterList failed, cannot load clusters config. Error: Configuration folder contains configurations for more than one process";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_MULTIPLE_PROCESSES);
    putenv(path);

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_INIT);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_LoadConfigError_WithEmptyClusterConfig
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns loading error when FlatCfg::load()
///      | fails with empty cluster config is deployed
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoad_LoadConfigError_WithEmptyClusterConfig) {
    // Arrange
    const std::string expected_log = "FlatCfg::load failed, cannot load swcl[0] config. Error: File is empty";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_EMPTY_SWCL_CONFIG);
    putenv(path);

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_LOAD);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_LoadConfigError_WithInvalidDLTDEcuCfg
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns loading error when DLTDFlatBuffer::GetDLTDEcuCfg
///      | returns nullptr
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoad_LoadConfigError_WithInvalidDLTDEcuCfg) {
    // Arrange
    const std::string expected_log = "DLTDFlatBuffer::GetDLTDEcuCfg failed, cannot load machine config";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    is_dltd_flatbuffer_mocked = true;

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_LOAD);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoad_LoadConfigError_WithInvalidLOGEcuCfg
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load returns no error even when LOGFlatBuffer::GetLOGEcuCfg
///      | returns nullptr to continue with loading other clusters
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoad_LoadConfigError_WithInvalidLOGEcuCfg) {
    // Arrange
    const std::string expected_log1 = "LOGFlatBuffer::GetLOGEcuCfg failed, cannot load swcl[0] config";
    const std::string expected_log2 =
        "LoadFlatBufferSWClusters() failed for swcl:0, Error: config load with flatcfg ran into an error. Continuing with loading other clusters...";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    is_log_flatbuffer_mocked = true;

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log1));
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log2));
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoadDaemon_InvalidParameterError_WithInvalidParameters
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon returns invalid parameter error when
///      | config struct passed is a nullptr.
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_InvalidParameterError_WithInvalidParameters) {
    // Arrange & Act
    LogCfgResult ret = log_cfg_load_daemon(nullptr);
    log_cfg_unload_daemon(nullptr);

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_PARAM);
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoadDaemon_LodConfigError_WithoutDaemonConfigElement
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon returns loading error when DaemonConfig is not available
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_LodConfigError_WithoutDaemonConfigElement) {
    // Arrange
    const std::string expected_log = "Machine configuration could not be loaded";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_WITHOUT_DAEMONCONFIG);
    putenv(path);
    LogCfgLogAndTraceInstantiation outcfg;

    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);

    // Act
    ret = log_cfg_load_daemon(&outcfg);

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_ERR_LOAD);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Result for LogCfgLoadDaemon_LoadZeroSinks_WithoutDaemonSinkElement
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon returns loading success even when
///      | DaemonSink is not available with zero logsinks loaded.
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_LoadZeroSinks_WithoutDaemonSinkElement) {
    // Arrange
    const std::string expected_log = "No DaemonSinks are defined for SWCluster[0]. Skip loading...";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_WITHOUT_DAEMONSINK);
    putenv(path);
    LogCfgLogAndTraceInstantiation outcfg;

    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);

    // Act
    ret = log_cfg_load_daemon(&outcfg);

    // Assert
    // loading should be fine but the number of logsinks loaded will be zero
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);
    ASSERT_EQ(outcfg.num_log_sinks, 0U);
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoadDaemon_LoadZeroSinks_WithNoLogSinkDefined
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that number of log sinks is set to zero when no LOGSINK element
///      | is found in the deployed configuration.
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_LoadZeroSinks_WithNoLogSinkDefined) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_NO_LOGSINK);
    putenv(path);
    LogCfgLogAndTraceInstantiation outcfg;

    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);

    // Act
    ret = log_cfg_load_daemon(&outcfg);

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);
    ASSERT_EQ(outcfg.num_log_sinks, 0U);
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoadDaemon_LoadConfigSuccessfully_WithDefaultConfig
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0003`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon operation is successful with config struct set
///      | to default values when LOG elements are missing in the deployed configuration.
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_LoadConfigSuccessfully_WithDefaultConfig) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_DEFAULT);
    putenv(path);
    LogCfgLogAndTraceInstantiation outcfg;

    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);

    // Act
    ret = log_cfg_load_daemon(&outcfg);

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**  LogCfgLoadDaemon_LoadMachineAndClusterConfigSuccessfully_WithValidConfig
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon operation is successful when suitable LOG configuration is deployed.
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_LoadMachineAndClusterConfigSuccessfully_WithValidConfig) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    LogCfgLogAndTraceInstantiation outcfg;

    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);

    // Act
    ret = log_cfg_load_daemon(&outcfg);
    log_cfg_unload_daemon(&outcfg);

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoadDaemon_LoadConfigSuccessfully_WithMultipleSWCL
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon operation is successful with multiple
///      | software clusters defined
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_LoadConfigSuccessfully_WithMultipleSWCL) {
    // Arrange
    const std::string expected_log1 = "Cluster configuration could not be loaded for Cluster[1]";
    const std::string expected_log2 = "No DaemonSinks are defined for SWCluster[1]. Skip loading...";
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_MULTIPLE_SWCL);
    putenv(path);
    LogCfgLogAndTraceInstantiation outcfg;
    uint32_t num_sinks_swclA, num_sinks_swclB, num_sinks_swclC, total_sinks;
    num_sinks_swclA = 3U;
    num_sinks_swclB = 0U;
    num_sinks_swclC = 1U;
    total_sinks = num_sinks_swclA + num_sinks_swclB + num_sinks_swclC;

    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);

    // Act
    ret = log_cfg_load_daemon(&outcfg);

    // Assert
    ASSERT_EQ(ret, LogCfgResult::LOGCFG_RESULT_OK);
    ASSERT_EQ(outcfg.num_log_sinks, total_sinks);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log1));
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log2));

    log_cfg_unload_daemon(&outcfg);
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgUnloadDaemon_Succeeds_WithConfigLoadedSuccessfully
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_unload_daemon operation is successful when the config struct loaded successfully
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgUnloadDaemon_Succeeds_WithConfigLoadedSuccessfully) {
    // Arrange
    LogCfgLogAndTraceInstantiation outcfg1 = {0, nullptr, 0, nullptr, 0, nullptr};
    LogCfgLogAndTraceInstantiation outcfg2 = {0, nullptr, 0, nullptr, 1, new LogCfgLogSink()};
    outcfg2.log_sinks->dls_path = nullptr;
    outcfg2.log_sinks->dls_context_id = nullptr;
    outcfg2.log_sinks->dls_context_description = nullptr;
    outcfg2.log_sinks->dls_application_id = nullptr;
    outcfg2.log_sinks->dls_application_description = nullptr;
    ConfigAdaptor.is_load_success_ = true;

    // Act
    log_cfg_unload_daemon(&outcfg1);
    log_cfg_unload_daemon(&outcfg2);

    // Assert
    SUCCEED();
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgUnloadDaemon_Succeeds_WithConfigIsNotLoaded
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_unload_daemon operation is successful when the config is not loaded.
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgUnloadDaemon_Succeeds_WithConfigIsNotLoaded) {
    // Arrange
    LogCfgLogAndTraceInstantiation outcfg = {0, nullptr, 0, nullptr, 0, nullptr};

    // Act
    log_cfg_unload_daemon(&outcfg);

    // Assert
    SUCCEED();
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoadDaemon_LoadingError_InvalidSWCLFCName
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0004`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon returns loading error when the deployed cluster
///      | configuration is not associated with LOG function cluster.
///
/// @endverbatim

/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_LoadingError_InvalidSWCLFCName) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_MISMATCH_SWCL_FCNAME);
    putenv(path);

    const std::string expected_log =
        "FlatCfg::load failed, cannot load swcl[0] config. Error: Unexpected function cluster name";
    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(LogCfgResult::LOGCFG_RESULT_ERR_LOAD, ret);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

/// @page LogCfgAdaptor_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** LogCfgLoadDaemon_LoadingError_InvalidMachineFCName
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0004`
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon returns loading error when the deployed machine
///      | configuration is not associated with DLTD function cluster.
///
/// @endverbatim
/// @}

TEST_F(UT_LogCfgAdaptorFixture, LogCfgLoadDaemon_LoadingError_InvalidMachineFCName) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_MISMATCH_MACHINE_FCNAME);
    putenv(path);

    const std::string expected_log =
        "FlatCfg::load failed, cannot load machine config. Error: Unexpected function cluster name";
    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(LogCfgResult::LOGCFG_RESULT_ERR_LOAD, ret);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}
