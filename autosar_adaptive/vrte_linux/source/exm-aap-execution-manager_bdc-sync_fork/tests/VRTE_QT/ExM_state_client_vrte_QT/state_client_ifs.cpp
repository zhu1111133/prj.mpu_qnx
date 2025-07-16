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
/// @file      integration_test_demo.cpp
/// @brief     Execution Manager Integration Test
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

// Includes from the project
#include "bosch/vrte/exm/StateClient.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "log/Debug.hpp"
#include "utils/Channel.hpp"
#include "ExpectationsWrapper.hpp"

// Standard includes
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>


//Testing includes
#include "gtest/gtest.h"
#include "TestMacros.hpp"

// Required for TestMacros to find StdReturnType macros
using namespace exm;

class NotificationHandler : public bosch::vrte::exm::IStateClientNotificator
{
public:
    NotificationHandler()
    {
    }

    void ExpectNotifications(uint32_t amount)
    {
        expecWaiter.IncrementExpectationsBy(amount);
    }

    void SetStateFinished(bosch::vrte::exm::StateClientResult result,
            uint32_t nrOfFailedTransitions)
    {
        switch (result)
        {
        case bosch::vrte::exm::StateClientResult::OK:
            DEBUG_INFO("Set state successfully finished.");
            break;
        case bosch::vrte::exm::StateClientResult::CANCELLED:
        case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
        case bosch::vrte::exm::StateClientResult::FAILED:
        case bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES:
        case bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS:
        case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
        case bosch::vrte::exm::StateClientResult::TIMEOUT:
        default:
            printf("Set State transition failed with: %d. Nr of failed transitions: %d\n", result, nrOfFailedTransitions);
            //Avoid warnings if debug printout is omitted.
            (void)nrOfFailedTransitions;
            FAIL()<< "Set state failed.";
            break;
        }
        expecWaiter.SignalOneCall();
    }

    void SetStatePartFinished(bosch::vrte::exm::StateClientResult result,
            const char* funcGroup, const char* funcGroupState)
    {
        switch (result)
        {
            case bosch::vrte::exm::StateClientResult::OK:
            printf("Set State transition for FuncGroup %s successfully completed transition to %s.\n", funcGroup, funcGroupState);
            break;
            case bosch::vrte::exm::StateClientResult::CANCELLED:
            case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
            case bosch::vrte::exm::StateClientResult::FAILED:
            case bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES:
            case bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS:
            case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
            case bosch::vrte::exm::StateClientResult::TIMEOUT:
            default:
            printf("Set State transition for FuncGroup %s failed with: %d. State: %s\n", funcGroup, result, funcGroupState);
            //Avoid warnings if debug printout is omitted.
            (void)funcGroup;
            (void)funcGroupState;
        }
        expecWaiter.SignalOneCall();
    }

    void GetStateFinished(bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState, uint32_t funcGroupStateSize)
    {
        (void)funcGroupState;
        (void)funcGroupStateSize;
        switch (result)
        {
            case bosch::vrte::exm::StateClientResult::OK:
            printf("Got state: %s\n",funcGroupState);
            break;
            case bosch::vrte::exm::StateClientResult::CANCELLED:
            case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
            case bosch::vrte::exm::StateClientResult::FAILED:
            case bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES:
            case bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS:
            case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
            case bosch::vrte::exm::StateClientResult::TIMEOUT:
            default:
            FAIL() << "Get state failed.";
            //Avoid warnings if debug printout is omitted.
            (void)funcGroupState;
            break;
        }
        expecWaiter.SignalOneCall();
    }
    void StartWaiting()
    {
        expecWaiter.StartWaiting(60000);
    }
    void GetExecutionErrorFinished(::bosch::vrte::exm::StateClientResult result,
                    const char* process, uint32_t processNameSize){}
private:
    exm::testing::ExpectationsWrapper expecWaiter;
};

///@brief Test fixture for StateClient Integration tests.
///
/// Works well with google test, but care must be taken as single tests are not independent.
/// exmd is running for the entire lifetime of this test case.
class StateClientIntegrationTest: public ::testing::Test
{
public:
    StateClientIntegrationTest() :
            notified()
    {

    }

    void CheckIfRetrievedStateIs(const char* newState)
    {
        uint32_t length = strnlen(newState, sizeof(getStateBuffer));
        int result = strncmp(newState, getStateBuffer, length);
        ASSERT_EQ(result, 0);
    }
protected:
    bosch::vrte::exm::StateClient stateClient;
    NotificationHandler notified;
    char getStateBuffer[100];

};

/// \test [SWS_EM_01023] [SWS_EM_02241]Basic test of GetStateTimeout functionality
TEST_F(StateClientIntegrationTest, GetStateTimeout)
{
    notified.ExpectNotifications(1);
    bosch::vrte::exm::StateClientResult result = stateClient.GetState(
            "MachineFG", getStateBuffer,
            sizeof(getStateBuffer), notified, 1000);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Startup");
}

