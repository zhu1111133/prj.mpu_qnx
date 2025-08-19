//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      state_manager.cpp
/// @brief     Execution Manager QT for standalone
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

// Includes from the project
#include "bosch/vrte/exm/StateClient.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "log/Debug.hpp"
#include "utils/Channel.hpp"
#include "ExpectationsWrapper.hpp"

//Testing includes
#include "gtest/gtest.h"
#include "mocks/Mock_IStateClientNotificator.hpp"
#include "TestMacros.hpp"

// Standard includes
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

namespace exm
{
namespace testing
{

///@brief Test fixture for Function Group Integration tests.
///
/// Works well with google test, but care must be taken as single tests are not independent.
/// exmd is running for the entire lifetime of this test case.
class StateClientIntegrationTest: public ::testing::Test
{
public:
    StateClientIntegrationTest()
    {

    }
    void ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState, uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount);
        if (::bosch::vrte::exm::StateClientResult::OK == result)
        {
            EXPECT_CALL(notifier, GetStateFinished(result, ::testing::StrEq(funcGroupState), ::testing::_)).Times(
                    amount).WillRepeatedly(
                    ::testing::InvokeWithoutArgs(&notificationWaiter,
                            &ExpectationsWrapper::SignalOneCall));
        }
        else
        {
            EXPECT_CALL(notifier, GetStateFinished(result, ::testing::_, ::testing::_)).Times(
                    amount).WillRepeatedly(
                    ::testing::InvokeWithoutArgs(&notificationWaiter,
                            &ExpectationsWrapper::SignalOneCall));
        }

    }
    void ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult result,
            uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount);
        //TODO: Improve checking of PartFinished call in PJIF-15779
        EXPECT_CALL(notifier, SetStatePartFinished(::testing::_, ::testing::_, ::testing::_)).Times(::testing::AtLeast(amount));
        EXPECT_CALL(notifier, SetStateFinished(result, ::testing::_)).Times(amount).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&notificationWaiter,
                        &ExpectationsWrapper::SignalOneCall));
    }

    void ExpectSetStateBulkNotification(::bosch::vrte::exm::StateClientResult result,
            uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount + 1);
        EXPECT_CALL(notifier, SetStatePartFinished(result, ::testing::_, ::testing::_)).Times(amount)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&notificationWaiter,
                        &ExpectationsWrapper::SignalOneCall));

        EXPECT_CALL(notifier, SetStateFinished(result, ::testing::_)).Times(1)
                                .WillOnce(::testing::InvokeWithoutArgs(&notificationWaiter,
                                        &ExpectationsWrapper::SignalOneCall));
    }

    void CheckIfRetrievedStateIs(const char* newState)
    {
        uint32_t length = strnlen(newState, sizeof(getStateBuffer));
        int result = strncmp(newState, getStateBuffer, length);
        ASSERT_EQ(result, 0);
    }
protected:
    ::testing::NiceMock<Mock_IStateClientNotificator> notifier;
    ::bosch::vrte::exm::StateClient stateClient;
    ExpectationsWrapper notificationWaiter;
    char getStateBuffer[100];

};

/// \test [SWS_EM_01023] [SWS_EM_02241]Basic test of GetStateTimeout functionality
TEST_F(StateClientIntegrationTest, GetStateTimeout)
{
    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Startup", 1);
    bosch::vrte::exm::StateClientResult result = stateClient.GetState(
            "MachineFG", getStateBuffer,
            sizeof(getStateBuffer), notifier, 1000);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Startup");
}

/// \test[SWS_EM_01032] Basic test of SetState functionality
TEST_F(StateClientIntegrationTest, SetState)
{
    // One for the partFinished calls and one for the final.
    ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);
    bosch::vrte::exm::StateClientResult result = stateClient.SetState("MachineFG", "Running", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();

    // See if running state has been reached
    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Running", 1);
    result = stateClient.GetState(
            "MachineFG", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Running");

    // Set state of MachineState back to startup
    ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);
    result = stateClient.SetState("MachineFG", "Startup", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
}

/// \test [SWS_EM_01107]Basic test of SetState bulk functionality
TEST_F(StateClientIntegrationTest, SetStateBulk)
{
    bosch::vrte::exm::StateClient::TransitionRequests container;
    ASSERT_OK(container.try_emplace_back("MachineFG", "Running"));
    ASSERT_OK(container.try_emplace_back("CruiseControl", "Highway"));
    ASSERT_OK(container.try_emplace_back("Diagnostics", "Idle"));

    ExpectSetStateBulkNotification(bosch::vrte::exm::StateClientResult::OK, container.size());
    bosch::vrte::exm::StateClientResult result = stateClient.SetState(container, notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();


    // See if running state has been reached

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Running", 1);
    result = stateClient.GetState(
            "MachineFG", getStateBuffer,
            sizeof(getStateBuffer), notifier);

    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Running");

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Highway", 1);
    result = stateClient.GetState("CruiseControl", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Highway");

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Idle", 1);
    result = stateClient.GetState("Diagnostics", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Idle");


    container.clear();
    ASSERT_OK(container.try_emplace_back("MachineFG", "Startup"));
    ASSERT_OK(container.try_emplace_back("CruiseControl", "Off"));
    ASSERT_OK(container.try_emplace_back("Diagnostics", "Off"));

    // Set state of MachineState back to startup and all others to off
    // 3 for the partFinished calls and one for the final.

    ExpectSetStateBulkNotification(bosch::vrte::exm::StateClientResult::OK, container.size());
    result = stateClient.SetState(container, notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
}
/// \test Basic test of DefaultFG functionality with no process
TEST_F(StateClientIntegrationTest, EmptyFGCheck)
{
    ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);
    bosch::vrte::exm::StateClientResult result = stateClient.SetState("DefaultFunctionGroup", "Default", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();

    // See if Default state has been reached
    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Default", 1);
    result = stateClient.GetState(
            "DefaultFunctionGroup", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Default");

    // Set state of DefaultFunctionGroup back to off
    ExpectSetStateNotification(bosch::vrte::exm::StateClientResult::OK, 1);
    result = stateClient.SetState("DefaultFunctionGroup", "Off", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
}
/// \test[SWS_EM_01110] Verify the initial state of Function Groups is Off
TEST_F(StateClientIntegrationTest, GetInitialState)
{
    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Off", 1);
    bosch::vrte::exm::StateClientResult result = stateClient.GetState(
            "CruiseControl", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Off");

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Off",1);
    stateClient.GetState(
            "Diagnostics", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Off");

    ExpectGetStateNotification(bosch::vrte::exm::StateClientResult::OK, "Off", 1);
    stateClient.GetState(
            "DefaultFunctionGroup", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting();
    CheckIfRetrievedStateIs("Off");
}
} //namespace testing
} //namespace exm
