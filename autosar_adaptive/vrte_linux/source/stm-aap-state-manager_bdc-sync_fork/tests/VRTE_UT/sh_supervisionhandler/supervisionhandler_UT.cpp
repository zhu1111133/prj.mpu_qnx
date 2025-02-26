//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/sh_supervisionhandler/supervisionhandler_UT.cpp
/// @brief     Unit tests for STM class sh::CSupervisionHandler
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eh/mock_eventhandler.h"
#include "bosch/vrte/stm/mock_logging.h"
#include "bosch/vrte/stm/sh/supervisionhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <chrono>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoDefault;

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::testing;
using namespace bosch::vrte::stm::eh::testing;

constexpr std::chrono::milliseconds HEARTBEAT_TIMEOUT_MS = std::chrono::milliseconds(100);

// This is a derived helper class of the SUT class to be able to access protected members for test purposes
class CSupervisionHandlerTest : public sh::CSupervisionHandler
{
public:
    CSupervisionHandlerTest(eh::CIEventHandler&       f_eh,
                            std::chrono::milliseconds f_heartbeatTimeoutMs,
                            uint32_t                  f_eventLoopMaxQueueElements)
        : sh::CSupervisionHandler(f_eh, f_heartbeatTimeoutMs, f_eventLoopMaxQueueElements)
        , m_supervisionHeartbeatReported(false)
    {
    }

    void handleEvent(uint64_t f_event, const std::string& f_data = std::string()) override
    {
        sh::CSupervisionHandler::handleEvent(f_event, f_data);
    }

    void reportAliveSupervisionHeartbeat() override
    {
        m_supervisionHeartbeatReported = true;
    }

    bool m_supervisionHeartbeatReported;
};

// This is the test class for the supervision handler
class SupervisonHandler_Test : public ::testing::Test
{
public:
    SupervisonHandler_Test()
        : m_supervisionHandler(m_evenHandler, HEARTBEAT_TIMEOUT_MS, 40)
    {
    }

    void SetUp() override
    {
        EXPECT_CALL(m_evenHandler, acceptEvent(_, _)).WillRepeatedly(DoDefault());
    }

protected:
    // Mocks
    CMockEventHandler m_evenHandler;
    // SUT class
    CSupervisionHandlerTest m_supervisionHandler;
};

TEST_F(SupervisonHandler_Test, acceptEvent)
{
    m_supervisionHandler.acceptEvent(EV_SH_HEARTBEAT_TIMER_EXPIRED);

    // @todo : No expectations for the call of acceptEvent() set because
    //         the underlying method calls of object CEventLoop can't be
    //         mocked. As soon as CEventLoop is exchanged with a mockable
    //         CIEventLoop expectations for the calls of CIEventLoop.push()
    //         will be added here.
}

TEST_F(SupervisonHandler_Test, handleEvent__AliveTokenEventIsSendByTheAliveSupervision)
{
    EXPECT_CALL(m_evenHandler, acceptEvent(EV_SH_ALIVE_TOKEN, _)).Times(1);

    m_supervisionHandler.handleEvent(EV_SH_HEARTBEAT_TIMER_EXPIRED);
}

TEST_F(SupervisonHandler_Test, run)
{
    m_supervisionHandler.run();

    // @todo : No expectations for the call of acceptEvent() set because
    //         the underlying method calls of object CEventLoop can't be
    //         mocked. As soon as CEventLoop is exchanged with a mockable
    //         CIEventLoop expectations for the calls of CIEventLoop.start()
    //         and CIEventLoop.push() will be added here.
}
