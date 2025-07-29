//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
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
#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_log_manager_mock.h"
EXCLUDE_COVERAGE_END

#include "dlt/dlt_user_shared.h"

#define private public
#include "core/log_level_change_handler.h"
#undef private

using bosch::vrte::log::LogManagerMock;
using bosch::vrte::log::core::LogLevelChangeHandler;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::LogTransportMock;

using testing::_;
using testing::DoAll;
using testing::Return;

std::shared_ptr<std::atomic_bool> g_keep_running = std::make_shared<std::atomic_bool>(true);
std::shared_ptr<std::atomic_bool> g_abort = std::make_shared<std::atomic_bool>(false);

/// @brief LogLevelChangeHandler class Unit-Tests
///
/// @page LogLevelChangeHandlerUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogLevelChangeHandler_UT
///    :id: TS_UT_LogLevelChangeHandler
///    :status: accepted
///    :tests: SC_LOG_ADAPTER_R21-11
///    :satisfied_by: UT_TESTFILE_LOGLEVEL_CHANGE_HANDLER
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::core::LogLevelChangeHandler`class and its methods are validated for their logical correctness.
///    - The internal implementation of callback function ``Handle()`` provided by the class is verified.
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

class LogLevelChangeHandler_UT : public ::testing::Test {
   public:
};

namespace loglevel_change_handler_ut {

TEST(LogLevelChangeHandler_UT, ctor) {
    LogManagerMock lm{};
    LogLevelChangeHandler lch{lm};
    std::ignore = lch;
}

ACTION(SetLogLevelMsg) {
    auto msg = static_cast<DltUserControlMsgLogLevel*>(arg0);
    msg->log_level_pos = 1234;
    msg->log_level = DLT_LOG_INFO;
    msg->trace_status = 0;
}

TEST(LogLevelChangeHandler_UT, Handle) {
    LogManagerMock lm{};
    LogLevelChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogLevel), _))
        .WillOnce(DoAll(SetLogLevelMsg(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    EXPECT_CALL(lm, LogLevelChange(1234, DLT_LOG_INFO, _));
    lch.Handle(lt, g_keep_running.get());
}

TEST(LogLevelChangeHandler_UT, Handle_abort) {
    LogManagerMock lm{};
    LogLevelChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogLevel), _))
        .WillOnce(DoAll(SetLogLevelMsg(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    lch.Handle(lt, g_abort.get());
}

TEST(LogLevelChangeHandler_UT, Handle_nullptrRunningFlag_Return) {
    LogManagerMock lm{};
    LogLevelChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogLevel), _)).Times(0);
    EXPECT_CALL(lm, LogLevelChange(1234, DLT_LOG_INFO, _)).Times(0);
    lch.Handle(lt, nullptr);
}

} //namespace loglevel_change_handler_ut
