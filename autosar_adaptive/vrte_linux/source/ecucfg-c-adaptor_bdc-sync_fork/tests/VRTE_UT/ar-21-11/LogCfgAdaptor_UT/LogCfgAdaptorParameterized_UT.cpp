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
/// @defgroup LogCfgAdaptorParameterized_Tests LogCfgAdaptorParameterized Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: LogCfgAdaptorParameterizedTestFixture
///      :id: TS_UNIT_LOGCFGADAPTORPARAMETERIZED
///      :status: accepted
///      :tests: SWS_LOG_CFG_ADAPTOR_0001, SC_FLATCFG_ADAPTER_R21-11
///      :satisfied_by: UT_TESTFILE_LOGCFGADAPTORPARAMETERIZED
///
///      **Test Scope**
///
///      | Verify the behaviour of LogCfgAdaptor when memory allocation fails
///
///      **Test Design**
///
///      | Googletest Framework is used.
///
///      **Expected Test Result**
///
///      | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: LogCfgAdaptorParameterized_Unit_Test
///         :project: log-cfg-adaptor
/// @endverbatim

class LogCfgAdaptorParameterizedTestFixture
    : public ::testing::TestWithParam<std::tuple<char *, AllocateMemoryForCfgElement>> {
   protected:
    LogCfgAdaptorParameterizedTestFixture() : sbuf{nullptr} {
    }

    ~LogCfgAdaptorParameterizedTestFixture() override = default;

    void UnloadConfigAdaptor() {
        ConfigAdaptor.total_log_sinks = 0;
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
    }

    std::streambuf *sbuf;
    std::stringstream buffer{};
    const std::string expected_log = "Could not allocate memory";
};

/// @addtogroup LogCfgAdaptorParameterized_Unit_Test
/// @verbatim embed:rst:leading-slashes
/// **Test Case: LogCfgLoadDaemon_LoadZeroSinks_MemoryAllocationFails
/// **Tests:** SWS_LOG_CFG_ADAPTOR_0001
///
/// **Expected Result:**
///
///      | Verify that log_cfg_load_daemon returns loading error when memory allocation fails.
/// @endverbatim

TEST_P(LogCfgAdaptorParameterizedTestFixture, LogCfgLoadDaemon_LoadZeroSinks_MemoryAllocationFails) {
    // Arrange
    char *path = std::get<0>(GetParam());
    putenv(path);

    AllocateMemoryForCfgElement cfg_element_index = std::get<1>(GetParam());
    LogCfgLogAndTraceInstantiation outcfg;
    is_new_works = true;

    InSequence s;
    EXPECT_CALL(*mockNewPtr, mockNew()).Times(cfg_element_index);
    EXPECT_CALL(*mockNewPtr, mockNew())
        .WillOnce([]() {
            is_new_works = false;
            return nullptr;
        })
        .RetiresOnSaturation();
    EXPECT_CALL(*mockNewPtr, mockNew()).Times(AnyNumber()).RetiresOnSaturation();

    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(ret, LOGCFG_RESULT_OK);

    // Act
    ret = log_cfg_load_daemon(&outcfg);

    // Assert
    ASSERT_EQ(outcfg.num_log_sinks, 0U);
    ASSERT_THAT(buffer.str(), HasSubstr(memory_failure_messages[static_cast<int>(cfg_element_index)]));
    UnloadConfigAdaptor();
}

INSTANTIATE_TEST_CASE_P(
    LogCfgAdaptorMemoryAllocationTests, LogCfgAdaptorParameterizedTestFixture,
    ::testing::Values(
        //              cfg_env   cfg_parameter
        std::make_tuple(cfg_good, VRTE_OFFLINE_LOG_STORAGE_DELIMITER), std::make_tuple(cfg_good, ECU_ID),
        std::make_tuple(cfg_good, NUM_LOG_SINKS), std::make_tuple(cfg_good, VRTE_OVERWRITE_STRATEGY),
        std::make_tuple(cfg_good, DLS_PATH), std::make_tuple(cfg_good, DLS_CONTEXT_ID),
        std::make_tuple(cfg_good, DLS_CONTEXT_DESCRIPTION), std::make_tuple(cfg_good, DLS_APPLICATION_ID),
        std::make_tuple(cfg_good, DLS_APPLICATION_DESCRIPTION), std::make_tuple(cfg_default, DLS_CONTEXT_ID),
        std::make_tuple(cfg_default, DLS_CONTEXT_DESCRIPTION), std::make_tuple(cfg_default, DLS_APPLICATION_ID),
        std::make_tuple(cfg_default, DLS_APPLICATION_DESCRIPTION)));
