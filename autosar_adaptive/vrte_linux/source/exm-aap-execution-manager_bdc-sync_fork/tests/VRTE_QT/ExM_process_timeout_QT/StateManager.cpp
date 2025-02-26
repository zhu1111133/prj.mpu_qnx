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
/// @file      StateManager.cpp
/// @brief     Execution Manager Integration Test
/// @copyright Robert Bosch GmbH 2018
/// @author    
//=============================================================================

// Includes from the project
#include "bosch/vrte/exm/StateClient.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/Channel.hpp"
#include "ExpectationsWrapper.hpp"


//Testing includes
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "FileSync.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"

// Standard includes
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>


// Required for TestMacros to find StdReturnType macros
using namespace exm;

///@brief Test fixture for StateClient Integration tests.
///
/// Works well with google test, but care must be taken as single tests are not independent.
/// exmd is running for the entire lifetime of this test case.
class StateManager: public ::testing::Test
{
public:
    StateManager()
    {}

    void SetUp() override
    {
        //Set Off state for MyfunctionGroup
        ExpectSetStateFinishedNotification(::bosch::vrte::exm::StateClientResult::OK, 1);
        ExpectSetStatePartFinishedNotification(::bosch::vrte::exm::StateClientResult::OK, 1);
        bosch::vrte::exm::StateClientResult result = stateClient.SetState("MyFunctionGroup", "Off", notified);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
        StartWaiting();
        ::testing::Mock::VerifyAndClearExpectations(&notified);
    }

    void ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState, uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount);
        if (::bosch::vrte::exm::StateClientResult::OK == result)
        {
            EXPECT_CALL(notified, GetStateFinished(result, ::testing::StrEq(funcGroupState), ::testing::_)).Times(
                    amount).WillRepeatedly(
                    ::testing::InvokeWithoutArgs(&notificationWaiter,
                            &exm::testing::ExpectationsWrapper::SignalOneCall));
        }
        else
        {
            EXPECT_CALL(notified, GetStateFinished(result, ::testing::_, ::testing::_)).Times(
                    amount).WillRepeatedly(
                    ::testing::InvokeWithoutArgs(&notificationWaiter,
                            &exm::testing::ExpectationsWrapper::SignalOneCall));
        }

    }

    void ExpectSetStateFinishedNotification(::bosch::vrte::exm::StateClientResult result,
            uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount);
        EXPECT_CALL(notified, SetStateFinished(result, ::testing::_)).Times(amount).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&notificationWaiter,
                        &exm::testing::ExpectationsWrapper::SignalOneCall));
    }

    void ExpectSetStatePartFinishedNotification(::bosch::vrte::exm::StateClientResult result, uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount);
        EXPECT_CALL(notified, SetStatePartFinished(result, ::testing::_, ::testing::_)).Times(amount).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&notificationWaiter,
                        &exm::testing::ExpectationsWrapper::SignalOneCall));
    }
    
    void StartWaiting()
    {
        notificationWaiter.StartWaiting(60000);
    }

    void CheckStartupStateReached()
    {
        ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK, 
                                FuncGroupState::STARTUP, 1);
        bosch::vrte::exm::StateClientResult result = stateClient.GetState(
                "MachineFG", getStateBuffer,
                sizeof(getStateBuffer), notified, 30000);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
        StartWaiting();

        ::testing::Mock::VerifyAndClearExpectations(&notified);
    }

    void SetStateCheck(const char* const funcGroup, const char* const funcGroupState,
                ::bosch::vrte::exm::StateClientResult SetStateFinishResult,
                uint32_t amount1,
                ::bosch::vrte::exm::StateClientResult SetStatePartFinishResult,
                uint32_t amount2)
    {
        ExpectSetStateFinishedNotification(SetStateFinishResult, amount1);
        ExpectSetStatePartFinishedNotification(SetStatePartFinishResult, amount2);
        bosch::vrte::exm::StateClientResult result = stateClient.SetState(
                                                        funcGroup, funcGroupState, notified);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
        StartWaiting();

        ::testing::Mock::VerifyAndClearExpectations(&notified);
    }

    void CreateFile(const char* const filename)
    {
        std::ofstream file(filename);
        ASSERT_TRUE(FileSync::Exists(filename)); 
    }
    void RemoveFile(const char* const filename)
    {
        remove(filename);
        ASSERT_FALSE(FileSync::Exists(filename));
    }

protected:
    bosch::vrte::exm::StateClient stateClient;
    ::testing::NiceMock<exm::testing::Mock_IStateClientNotificator> notified;
    exm::testing::ExpectationsWrapper notificationWaiter;
    char getStateBuffer[100];

};

TEST_F(StateManager, StartTimeout)
{
    //wait for MachineState to reach Startup state
    CheckStartupStateReached();   

    //Create ProcessBEnterTimeout.txt file to get timout error from Process_B
    CreateFile("ProcessBEnterTimeout.txt");

    //Set MyFunctionGroup to State1 when ProcessBEnterTimeout exists
    SetStateCheck("MyFunctionGroup", "State1", ::bosch::vrte::exm::StateClientResult::FAILED,1,
                        ::bosch::vrte::exm::StateClientResult::FAILED,1);

    // Change state back to "Off" state as State1 is in error state
    SetStateCheck("MyFunctionGroup", "Off", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    //Remove ProcessBEnterTimeout.txt file to recover process_B enter timeout
    RemoveFile("ProcessBEnterTimeout.txt");

    //Set MyFunctionGroup to Statle1 when ProcessBEnterTimeout doesn't exist
    SetStateCheck("MyFunctionGroup", "State1", ::bosch::vrte::exm::StateClientResult::OK,1,
                    ::bosch::vrte::exm::StateClientResult::OK,1);
}

TEST_F(StateManager, StopTimeout)
{
    // Create ProcessCExitTimeout.txt file for notifying ProcessC that we want to provoke an exit timeout
    CreateFile("ProcessCExitTimeout.txt");

    //Set MyFunctionGroup to State2 when ProcessCExitTimeout exists
    SetStateCheck("MyFunctionGroup", "State2", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    // Change state back to "Off" which should lead to an exit timeout of ProcessC
    //TODO: Followup the story 546151
    SetStateCheck("MyFunctionGroup", "Off", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    //Remove ProcessCExitTimeout.txt file
    RemoveFile("ProcessCExitTimeout.txt");

    // Set MyFunctionGroup to State2 when ProcessBEnterTimeout doesn't exist
    SetStateCheck("MyFunctionGroup", "State2", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    // Change state back to "Off" which should not lead to an exit timeout of ProcessC
    SetStateCheck("MyFunctionGroup", "Off", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);
}

