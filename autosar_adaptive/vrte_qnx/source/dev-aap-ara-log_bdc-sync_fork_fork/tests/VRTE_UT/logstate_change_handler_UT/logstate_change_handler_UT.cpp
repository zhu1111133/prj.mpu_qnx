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
#include "dlt/dlt_user_shared.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/log_state_change_handler.h"
#undef private

using bosch::vrte::log::LogManagerMock;
using bosch::vrte::log::core::LogStateChangeHandler;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::LogTransportMock;

using testing::_;
using testing::DoAll;
using testing::Return;

std::shared_ptr<std::atomic_bool> g_keep_running = std::make_shared<std::atomic_bool>(true);
std::shared_ptr<std::atomic_bool> g_abort = std::make_shared<std::atomic_bool>(false);

/// @brief LogStateChangeHandler class Unit-Tests
///
/// @page LogStateChangeHandlerUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogStateChangeHandler_UT
///    :id: TS_UT_LogStateChangeHandler
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_LOGSTATE_CHANGE_HANDLER
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::core::LogStateChangeHandler` class and its members are validated for the logical correctness of their implementation.
///    - Create instance of LogStateChangeHandler and check for the validity of handle.
///    - The generated console logs are then captured and validated for correctness according to the expected log message string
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

class LogStateChangeHandler_UT : public ::testing::Test {
   public:
};

namespace logstatechangehandler_ut {

TEST_F(LogStateChangeHandler_UT, ctor) {
    LogManagerMock lm{};
    LogStateChangeHandler lch{lm};
    std::ignore = lch;
}

ACTION(SetLogStateMsg) {
    auto msg = static_cast<DltUserControlMsgLogState*>(arg0);
    msg->log_state = 1;
}

TEST_F(LogStateChangeHandler_UT, Handle) {
    LogManagerMock lm{};
    LogStateChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogState), _))
        .WillOnce(DoAll(SetLogStateMsg(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    EXPECT_CALL(lm, LogStateChange(ara::log::ClientState::kConnected));
    lch.Handle(lt, g_keep_running.get());
}

TEST_F(LogStateChangeHandler_UT, Handle_abort) {
    LogManagerMock lm{};
    LogStateChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogState), _))
        .WillOnce(DoAll(SetLogStateMsg(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    lch.Handle(lt, g_abort.get());
}

TEST_F(LogStateChangeHandler_UT, Handle_nullptrRunningFlag_Return) {
    LogManagerMock lm{};
    LogStateChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogState), _)).Times(0);
    EXPECT_CALL(lm, LogStateChange(ara::log::ClientState::kConnected)).Times(0);
    lch.Handle(lt, nullptr);
}

}//namespace logstatechangehandler_ut
