//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "dlt/dlt_user_shared.h"

#define private public
#include "core/log_state_change_handler.h"
#undef private

#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_log_manager_mock.h"

using bosch::vrte::log::LogManagerMock;
using bosch::vrte::log::core::LogStateChangeHandler;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::LogTransportMock;

using testing::_;
using testing::DoAll;
using testing::Return;

bool g_keep_running = true;
bool g_abort = false;

TEST(LogStateChangeHandler_UT, ctor) {
    LogManagerMock lm{};
    LogStateChangeHandler lch{lm};
    std::ignore = lch;
}

ACTION(SetLogStateMsg) {
    auto msg = static_cast<DltUserControlMsgLogState*>(arg0);
    msg->log_state = 1;
}

TEST(LogStateChangeHandler_UT, Handle) {
    LogManagerMock lm{};
    LogStateChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogState), _))
        .WillOnce(DoAll(SetLogStateMsg(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    EXPECT_CALL(lm, LogStateChange(ara::log::ClientState::kConnected));
    lch.Handle(lt, g_keep_running);
}

TEST(LogStateChangeHandler_UT, Handle_abort) {
    LogManagerMock lm{};
    LogStateChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogState), _))
        .WillOnce(DoAll(SetLogStateMsg(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    lch.Handle(lt, g_abort);
}
