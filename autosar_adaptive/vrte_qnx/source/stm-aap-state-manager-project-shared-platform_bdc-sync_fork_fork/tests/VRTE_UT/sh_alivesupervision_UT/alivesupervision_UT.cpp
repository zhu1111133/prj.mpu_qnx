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
/// @file      tests/VRTE_UT/sh_alivesupervision_UT/alivesupervision_UT.cpp
/// @brief     Unit tests for STM class sh::CAliveSupervision
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/eh/mock_iexternalinterface.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "bosch/vrte/stm/sh/alivesupervision.hpp"
#include "bosch/vrte/stm/sh/mock_isupervisionhandler.hpp"

#include <algorithm>
#include <string>
#include <thread>
#include <vector>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;

using namespace bosch::vrte::stm;

constexpr std::chrono::milliseconds HEARTBEAT_TIMEOUT = std::chrono::milliseconds(100);

// This is the SUT class to be tested by the individual test cases
class CAliveSupervisionTest : public sh::CAliveSupervision
{
public:
    CAliveSupervisionTest(sh::CISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod)
        : sh::CAliveSupervision(f_sh, f_heartbeatPeriod)
    {
    }

    Vector<bosch::vrte::stm::String>& getSupervisedComponents()
    {
        return m_supervisedComponents;
    }

    Vector<bosch::vrte::stm::String>& getUnconfirmedComponents()
    {
        return m_unconfirmedComponents;
    }

    bool isHeartbeatTimerRunning()
    {
        return m_heartbeatTimer.isRunning();
    }

    std::chrono::milliseconds getAccumulatedHeartbeatPeriod()
    {
        return m_accumulatedHeartbeatPeriod;
    }

    void setAccumulatedHeartbeatPeriod(std::chrono::milliseconds f_accumulatedHeartbeatPeriod)
    {
        m_accumulatedHeartbeatPeriod = f_accumulatedHeartbeatPeriod;
    }

    long getHeartbeatCounter()
    {
        return m_heartbeatCounter;
    }

    void setHeartbeatCounter(long f_heartbeatCounter)
    {
        m_heartbeatCounter = f_heartbeatCounter;
    }

    std::chrono::milliseconds getMaxAliveTokenResponse()
    {
        return m_maxAliveTokenResponse;
    }

    void setMaxAliveTokenResponse(std::chrono::milliseconds f_maxAliveTokenResponse)
    {
        m_maxAliveTokenResponse = f_maxAliveTokenResponse;
    }
};

/// @defgroup AliveSupervison_Test AliveSupervison unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: AliveSupervison_Test
///     :id: TS_UNIT_AliveSupervison_Test
///     :tags: test_boundary
///
///     Tests AliveSupervision class functions under different scenarios.
///
/// @endverbatim
class AliveSupervison_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

protected:
    eh::CIEventHandlerMockDelegate        m_mockIEventHandler;
    sh::CISupervisionHandlerMockDelegatee m_mockISupervisionHandler;
};

TEST_F(AliveSupervison_Test, startHeartbeatTimer__TimerThreadStartCalledWithSuccess__NoErrorLogWritten)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*g_mockCTimeout, start(HEARTBEAT_TIMEOUT, _)).WillOnce(Return(true));

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Error, ::testing::HasSubstr("Could not start heart beat timer")))
        .Times(0);

    aliveSupervision.startHeartbeatTimer();
}

TEST_F(AliveSupervison_Test, startHeartbeatTimer__TimerThreadStartCalledWithFailure__ErrorLogWritten)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*g_mockCTimeout, start(HEARTBEAT_TIMEOUT, _)).WillOnce(Return(false));

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Error, ::testing::HasSubstr("Could not start heart beat timer")))
        .Times(1);

    aliveSupervision.startHeartbeatTimer();
}

TEST_F(AliveSupervison_Test, stoptHeartbeatTimer__TimerThreadAbortCalledOnce)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*g_mockCTimeout, abort()).Times(1);

    aliveSupervision.stopHeartbeatTimer();
}

