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

class MyStateClient: public bosch::vrte::exm::IStateClientNotificator
{
public:
    MyStateClient(const char* fg_name_)
    {
        memset(fg_name, 0, sizeof(fg_name));
        size_t length = strnlen(fg_name_, sizeof(fg_name));
        memcpy(this->fg_name, fg_name_, length);
    }

    void SetStateFinished(bosch::vrte::exm::StateClientResult result, uint32_t nrOfFailedTransitions)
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
                FAIL() << "Set state failed.";
            break;
        }
        expecWaiter.SignalOneCall();
    }

    void SetStatePartFinished(bosch::vrte::exm::StateClientResult result,
                        const char* funcGroup, const char* funcGroupState) {
        switch (result)
        {
        case bosch::vrte::exm::StateClientResult::OK:
            DEBUG_INFO_F("Set State transition for FuncGroup %s successfully completed transition to %s.\n", funcGroup, funcGroupState);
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
    }

    void GetStateFinished(bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState, uint32_t funcGroupStateSize)
    {
        (void)funcGroupState;
        (void)funcGroupStateSize;
        switch (result)
        {
            case bosch::vrte::exm::StateClientResult::OK:
            DEBUG_INFO_F("Got state: %s\n",funcGroupState);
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

    int ChangeStateTo(const char * state_name)
    {
        printf("ChangeStateTo of FG %s to %s\n", fg_name, state_name);
        if (stateClient.SetState(fg_name, state_name, *this)
                != bosch::vrte::exm::StateClientResult::OK)
        {
            // error!
            return FAILED;
        }
        expecWaiter.IncrementExpectationsBy(1);
        // successful set state request
        DEBUG_INFO("ChangeStateTo done.");
        return OK;
    }
    int GetState(char * state_buffer, int max_size)
    {
        printf("GetState of FG %s.\n", fg_name);
        if (stateClient.GetState(fg_name, state_buffer, max_size, *this)
                != bosch::vrte::exm::StateClientResult::OK)
        {
            // error!
            return FAILED;
        }
        // successful set state request
        expecWaiter.IncrementExpectationsBy(1);
        DEBUG_INFO("GetState done.");
        return OK;
    }
    int GetState_timeout(char * state_buffer, int max_size, int timeout)
    {
        printf("GetState_timeout of FG %s.\n", fg_name);
        if (stateClient.GetState(fg_name, state_buffer, max_size, *this, timeout)
                != bosch::vrte::exm::StateClientResult::OK)
        {
            // error!
            return FAILED;
        }
        // successful set state request
        expecWaiter.IncrementExpectationsBy(1);
        DEBUG_INFO("GetState_timeout done.");
        return OK;
    }
    void StartWaiting()
    {
        expecWaiter.StartWaiting(60000);
    }

    void GetExecutionErrorFinished(::bosch::vrte::exm::StateClientResult result,
                    const char* process, uint32_t processNameSize){}

    static int OK;
    static int FAILED;
private:
    char fg_name[100];
    bosch::vrte::exm::StateClient stateClient;
    exm::testing::ExpectationsWrapper expecWaiter;
};

int MyStateClient::OK = 0;
int MyStateClient::FAILED = -1;
///@brief Test fixture for Function Group Integration tests.
///
/// Works well with google test, but care must be taken as single tests are not independent.
/// exmd is running for the entire lifetime of this test case.
class FuncGroupIntegrationTests: public ::testing::Test
{
public:
    FuncGroupIntegrationTests() :
            machineStateClient(exm::FuncGroup::MachineFG), cruiseControlClient(
                    "CruiseControl"), diagnosticsStateClient("Diagnostics")
    {

    }

    void CheckIfRetrievedStateIs(const char* newState) {
        uint32_t length = strnlen(newState, sizeof(getStateBuffer));
        int result = strncmp(newState, getStateBuffer, length);
        ASSERT_EQ(result, 0);
    }
protected:
    MyStateClient machineStateClient;
    MyStateClient cruiseControlClient;
    MyStateClient diagnosticsStateClient;
    char getStateBuffer[100];

};

/// \test Basic test of GetStateTimeout functionality
TEST_F(FuncGroupIntegrationTests, GetStateTimeout)
{
    int result = machineStateClient.GetState_timeout(getStateBuffer,
            sizeof(getStateBuffer), 2000);
    ASSERT_EQ(result, MyStateClient::OK);
    machineStateClient.StartWaiting();
    CheckIfRetrievedStateIs(exm::FuncGroupState::STARTUP);
}

/// \test Basic test of SetState functionality
TEST_F(FuncGroupIntegrationTests, SetStateBasic)
{
    int result = machineStateClient.ChangeStateTo("Running");
    ASSERT_EQ(result, MyStateClient::OK);
    machineStateClient.StartWaiting();
}

/// \test Basic test of GetState functionality
TEST_F(FuncGroupIntegrationTests, GetStateBasic)
{
    // See if running state has been reached
    int result = machineStateClient.GetState(getStateBuffer,
            sizeof(getStateBuffer));
    ASSERT_EQ(result, MyStateClient::OK);
    machineStateClient.StartWaiting();
    CheckIfRetrievedStateIs("Running");
}

/// \test Testing multiple set state calls.
TEST_F(FuncGroupIntegrationTests, MultipleSetState)
{
    //Start another FG.
    int result = cruiseControlClient.ChangeStateTo("Highway");
    ASSERT_EQ(result, MyStateClient::OK);
    cruiseControlClient.StartWaiting();
    result = cruiseControlClient.GetState(getStateBuffer,
            sizeof(getStateBuffer));
    cruiseControlClient.StartWaiting();
    CheckIfRetrievedStateIs("Highway");

    //And yet another
    result = diagnosticsStateClient.ChangeStateTo("Idle");
    ASSERT_EQ(result, MyStateClient::OK);
    diagnosticsStateClient.StartWaiting();
    result = diagnosticsStateClient.GetState(getStateBuffer,
            sizeof(getStateBuffer));
    diagnosticsStateClient.StartWaiting();
    CheckIfRetrievedStateIs("Idle");
    //Turn them off one after the other
    result = cruiseControlClient.ChangeStateTo(exm::FuncGroupState::OFF);
    ASSERT_EQ(result, MyStateClient::OK);
    cruiseControlClient.StartWaiting();
    result = diagnosticsStateClient.ChangeStateTo(exm::FuncGroupState::OFF);
    ASSERT_EQ(result, MyStateClient::OK);
    diagnosticsStateClient.StartWaiting();
}

/// \test Testing multiple parallel get state calls.
TEST_F(FuncGroupIntegrationTests, MultipleParallelGetState)
{
    int result = cruiseControlClient.GetState(getStateBuffer,
            sizeof(getStateBuffer));
    ASSERT_EQ(result, MyStateClient::OK);
    result = diagnosticsStateClient.GetState(getStateBuffer,
            sizeof(getStateBuffer));
    ASSERT_EQ(result, MyStateClient::OK);
    cruiseControlClient.StartWaiting();
    diagnosticsStateClient.StartWaiting();
}

/// \test Testing multiple parallel set state calls.
TEST_F(FuncGroupIntegrationTests, MultipleParallelSetState)
{
    //Start both FGs in parallel
    int result = cruiseControlClient.ChangeStateTo("Highway");
    ASSERT_EQ(result, MyStateClient::OK);
    result = diagnosticsStateClient.ChangeStateTo("Idle");
    ASSERT_EQ(result, MyStateClient::OK);
    cruiseControlClient.StartWaiting();
    diagnosticsStateClient.StartWaiting();

    //Change state of both in parallel
    result = cruiseControlClient.ChangeStateTo("Parking");
    ASSERT_EQ(result, MyStateClient::OK);
    result = diagnosticsStateClient.ChangeStateTo("Workshop");
    ASSERT_EQ(result, MyStateClient::OK);
    cruiseControlClient.StartWaiting();
    diagnosticsStateClient.StartWaiting();

    //Turn them both off
    result = cruiseControlClient.ChangeStateTo(exm::FuncGroupState::OFF);
    ASSERT_EQ(result, MyStateClient::OK);
    result = diagnosticsStateClient.ChangeStateTo(exm::FuncGroupState::OFF);
    ASSERT_EQ(result, MyStateClient::OK);
    cruiseControlClient.StartWaiting();
    diagnosticsStateClient.StartWaiting();
}

TEST_F(FuncGroupIntegrationTests, Cleanup) {
    // Set state of Function Group back to startup
    int result = machineStateClient.ChangeStateTo(exm::FuncGroupState::STARTUP);
    ASSERT_EQ(result, MyStateClient::OK);
    machineStateClient.StartWaiting();

    // See if running state has been reached
    result = machineStateClient.GetState(getStateBuffer,
            sizeof(getStateBuffer));
    ASSERT_EQ(result, MyStateClient::OK);
    machineStateClient.StartWaiting();
    CheckIfRetrievedStateIs(exm::FuncGroupState::STARTUP);
}
