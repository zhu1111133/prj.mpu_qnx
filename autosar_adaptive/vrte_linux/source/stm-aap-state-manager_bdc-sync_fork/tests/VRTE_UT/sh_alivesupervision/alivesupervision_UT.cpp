//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/sh_alivesupervision/alivesupervision_UT.cpp
/// @brief     Unit tests for STM class sh::CAliveSupervision
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eh/mock_eventhandler.h"
#include "bosch/vrte/stm/mock_logging.h"
#include "bosch/vrte/stm/sh/alivesupervision.hpp"
#include "bosch/vrte/stm/sh/mock_supervisionhandler.h"
#include "bosch/vrte/stm/stringutils.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <string>
#include <thread>
#include <vector>

using ::testing::_;
using ::testing::DoDefault;

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::testing;
using namespace bosch::vrte::stm::eh::testing;

constexpr std::chrono::milliseconds HEARTBEAT_TIMEOUT = std::chrono::milliseconds(100);

// This is a derived helper class of the SUT class to be able to access protected members for test purposes
class CAliveSupervisionTest : public sh::CAliveSupervision
{
public:
    CAliveSupervisionTest(sh::CISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod)
        : sh::CAliveSupervision(f_sh, f_heartbeatPeriod)
    {
    }

    void resetToDefaults()
    {
        m_supervisedComponents.clear();
        m_unconfirmedComponents.clear();
        m_heartbeatCounter           = 0;
        m_accumulatedHeartbeatPeriod = std::chrono::milliseconds(0);
        m_maxAliveTokenResponse      = std::chrono::milliseconds(0);
        stopHeartbeatTimer();
    }

    std::vector<std::string>& getSupervisedComponents()
    {
        return m_supervisedComponents;
    }

    std::vector<std::string>& getUnconfirmedComponents()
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

// This is the test class for the alive supervision
class AliveSupervison_Test : public ::testing::Test
{
public:
    AliveSupervison_Test()
        : m_supervisionHandler()
        , m_aliveSupervision(m_supervisionHandler, HEARTBEAT_TIMEOUT)
    {
    }