TEST_F(AliveSupervison_Test,
       handleEvent__WithEventClientRegisteredAndDataClient1__SupervisedComponentsVectorIsExtendedByClient1)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Info,
                                      ::testing::HasSubstr("Client \"Client1\" registered at alive supervision")))
        .Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_EH_CLIENT_REGISTERED, "Client1");

    EXPECT_EQ(aliveSupervision.getSupervisedComponents().size(), 1);

    EXPECT_STREQ(aliveSupervision.getSupervisedComponents()[0].c_str(), "Client1");
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__WithEventClientDeregisteredAndDataClient1WhileClientIsRegisteredAndAliveResponseTokenIsExpected__Client1IsRemovedFromSupervisedComponentsAndUnconfirmedComponentsVector)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_EH_CLIENT_REGISTERED, "Client1");

    EXPECT_EQ(aliveSupervision.getSupervisedComponents().size(), 1);

    aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Info,
                                      ::testing::HasSubstr("Client \"Client1\" deregistered from alive supervision")))
        .Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_EH_CLIENT_DEREGISTERED, "Client1");

    EXPECT_FALSE(std::find(aliveSupervision.getSupervisedComponents().begin(),
                           aliveSupervision.getSupervisedComponents().end(),
                           "Client1") != aliveSupervision.getSupervisedComponents().end());

    EXPECT_FALSE(std::find(aliveSupervision.getUnconfirmedComponents().begin(),
                           aliveSupervision.getUnconfirmedComponents().end(),
                           "Client1") != aliveSupervision.getUnconfirmedComponents().end());
}

TEST_F(AliveSupervison_Test,
       handleEvent__WithEventClientDeregisteredAndDataClient1WhileThisClientIsNotRegistered__ErrorLogWritten)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Error,
                      ::testing::HasSubstr(
                          "Client \"Client1\" deregistered from alive supervision although it is not registered")))
        .Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_EH_CLIENT_DEREGISTERED, "Client1");
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__WithEventAliveResponseTokenAndDataClient1WhileResponseTokenEventForThisClientIsExpected__Client1IsRemovedFromUnconfirmedComponentsVector)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, reportAliveSupervisionHeartbeat()).Times(1);

    aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");

    EXPECT_FALSE(std::find(aliveSupervision.getUnconfirmedComponents().begin(),
                           aliveSupervision.getUnconfirmedComponents().end(),
                           "Client1") != aliveSupervision.getUnconfirmedComponents().end());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__WithEventAliveTokenResponseAndDataClient1WhileNoAliveTokenResponseIsExpectedFromThisClient__ErrorLogWritten)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, reportAliveSupervisionHeartbeat()).Times(1);

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Error,
                      ::testing::HasSubstr(
                          "Received alive token response from client \"Client1\" although no alive token was sent")))
        .Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__WithEventAliveTokenResponseAndUnconfirmedComponentVectorIsEmptyAndResponseTimeIncreasedAndHeartbeatCounterIsZero__MaxAliveTokenResponseIsGreaterThanZero_InfoLogWritten_HeartbeatCounterIsOne_HeartbeatIsReported)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*g_mockCTimeout, start(HEARTBEAT_TIMEOUT, _)).WillOnce(Return(true));

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN, _)).Times(1);

    // Handle event EV_SH_HEARTBEAT_TIMER_EXPIRED to set "m_aliveTokensSent" to an initial time value
    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    // Sleep for 10 ms to force a time difference between "m_aliveTokensSent" and "m_maxAliveTokenResponse".
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Info, ::testing::HasSubstr("Heartbeat (initial) (response time = ")))
        .Times(1);

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, reportAliveSupervisionHeartbeat()).Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");

    EXPECT_TRUE(aliveSupervision.getMaxAliveTokenResponse().count() > 0);

    EXPECT_EQ(1, aliveSupervision.getHeartbeatCounter());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__WithEventAliveTokenResponseAndUnconfirmedComponentVectorIsEmptyAndResponseTimeNotIncreased__MaxAliveTokenResponseIsNotChanged)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*g_mockCTimeout, start(HEARTBEAT_TIMEOUT, _)).WillOnce(Return(true));

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN, _)).Times(1);

    // Handle event EV_SH_HEARTBEAT_TIMER_EXPIRED to set "m_aliveTokensSent" to an initial time value
    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    // Set m_maxAliveTokenResponse to 10000 ms to enforce it NOT to get changed
    // again by the below handleEvent(EV_SH_ALIVE_TOKEN_RESPONSE) call
    aliveSupervision.setMaxAliveTokenResponse(std::chrono::milliseconds(10000));

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, reportAliveSupervisionHeartbeat()).Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");

    EXPECT_EQ(10000, aliveSupervision.getMaxAliveTokenResponse().count());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventAliveTokenResponseAndUnconfirmedComponentVectorIsEmptyAndHeartbeatCounterIsNotZero__NoInfoLogWritten)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    aliveSupervision.setHeartbeatCounter(1);

    aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, reportAliveSupervisionHeartbeat()).Times(1);

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Info, ::testing::HasSubstr("Heartbeat (initial) (response time = ")))
        .Times(0);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");
}

