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

#include "ara/log/common.h"
#include "core/log_manager.h"
#include "core/log_channel.h"
#include "LogMessageMock.h"
#include "LogStreamStub.h"
#include "RemoteSinkMock.h"
#include "RingBufferMock.h"
#include "core/mocks/i_log_stream_impl_mock.h"
#include "mocks/i_log_manager_mock.h"
EXCLUDE_COVERAGE_END

#include "interface/log_factory.h"

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;

/// @brief LogFactory class Unit-Tests
///
/// @page LogFactoryUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogFactory_UT
///    :id: TS_UT_LogFactory
///    :status: accepted
///    :tests: SC_LOG_ADAPTER_R21-11
///    :satisfied_by: UT_TESTFILE_LOG_FACTORY
///    :tags: test_interface, no_test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::AR2111LogFactory` class and its methods are validated for the logical correctness of their implementation.
///    - An instance of ``AR2111LogFactory`` together with its mocked dependent units is created and its APIs validated against user-supplied test values.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
///    3. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class LogFactory_UT : public ::testing::Test {
   protected:
    void SetUp() override {
        ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
            static_cast<std::size_t>(bosch::vrte::log::MP_CAP));
    }
    void TearDown() override {
        ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    }

  public:
  LogMessageMockWrapper logmessage_;
  ipc::RemoteSinkMockWrapper rsmw_;
  LogStreamImplMock lsm{};
};

namespace logfactory_ut {

TEST_F(LogFactory_UT, LogFactory_MethodCall_Success) {
    // arrange
    auto lf = std::shared_ptr<ILogFactory>(new AR2111LogFactory{});
    ILogChannel* lc = new (std::nothrow) LogChannel{lf, "ctx0", "ctxDescription", LogChannelLevel{LogLevel::kInfo}};

    // act
    auto logchannel = lf->CreateLogChannel("ctx0", "ctxDescription", LogChannelLevel{LogLevel::kInfo});
    EXPECT_EQ(logchannel->GetDesc(), "ctxDescription");
    EXPECT_EQ(logchannel->GetId(), "ctx0");

    (void)lf->CreateLogStream(lc, LogLevel::kInfo);

    auto logger = lf->CreateLogger(lc);
    EXPECT_EQ(logger->GetId(), "ctx0");
    delete lc;

    // assert
    SUCCEED();
}

} // namespace logfactory_ut
