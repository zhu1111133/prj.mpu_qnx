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
#include "core/log_level_change_handler.h"
#undef private

#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_log_manager_mock.h"

using bosch::vrte::log::LogManagerMock;
using bosch::vrte::log::core::LogLevelChangeHandler;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::LogTransportMock;

using testing::_;
using testing::DoAll;
using testing::Return;

bool g_keep_running = true;
bool g_abort = false;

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
    lch.Handle(lt, g_keep_running);
}

TEST(LogLevelChangeHandler_UT, Handle_abort) {
    LogManagerMock lm{};
    LogLevelChangeHandler lch{lm};

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(DltUserControlMsgLogLevel), _))
        .WillOnce(DoAll(SetLogLevelMsg(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    lch.Handle(lt, g_abort);
}