TEST_F(AliveSupervison_Test,
       handleEvent__withEventAliveTokenResponseAndUnconfirmedComponentVectorIsNotEmpty___HeartbeatIsNotReported)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, reportAliveSupervisionHeartbeat()).Times(0);

    aliveSupervision.getUnconfirmedComponents().push_back("Client1");
    aliveSupervision.getUnconfirmedComponents().push_back("Client2");

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventHeartbeatTimerExpiredWhileUnconfirmedComponentsVectorIsEmptyAndOnlyRegisteredClientIsClient1__UnconfirmedComponentsVectorContainsClient1_HeartbeatTimerIsRunning_AliveTokenEventWasSentToEH)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    aliveSupervision.getSupervisedComponents().push_back("Client1");

    EXPECT_CALL(*g_mockCTimeout, start(HEARTBEAT_TIMEOUT, _)).WillOnce(Return(true));

    EXPECT_CALL(*g_mockCTimeout, isRunning()).WillOnce(Return(true));

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN, _)).Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    EXPECT_STREQ(aliveSupervision.getUnconfirmedComponents()[0].c_str(), "Client1");

    EXPECT_TRUE(aliveSupervision.isHeartbeatTimerRunning());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventHeartbeatTimerExpiredWhileUnconfirmedComponentsVectorIsEmptyAndLogPeriodTimeIsReached__InfoLogWritten_AccumulatedPeriodTimeIsZero)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    // Set m_accumulatedHeartbeatPeriod to 10000 to let it become greater then become g_logHeartbeatPeriod which is
    // 5000.
    aliveSupervision.setAccumulatedHeartbeatPeriod(std::chrono::milliseconds(10000));

    EXPECT_CALL(*g_mockCTimeout, start(HEARTBEAT_TIMEOUT, _)).WillOnce(Return(true));

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN, _)).Times(1);

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Info, ::testing::HasSubstr("Heartbeat (5 seconds) (max response time =")))
        .Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    EXPECT_TRUE(aliveSupervision.getAccumulatedHeartbeatPeriod() == std::chrono::milliseconds(0));
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventHeartbeatTimerExpiredWhileUnconfirmedComponentsVectorIsNotEmptyAndOnlyRegisteredClientIsClient1__ErrorLogWritten)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error, ::testing::HasSubstr("Heartbeat failure !")))
        .Times(1);

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error,
                                      ::testing::HasSubstr("Missing alive token response from component \"Client1\"")))
        .Times(1);

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error,
                                      ::testing::HasSubstr(
                                          "Number of heartbeats since system start = 0 with heartbeat timer = 100 ms")))
        .Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventHeartbeatTimerExpiredWhileUnconfirmedComponentsVectorIsNotEmptyAndHeartbeatCounterIsGreaterThanZero__DebugLogWritten)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    aliveSupervision.setHeartbeatCounter(1);

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Debug,
                                      ::testing::HasSubstr("One or more heartbeats detected since system start")))
        .Times(1);

    aliveSupervision.handleEvent(m_mockIEventHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);
}

TEST_F(AliveSupervison_Test, handleEvent_withUnsupportedEvent_doNothing)
{
    CAliveSupervisionTest aliveSupervision(m_mockISupervisionHandler, HEARTBEAT_TIMEOUT);

    aliveSupervision.handleEvent(m_mockIEventHandler, EH_GENERIC_EVENT_ID, "Client1");
}
