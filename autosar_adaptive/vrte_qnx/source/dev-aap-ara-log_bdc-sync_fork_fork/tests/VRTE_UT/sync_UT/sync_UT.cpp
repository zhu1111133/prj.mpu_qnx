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
#include <ara/log/common.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "i_log_sink.h"
#include "RemoteSinkMock.h"
#include "RingBufferMock.h"
#include "core/mocks/i_log_stream_impl_mock.h"
#include "LogMessageMock.h"
#include "LogStreamStub.h"
#define private public
#include "core/log_manager_base.h"
#include "core/log_config_flatcfg.h"
#undef private
#include "core/log_manager.h"
EXCLUDE_COVERAGE_END

#include "ara/log/sync.h"

using namespace ara::log;
using namespace bosch::vrte::log;
using namespace bosch::vrte::log::core;

using ::testing::_;

/// @brief Sync API Unit-Tests
///
/// @page SyncUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Sync_UT
///    :id: TS_UT_Sync
///    :status: accepted
///    :tests: SC_LOG_ADAPTER_R21-11
///    :satisfied_by: UT_TESTFILE_SYNC
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:func:`ara::log::Sync` API provided by the ara-log library is tested for its logical correctness.
///    - The invocation of the API is also validated for both cases when the ``kConsole`` LogMode is enabled or disabled in the LOG configuration.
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

class Sync_UT : public ::testing::Test {
  public:
  LogMessageMockWrapper logmessage_;
  ipc::RemoteSinkMockWrapper rsmw_;
  LogStreamImplMock lsm{};
};

namespace sync_ut {

TEST_F(Sync_UT, Sync_Console_Use) {
    // arrange
    auto& lm = bosch::vrte::log::GetLogManager();
    std::unique_ptr<LogConfigFlatcfg> cfg_ = std::make_unique<LogConfigFlatcfg>();
    cfg_->is_console_used_ = true;
    lm.config_ = std::move(cfg_);

    // act
    Sync();

    // assert
    SUCCEED();
}

TEST_F(Sync_UT, Sync_Console_Not_Use) {
    // arrange
    auto& lm = bosch::vrte::log::GetLogManager();
    std::unique_ptr<LogConfigFlatcfg> cfg_ = std::make_unique<LogConfigFlatcfg>();
    cfg_->is_console_used_ = false;
    lm.config_ = std::move(cfg_);

    // act
    Sync();

    // assert
    SUCCEED();
}

} //namespace sync_ut
