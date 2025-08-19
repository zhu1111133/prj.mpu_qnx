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
/// @file      demo_state_manager.cpp
/// @brief     Execution Manager Integration Test
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

// Includes from the project
#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/StateClient.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "log/Debug.hpp"
#include "ExpectationsWrapper.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

// Standard includes
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>


// Test relevant includes
#include "test_support.hpp"
#include "demo_helper.hpp"

// Defines for positive/negative returns from function calls:
// - ChangeStateTo(...)
// - GetState(...)
// - GetState_timeout(...)
#define POS_RESPONSE    0
#define NEG_RESPONSE    -1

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
                    DEBUG_INFO_F("Set State transition failed with: %d. Nr of failed transitions: %d\n", result, nrOfFailedTransitions);
                    TEST_FAILED("Set state failed.");
                break;
            }
            expecWaiter.SignalOneCall();
            (void) nrOfFailedTransitions;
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
                DEBUG_INFO_F("Set State transition for FuncGroup %s failed with: %d. State: %s\n", funcGroup, result, funcGroupState);

            }
            (void) funcGroup;
            (void) funcGroupState;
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
                    DEBUG_INFO_F("Get state failed with %d", static_cast<uint32_t>(result));
                    TEST_FAILED("Get state failed.");
                break;
            }
            expecWaiter.SignalOneCall();
        }

        int ChangeStateTo(const char * state_name)
        {
            if (stateClient.SetState(fg_name, state_name, *this)
                    != bosch::vrte::exm::StateClientResult::OK)
            {
                // error!
                return -1;
            }
            expecWaiter.IncrementExpectationsBy(1);
            // successful set state request
            return 0;
        }
        int GetState(char * state_buffer, int max_size)
        {
            if (stateClient.GetState(fg_name, state_buffer, max_size, *this)
                    != bosch::vrte::exm::StateClientResult::OK)
            {
                // error!
                return -1;
            }
            // successful set state request
            expecWaiter.IncrementExpectationsBy(1);
            return 0;
        }
        int GetState_timeout(char * state_buffer, int max_size, int timeout)
        {
            if (stateClient.GetState(fg_name, state_buffer, max_size, *this, timeout)
                    != bosch::vrte::exm::StateClientResult::OK)
            {
                // error!
                return -1;
            }
            // successful set state request
            expecWaiter.IncrementExpectationsBy(1);
            return 0;
        }
        void StartWaiting() {
            expecWaiter.StartWaiting(60000);
        }

        void GetExecutionErrorFinished(::bosch::vrte::exm::StateClientResult result,
                    const char* process, uint32_t processNameSize){}
    private:
        char fg_name[100];
        bosch::vrte::exm::StateClient stateClient;
        exm::testing::ExpectationsWrapper expecWaiter;
};

int main( void )
{
    TEST_START("demo_state_manager_integration");

    MyStateClient MyMachineStateClient(exm::FuncGroup::MachineFG);
    char MyFG1buff[100];

    TEST_REPORT_STATE_OK(kRunning);

    DEBUG_INFO("Reported running.");
    // Check if startup state is complete
    checkIfEqual(POS_RESPONSE, MyMachineStateClient.GetState_timeout(MyFG1buff, sizeof(MyFG1buff), 1000));
    DEBUG_INFO("Returned from GetState_timeout.");
    MyMachineStateClient.StartWaiting();
    // Set state of Function Group to running
    checkIfEqual(POS_RESPONSE, MyMachineStateClient.ChangeStateTo("Running"));
    DEBUG_INFO("Initiated state change to running.");
    MyMachineStateClient.StartWaiting();

    DEBUG_INFO("Trying to read state.");
    // See if running state has been reached
    checkIfEqual(POS_RESPONSE, MyMachineStateClient.GetState(MyFG1buff, sizeof(MyFG1buff)));
    MyMachineStateClient.StartWaiting();
    DEBUG_INFO("Read done.");

    // Set state of Function Group back to startup
    checkIfEqual(POS_RESPONSE, MyMachineStateClient.ChangeStateTo(exm::FuncGroupState::STARTUP));
    DEBUG_INFO("Initiated state change to startup.");
    MyMachineStateClient.StartWaiting();

    DEBUG_INFO("Trying to read state.");
    // See if running state has been reached
    checkIfEqual(POS_RESPONSE, MyMachineStateClient.GetState(MyFG1buff, sizeof(MyFG1buff)));
    MyMachineStateClient.StartWaiting();
    DEBUG_INFO("Read done.");

    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");

    while(1) {
        sleep(1);
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return 0;
}

