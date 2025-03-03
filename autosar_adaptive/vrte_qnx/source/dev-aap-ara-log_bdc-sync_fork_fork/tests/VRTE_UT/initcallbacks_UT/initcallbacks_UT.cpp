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
#include "core/log_level_conversion.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <ara/core/initialization.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "RemoteSinkMock.h"
#include "RingBufferMock.h"
#include "core/mocks/i_log_buffer_mock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/log_config_flatcfg.h"
#include "core/log_manager.h"
#include "core/log_manager_base.h"
#undef private

#define xstr(s) str_(s)
#define str_(s) #s

using testing::_;
using testing::Return;
using namespace bosch::vrte::log;
using namespace bosch::vrte::log::ipc;
using bosch::vrte::log::ILogManager;
using bosch::vrte::log::core::ILogReceiver;
using testing::HasSubstr;
using testing::internal::CaptureStderr;
using testing::internal::GetCapturedStderr;

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features, ara::core::Result<ara::core::InitializationStatus>* result);
extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result);
void get_env_ipc_path();

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @brief InitCallbacks class Unit-Tests
///
/// @page InitCallbacksUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: InitCallbacks_UT
///    :id: TS_UT_InitCallbacks
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_INITCALLBACKS
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:func:`ara_core_fcinit` class and its members are validated for the logical correctness of their implementation.
///    - Ara core is initialized with Vector instance and Result instance with a valid as well as invalid data.
///    - The object is then checked for any error occurances in case of invalid data.
///    - In case of valid data, the object is cross checked for the validity of data using Expect calls.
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

class InitCallbacks_UT : public ::testing::Test {
   public:
    void SetUp() override {
        signal(SIGABRT, &abort_handler);
    }

    void TearDown() override {
    }

    RemoteSinkMockWrapper rsmw_;
};

namespace initcallbacks_ut {

TEST_F(InitCallbacks_UT, AraCoreFcInit_FeaturesNull_Failed) {
    ara::core::Result<ara::core::InitializationStatus> result;

    ASSERT_DEATH(
        { ara_core_fcinit(nullptr, &result); },
        "\\[ARA::LOG\\]\\[LIB\\] Initialization Error: Either the ptr to the Feature vector or Result is nullptr!");
}

TEST_F(InitCallbacks_UT, AraCoreFcInit_ResultNull_Failed) {
    ara::core::Vector<ara::core::String> features;

    ASSERT_DEATH(
        { ara_core_fcinit(&features, nullptr); },
        "\\[ARA::LOG\\]\\[LIB\\] Initialization Error: Either the ptr to the Feature vector or Result is nullptr!");
}

TEST_F(InitCallbacks_UT, AraCoreFcinit_ParameterNull_Failed) {
    ASSERT_DEATH(
        { ara_core_fcinit(nullptr, nullptr); },
        "\\[ARA::LOG\\]\\[LIB\\] Initialization Error: Either the ptr to the Feature vector or Result is nullptr!");
}

TEST_F(InitCallbacks_UT, AraCoreFcInit_IsDLTUsedFalse_Success) {
    ara::core::Vector<ara::core::String> features { "librb-aralog_logging" };
    ara::core::Result<ara::core::InitializationStatus> result(ara::core::InitializationStatus::DONE);
    auto lb = new LogBufferMock{};
    auto lbs = std::shared_ptr<ILogBuffer>(lb);
    auto& lm = bosch::vrte::log::GetLogManager();

    lm.buffer_ = lbs;
    EXPECT_CALL(*lb, Resize(_)).Times(1).WillOnce(Return(false));

    ara_core_fcinit(&features, &result);
    EXPECT_EQ(ara::core::InitializationStatus::DONE, result.Value());
}

TEST_F(InitCallbacks_UT, AraCoreFcInit_IsDLTUsedTrue_Success) {
    ara::core::Vector<ara::core::String> features { "librb-aralog_logging" };
    ara::core::Result<ara::core::InitializationStatus> result(ara::core::InitializationStatus::DONE);
    auto lb = new LogBufferMock{};
    auto lbs = std::shared_ptr<ILogBuffer>(lb);
    auto& lm = bosch::vrte::log::GetLogManager();
    std::unique_ptr<LogConfigFlatcfg> cfg_ = std::make_unique<LogConfigFlatcfg>();

    lm.buffer_ = lbs;
    cfg_->is_dltd_used_ = true;
    lm.config_ = std::move(cfg_);
    EXPECT_CALL(*lb, Resize(_)).Times(1).WillOnce(Return(false));

    ara_core_fcinit(&features, &result);
    EXPECT_EQ(ara::core::InitializationStatus::DONE, result.Value());
}

TEST_F(InitCallbacks_UT, AraCoreFcDeinit_Success) {
    ara::core::Result<void> result;

    ara_core_fcdeinit(&result);
    EXPECT_TRUE(result);
}

TEST_F(InitCallbacks_UT, AraCoreFcDeinit_Failed) {
    CaptureStderr();
    ara_core_fcdeinit(nullptr);

    EXPECT_THAT(GetCapturedStderr(), HasSubstr("Deinitialization Error: Result is nullptr!"));
}

TEST_F(InitCallbacks_UT, GetEnvIpcPath_pathIpcPathEmpty_Success) {
    testing::internal::CaptureStderr();

    get_env_ipc_path();

    std::string capture = testing::internal::GetCapturedStderr();
    EXPECT_TRUE(capture.find("DLT_PIPE_DIR is not exported, using default as = ") != std::string::npos);
}

TEST_F(InitCallbacks_UT, GetEnvIpcPath_IpcPathExist_Success) {
    testing::internal::CaptureStderr();
    char path[] = "DLT_PIPE_DIR=" xstr("/opt");
    putenv(path);

    get_env_ipc_path();

    std::string capture = testing::internal::GetCapturedStderr();
    EXPECT_TRUE(capture.find("DLT_PIPE_DIR is exported as = ") != std::string::npos);
}

} //namespace initcallbacks_ut
