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
#include <ara/log/common.h>

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "RemoteSinkMock.h"
#include "RingBufferMock.h"
#include "core/mocks/i_log_stream_impl_mock.h"
#include "LogMessageMock.h"
#include "LogStreamStub.h"
EXCLUDE_COVERAGE_END

#include "ara/log/logger.h"

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

void func_for_regist(ClientState cs) {
    (void)cs;
    return;
}

/// @brief Logging class Unit-Tests
///
/// @page LoggingUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Logging_UT
///    :id: TS_UT_LOGGING
///    :status: accepted
///    :tests: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGGING
///    :satisfied_by: UT_TESTFILE_LOGGING
///    :tags: test_interface, no_test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:func:`ara::log::CreateLogger` API overloads provided by the ara-log library are tested for their logical correctness.
///    - A :cpp:class:`ara::log::Logger` object with the user-supplied arguments is created using this method.
///    - The values of the instantiated data members of the ``Logger`` instance are validated against the user-supplied parameters.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The boundary values i.e different permutations of user-provided arguments are validated on SWE.6 i.e Binary test level.
///    3. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class Logging_UT : public ::testing::Test {
  public:
  LogMessageMockWrapper logmessage_;
  ipc::RemoteSinkMockWrapper rsmw_;
  LogStreamImplMock lsm{};
};

namespace logging_ut {

TEST_F(Logging_UT, CreateLogger_WithLogLevel_Success) {
    // act
    auto& logger = CreateLogger("CTXA", "ctxDescription", ara::log::LogLevel::kInfo);

    // assert
    EXPECT_EQ(logger.GetId(), "CTXA");
}

TEST_F(Logging_UT, CreateLogger_WithoutLogLevel_Success) {
    // act
    auto& logger = CreateLogger("CTXB", "ctxDescription");

    // assert
    EXPECT_EQ(logger.GetId(), "CTXB");
}

TEST_F(Logging_UT, CreateLogger_WithLogLevel_Failed) {
    const char ctid[kExpectedContexts-2U][5] = {"CTXC","CTXD","CTXE","CTXF","CTXG","CTXH","CTXI","CTXJ","CTXK","CTXL","CTXM","CTXN","CTXO","CTXP","CTXQ","CTXR","CTXS","CTXT"};
    signal(SIGABRT, &abort_handler);
    // Act
    for (auto cnt = 0U; cnt < (kExpectedContexts-2U); cnt++) {
        (void)CreateLogger(ctid[cnt], "ctxDescription", ara::log::LogLevel::kInfo);
    }

    // assert
    ASSERT_DEATH(CreateLogger("CTXU", "ctxDescription", ara::log::LogLevel::kInfo), 
                 "\\[ARA::LOG\\]\\[LIB\\] CreateLogContext\\(\\) overload failed since lc is nullptr!");
}

TEST_F(Logging_UT, CreateLogger_WithoutLogLevel_Failed) {
    signal(SIGABRT, &abort_handler);
    // assert
    ASSERT_DEATH(CreateLogger("CTXV", "ctxDescription"), 
                 "\\[ARA::LOG\\]\\[LIB\\] CreateLogContext\\(\\) failed since lc is nullptr!");

}

TEST_F(Logging_UT, RegisterConnectionStateHandler_Success) {
    // act
    RegisterConnectionStateHandler(func_for_regist);

    // assert
    SUCCEED();
}

}//namespace logging_ut
