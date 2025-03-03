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
/// @file      App_StateManager.cpp
/// @brief     App_StateManager
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

// Includes from the project
#include "../../../../deliverables/inc/bosch/vrte/exm/StateClientResult.hpp" // SPONGE
#include "bosch/vrte/exm/StateClient.hpp"
#include "ExpectationsWrapper.hpp"

//Testing includes
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"
#include "mocks/Mock_IApplicationError.hpp"


// Required for TestMacros to find StdReturnType macros
using namespace exm;

///@brief Test fixture for StateClient Integration tests.
///
/// Works well with google test, but care must be taken as single tests are not independent.
/// exmd is running for the entire lifetime of this test case.
class App_StateManager: public ::testing::Test
{
public:
    App_StateManager()
    {}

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

protected:
    bosch::vrte::exm::StateClient stateClient;
    ::testing::NiceMock<exm::testing::Mock_IStateClientNotificator> notified;
    exm::testing::ExpectationsWrapper notificationWaiter;
    char getStateBuffer[100];

};

TEST_F(App_StateManager, SetErrorsinApps)
{
    CheckStartupStateReached();
  
    SetStateCheck("fgChangeToRunningError", "On", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);
    
    SetStateCheck("fgChangeToRunningError", "Off", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    SetStateCheck("fgExitTimeout", "On", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    SetStateCheck("fgExitTimeout", "Off", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    SetStateCheck("fgUnexpectedTermination", "On", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

#ifndef EXM_AR_VERSION_R2111    
    SetStateCheck("fgChangeToTerminatingError", "On", ::bosch::vrte::exm::StateClientResult::FAILED,1,
                        ::bosch::vrte::exm::StateClientResult::FAILED,1);

    SetStateCheck("fgEnterTimeout", "On", ::bosch::vrte::exm::StateClientResult::FAILED,1,
                        ::bosch::vrte::exm::StateClientResult::FAILED,1);
#else
    // Application actually fails while its "Starting"
    SetStateCheck("fgChangeToTerminatingError", "On", ::bosch::vrte::exm::StateClientResult::FAILED,1,
                        ::bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED,1);

    SetStateCheck("fgEnterTimeout", "On", ::bosch::vrte::exm::StateClientResult::FAILED, 1,
                        ::bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED,1);
#endif

    //Set Machine state to Running state
    SetStateCheck("MachineFG", "Running", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

}

