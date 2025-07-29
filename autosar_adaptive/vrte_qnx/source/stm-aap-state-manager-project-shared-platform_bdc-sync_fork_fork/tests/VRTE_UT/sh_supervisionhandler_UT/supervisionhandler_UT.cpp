//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/sh_supervisionhandler_UT/supervisionhandler_UT.cpp
/// @brief     Unit tests for STM class sh::CSupervisionHandler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/sh/supervisionhandler.hpp"

#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/sh/mock_alivesupervision.hpp"

#include <chrono>

using ::testing::_;
using ::testing::AnyNumber;

using namespace bosch::vrte::stm;

constexpr std::chrono::milliseconds HEARTBEAT_TIMEOUT_MS = std::chrono::milliseconds(100);

// This is the SUT class to be tested by the individual test cases
class CSupervisionHandlerTest : public sh::CSupervisionHandler
{
public:
    CSupervisionHandlerTest(eh::CIEventHandler&       f_eh,
                            std::chrono::milliseconds f_heartbeatTimeoutMs,
                            uint32_t                  f_eventLoopMaxQueueElements)
        : sh::CSupervisionHandler(f_eh, f_heartbeatTimeoutMs, f_eventLoopMaxQueueElements)
    {
    }

    void handleEvent(uint64_t f_event, const bosch::vrte::stm::String& f_data = bosch::vrte::stm::String()) override
    {
        sh::CSupervisionHandler::handleEvent(f_event, f_data);
    }

    void reportAliveSupervisionHeartbeat() override {}
};

/// @defgroup SupervisonHandler_Test SupervisonHandler unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SupervisonHandler_Test
///     :id: TS_UNIT_SupervisonHandler_Test
///     :tags: test_equi_class
///
///     Test function acceptEvent, handleEvent and run of SupervisionHandler.
///
/// @endverbatim
class SupervisonHandler_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*sh::g_mockCAliveSupervision, stopHeartbeatTimer()).Times(1);
        EXPECT_CALL(*g_mockCEventLoop, stop()).Times(1);

        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

    void TearDown() override
    {
        StateManagementTest::TearDown();
    }

protected:
    eh::CIEventHandlerMockDelegate m_mockIEventHandler;
};

TEST_F(SupervisonHandler_Test, acceptEvent_EventIsPushedIntoTheEventLoopQueue)
{
    CSupervisionHandlerTest supervisionHandler(m_mockIEventHandler, HEARTBEAT_TIMEOUT_MS, 40);

    EXPECT_CALL(*g_mockCEventLoop, push(EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(1);

    supervisionHandler.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE);
}

TEST_F(SupervisonHandler_Test, handleEvent__EventIsForwardedToTheAliveSupervision)
{
    CSupervisionHandlerTest supervisionHandler(m_mockIEventHandler, HEARTBEAT_TIMEOUT_MS, 40);

    EXPECT_CALL(*sh::g_mockCAliveSupervision, handleEvent(_, EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(1);

    supervisionHandler.handleEvent(EV_SH_ALIVE_TOKEN_RESPONSE);
}

TEST_F(SupervisonHandler_Test, run__EventLoopIsStarted_EventHeartbeatTimerExpiredIsPushedIntoTheEventLoopQueue)
{
    CSupervisionHandlerTest supervisionHandler(m_mockIEventHandler, HEARTBEAT_TIMEOUT_MS, 40);

    EXPECT_CALL(*g_mockCEventLoop, start()).Times(1);
    EXPECT_CALL(*g_mockCEventLoop, push(EV_SH_HEARTBEAT_TIMER_EXPIRED, _)).Times(1);

    supervisionHandler.run();
}