/// \test[SWS_EM_01032] Basic test of SetState functionality
TEST_F(StateClientIntegrationTest, SetStateMachineStateRunning)
{
    // One for the partFinished calls and one for the final.
    notified.ExpectNotifications(2);
    bosch::vrte::exm::StateClientResult result = stateClient.SetState("MachineFG", "Running", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();

    // See if running state has been reached
    notified.ExpectNotifications(1);
    result = stateClient.GetState(
            "MachineFG", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Running");

    // Set state of MachineState back to startup
    notified.ExpectNotifications(2);
    result = stateClient.SetState("MachineFG", "Startup", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
}

/// \test [SWS_EM_01107]Basic test of SetState bulk functionality
TEST_F(StateClientIntegrationTest, SetStateBulk)
{
    // 3 for the partFinished calls and one for the final.
    notified.ExpectNotifications(4);
    bosch::vrte::exm::StateClient::TransitionRequests container;
    ASSERT_OK(container.try_emplace_back("MachineFG", "Running"));
    ASSERT_OK(container.try_emplace_back("CruiseControl", "Highway"));
    ASSERT_OK(container.try_emplace_back("Diagnostics", "Idle"));

    bosch::vrte::exm::StateClientResult result = stateClient.SetState(container, notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();

    // See if running state has been reached
    notified.ExpectNotifications(1);
    result = stateClient.GetState(
            "MachineFG", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Running");
    notified.ExpectNotifications(1);
    result = stateClient.GetState("CruiseControl", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Highway");
    notified.ExpectNotifications(1);
    result = stateClient.GetState("Diagnostics", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Idle");

    // Set state of MachineState back to startup and all others to off
    // 3 for the partFinished calls and one for the final.
    notified.ExpectNotifications(4);
    container.clear();
    ASSERT_OK(container.try_emplace_back("MachineFG", "Startup"));
    ASSERT_OK(container.try_emplace_back("CruiseControl", "Off"));
    ASSERT_OK(container.try_emplace_back("Diagnostics", "Off"));

    result = stateClient.SetState(container, notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
}
/// \test Basic test of DefaultFG functionality with no process
TEST_F(StateClientIntegrationTest, EmptyFGCheck)
{
    // One for the partFinished calls and one for the final.
    notified.ExpectNotifications(2);
    bosch::vrte::exm::StateClientResult result = stateClient.SetState("DefaultFunctionGroup", "Default", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();

    // See if Default state has been reached
    notified.ExpectNotifications(1);
    result = stateClient.GetState(
            "DefaultFunctionGroup", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Default");

    // Set state of DefaultFunctionGroup back to off
    notified.ExpectNotifications(2);
    result = stateClient.SetState("DefaultFunctionGroup", "Off", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
}
/// \test[SWS_EM_01110] Verify the initial state of Function Groups is Off
TEST_F(StateClientIntegrationTest, GetInitialState)
{
    notified.ExpectNotifications(1);
    bosch::vrte::exm::StateClientResult result = stateClient.GetState(
            "CruiseControl", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Off");

    notified.ExpectNotifications(1);
    stateClient.GetState(
            "Diagnostics", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Off");

    notified.ExpectNotifications(1);
    stateClient.GetState(
            "DefaultFunctionGroup", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Off");
}




/// \test Check that the MachineState::Restart beahves like a regular state.
///       This is a regression test after the removal of the AP1810 exceptions.
TEST_F(StateClientIntegrationTest, SetStateMachineStateRestart)
{
    // One for the partFinished calls and one for the final.
    notified.ExpectNotifications(2);
    bosch::vrte::exm::StateClientResult result = stateClient.SetState("MachineFG", "Restart", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();

    // See if Restart state has been reached
    notified.ExpectNotifications(1);
    result = stateClient.GetState(
            "MachineFG", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Restart");

    // Set state of MachineState back to startup
    notified.ExpectNotifications(2);
    result = stateClient.SetState("MachineFG", "Startup", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
}

/// \test Check that the MachineState::Shutdown beahves like a regular state.
///       This is a regression test after the removal of the AP1810 exceptions.
TEST_F(StateClientIntegrationTest, SetStateMachineStateShutdown)
{
    // One for the partFinished calls and one for the final.
    notified.ExpectNotifications(2);
    bosch::vrte::exm::StateClientResult result = stateClient.SetState("MachineFG", "Shutdown", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();

    // See if Shutdown state has been reached
    notified.ExpectNotifications(1);
    result = stateClient.GetState(
            "MachineFG", getStateBuffer,
            sizeof(getStateBuffer), notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
    CheckIfRetrievedStateIs("Shutdown");

    // Set state of MachineState back to startup
    notified.ExpectNotifications(2);
    result = stateClient.SetState("MachineFG", "Startup", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notified.StartWaiting();
}