    void SetUp() override
    {
        EXPECT_CALL(m_supervisionHandler, reportAliveSupervisionHeartbeat()).WillRepeatedly(DoDefault());

        EXPECT_CALL(m_supervisionHandler, acceptEvent(_, _)).WillRepeatedly(DoDefault());

        EXPECT_CALL(m_evenHandler, acceptEvent(_, _)).WillRepeatedly(DoDefault());

        m_aliveSupervision.resetToDefaults();
    }

protected:
    // Mocks
    CMockEventHandler       m_evenHandler;
    CMockSupervisionHandler m_supervisionHandler;
    // SUT class
    CAliveSupervisionTest m_aliveSupervision;
};

TEST_F(AliveSupervison_Test, startHeartbeatTimer__timerExpiredEventIsReceivedWithinHeartbeatTimeout)
{
    EXPECT_CALL(m_supervisionHandler, acceptEvent(EV_SH_HEARTBEAT_TIMER_EXPIRED, _)).WillOnce(DoDefault());

    m_aliveSupervision.startHeartbeatTimer();

    std::this_thread::sleep_for(HEARTBEAT_TIMEOUT + (HEARTBEAT_TIMEOUT / 2));
}

TEST_F(AliveSupervison_Test, stopHeartbeatTimer__whileTimerIsRunningAndNotYetExpired__timerExpiredEventIsNotReceived)
{
    EXPECT_CALL(m_supervisionHandler, acceptEvent(EV_SH_HEARTBEAT_TIMER_EXPIRED, _)).Times(0);

    m_aliveSupervision.startHeartbeatTimer();

    std::this_thread::sleep_for(HEARTBEAT_TIMEOUT / 2);

    m_aliveSupervision.stopHeartbeatTimer();

    std::this_thread::sleep_for(HEARTBEAT_TIMEOUT);
}

TEST_F(AliveSupervison_Test,
       handleEvent__withEventClientRegisteredAndDataClient1__supervisedComponentsVectorIsExtendedByClient1)
{
    m_aliveSupervision.handleEvent(m_evenHandler, EV_EH_CLIENT_REGISTERED, "Client1");

    EXPECT_EQ(m_aliveSupervision.getSupervisedComponents().size(), 1);

    EXPECT_STREQ(m_aliveSupervision.getSupervisedComponents()[0].c_str(), "Client1");
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventClientDeregisteredAndDataClient1WhileClientIsRegisteredAndAliveReponseTokenIsExpected__supervisedComponentsAndUnconfirmedComponentsVectorDoNotContainClient1)
{
    m_aliveSupervision.handleEvent(m_evenHandler, EV_EH_CLIENT_REGISTERED, "Client1");

    EXPECT_EQ(m_aliveSupervision.getSupervisedComponents().size(), 1);

    m_aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    m_aliveSupervision.handleEvent(m_evenHandler, EV_EH_CLIENT_DEREGISTERED, "Client1");

    EXPECT_TRUE(std::find(m_aliveSupervision.getSupervisedComponents().begin(),
                          m_aliveSupervision.getSupervisedComponents().end(),
                          "Client1") == m_aliveSupervision.getSupervisedComponents().end());

    EXPECT_TRUE(std::find(m_aliveSupervision.getUnconfirmedComponents().begin(),
                          m_aliveSupervision.getUnconfirmedComponents().end(),
                          "Client1") == m_aliveSupervision.getUnconfirmedComponents().end());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventClientDeregisteredAndDataClient1WhileThisClientIsNotRegistered__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted)
{
    CCaptureTraces traces;

    m_aliveSupervision.handleEvent(m_evenHandler, EV_EH_CLIENT_DEREGISTERED, "Client1");

    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Error,
                        "Client \"Client1\" deregistered from alive supervision although it is not registered"));
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventAliveResponseTokenAndDataClient1WhileResponseTokenEventForThisClientIsExpected__unconfirmedComponentsVectorDoNotContainClient1)
{
    m_aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");

    EXPECT_TRUE(std::find(m_aliveSupervision.getUnconfirmedComponents().begin(),
                          m_aliveSupervision.getUnconfirmedComponents().end(),
                          "Client1") == m_aliveSupervision.getUnconfirmedComponents().end());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventAliveTokenResponseAndDataClient1WhileNoAliveTokenResponseIsExpectedFromThisClient__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted)
{
    CCaptureTraces traces;

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");

    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Error,
                        "Received alive token response from client \"Client1\" although no alive token was sent"));
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventAliveTokenResponseAndUnconfirmedComponentVectorIsEmptyAndResponseTimeIncreasedAndHeartbeatCounterIsZero__MaxAliveTokenResponseIsGreaterThanZero_DLTlogOnInfoLevel_HeartbeatCounterIsOne_HeartbeatIsReported)
{
    CCaptureTraces traces;

    EXPECT_CALL(m_supervisionHandler, reportAliveSupervisionHeartbeat()).WillOnce(DoDefault());

    // Handle event EV_SH_HEARTBEAT_TIMER_EXPIRED to set "m_aliveTokensSent" to an initial time value
    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    // Sleep for 10 ms to force a time difference between "m_aliveTokensSent" and "m_maxAliveTokenResponse".
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    m_aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Heartbeat (initial) (response time = "));

    EXPECT_TRUE(m_aliveSupervision.getMaxAliveTokenResponse().count() > 0);

    EXPECT_EQ(1, m_aliveSupervision.getHeartbeatCounter());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventAliveTokenResponseAndUnconfirmedComponentVectorIsEmptyAndResponseTimeNotIncreased__MaxAliveTokenResponseIsNotChanged)
{
    CCaptureTraces traces;

    // Handle event EV_SH_HEARTBEAT_TIMER_EXPIRED to set "m_aliveTokensSent" to an initial time value
    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    m_aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    m_aliveSupervision.setMaxAliveTokenResponse(std::chrono::milliseconds(10000));

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");

    EXPECT_EQ(10000, m_aliveSupervision.getMaxAliveTokenResponse().count());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventAliveTokenResponseAndUnconfirmedComponentVectorIsEmptyAndHeartbeatCounterIsNotZero__NoDLTlogOnInfoLevel)
{
    CCaptureTraces traces;

    m_aliveSupervision.setHeartbeatCounter(1);

    m_aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");

    EXPECT_FALSE(traces.contains(CLogger::LogLevel::Info, "Heartbeat (initial) (response time = "));
}

TEST_F(AliveSupervison_Test,
       handleEvent__withEventAliveTokenResponseAndUnconfirmedComponentVectorIsNotEmpty___HeartbeatIsNotReported)
{
    EXPECT_CALL(m_supervisionHandler, reportAliveSupervisionHeartbeat()).Times(0);

    m_aliveSupervision.getUnconfirmedComponents().push_back("Client1");
    m_aliveSupervision.getUnconfirmedComponents().push_back("Client2");

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_ALIVE_TOKEN_RESPONSE, "Client1");
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventHeartbeatTimerExpiredWhileUnconfirmedComponentsVectorIsEmptyAndOnlyRegisteredClientIsClient1__UnconfirmedComponentsVectorContainsClient1_HeartbeatTimerIsRunning_AliveTokenEventWasSentToEH)
{
    EXPECT_CALL(m_evenHandler, acceptEvent(EV_SH_ALIVE_TOKEN, _)).WillOnce(DoDefault());

    m_aliveSupervision.getSupervisedComponents().push_back("Client1");

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    EXPECT_STREQ(m_aliveSupervision.getUnconfirmedComponents()[0].c_str(), "Client1");

    EXPECT_TRUE(m_aliveSupervision.isHeartbeatTimerRunning());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventHeartbeatTimerExpiredWhileUnconfirmedComponentsVectorIsEmptyAndLogPeriodTimeIsReached__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted_AccumulatedPeriodTimeIsZero)
{
    CCaptureTraces traces;

    // Send event EV_SH_HEARTBEAT_TIMER_EXPIRED repeatedly to let m_accumulatedHeartbeatPeriod become >= 5000 ms.
    for (int i = 0; i < (std::chrono::milliseconds(5000).count() / HEARTBEAT_TIMEOUT.count()); i++)
    {
        m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);
    }

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Heartbeat (5 seconds) (max response time ="));

    EXPECT_TRUE(m_aliveSupervision.getAccumulatedHeartbeatPeriod() == std::chrono::milliseconds(0));
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventHeartbeatTimerExpiredWhileUnconfirmedComponentsVectorIsNotEmptyAndOnlyRegisteredClientIsClient1__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted_HeartbeatTimerIsNotRunning)
{
    CCaptureTraces traces;

    m_aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Heartbeat failure !"));

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Missing alive token response from component \"Client1\""));

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "Number of heartbeats since system start = 0 with heartbeat timer = 100 ms"));

    EXPECT_FALSE(m_aliveSupervision.isHeartbeatTimerRunning());
}

TEST_F(
    AliveSupervison_Test,
    handleEvent__withEventHeartbeatTimerExpiredWhileUnconfirmedComponentsVectorIsNotEmptyAndHeartbeatCounterIsGreaterThanZero__DLTlogOnDebugLevelWithSpeakingMessageIsPrinted)
{
    CCaptureTraces traces;

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_ALIVE_TOKEN_RESPONSE);  // To increase m_heartbeatCounter

    m_aliveSupervision.getUnconfirmedComponents().push_back("Client1");

    m_aliveSupervision.handleEvent(m_evenHandler, EV_SH_HEARTBEAT_TIMER_EXPIRED);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "One or more heartbeats detected since system start"));
}

TEST_F(AliveSupervison_Test, handleEvent_withUnsupportedEvent_doNothing)
{
    m_aliveSupervision.handleEvent(m_evenHandler, EH_GENERIC_EVENT_ID, "Client1");
}
