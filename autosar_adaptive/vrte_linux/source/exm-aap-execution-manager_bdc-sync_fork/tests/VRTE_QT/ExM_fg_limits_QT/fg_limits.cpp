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

#include "exm_config/src/TestSettings.hpp"

// Standard includes
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>


//Testing includes
#include "gtest/gtest.h"
#include "mocks/Mock_IStateClientNotificator.hpp"

namespace exm
{
namespace testing
{

///@brief Test fixture for Function Group Integration tests.
///
/// Works well with google test, but care must be taken as single tests are not independent.
/// exmd is running for the entire lifetime of this test case.
class FuncGroupIntegrationTests: public ::testing::Test
{
public:
    FuncGroupIntegrationTests()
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
protected:
    ::testing::NiceMock<Mock_IStateClientNotificator> notifier;
    ::bosch::vrte::exm::StateClient stateClient;
    ExpectationsWrapper notificationWaiter;
    char getStateBuffer[100];

};

/// \test Basic test of GetStateTimeout functionality
TEST_F(FuncGroupIntegrationTests, GetStateTimeout)
{
    //Used here to ensure STARTUP state is reached.
    ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK, FuncGroupState::STARTUP,
            1);
    ::bosch::vrte::exm::StateClientResult result = stateClient.GetState(FuncGroup::MachineFG,
            getStateBuffer, sizeof(getStateBuffer), notifier, 1000);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
}

/// \test Testing multiple set calls, but consecutively.
TEST_F(FuncGroupIntegrationTests, MultipleSetState)
{
    //Loop over all configured FGs and set all states
    char fgName[32];
    memset(fgName, 0, sizeof(fgName));
    char fgStateName[32] =
    { 0 };
    memset(fgStateName, 0, sizeof(fgStateName));
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    for (uint32_t i = 0; i < utils::MAX_FUNC_GROUP - 1; i++)
    {
        sprintf(fgName, "fgName_%d", i);
        for (uint32_t j = 0; j < utils::MAX_FUNC_GROUP_STATE_PER_FG; j += 2)
        {
            sprintf(fgStateName, "fgState_%d", j);
            ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::OK, 1);
            result = stateClient.SetState(fgName, fgStateName, notifier);
            ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
            notificationWaiter.StartWaiting(60000);
        }
        //Set FG to OFF state again.
        ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::OK, 1);
        result = stateClient.SetState(fgName, FuncGroupState::OFF, notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
        notificationWaiter.StartWaiting(60000);
    }
    //TODO: add get state call? Go in arbitrary steps to launch/stop more than one application?
}

/// \test Testing multiple set and get state calls, but less ordered than the previous test
TEST_F(FuncGroupIntegrationTests, MultipleSetStateJumps)
{
    //Loop over special FGs and set some states.
    char fgName[32];
    memset(fgName, 0, sizeof(fgName));
    char fgStateName[32] =
    { 0 };
    memset(fgStateName, 0, sizeof(fgStateName));
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    for (uint32_t i = 0; i < MAX_FG_TESTED - 1; i++)
    {
        sprintf(fgName, "fgName_%d", i);
        for (uint32_t j = 3; j < MAX_FG_STATES_TESTED; j += 3)
        {
            sprintf(fgStateName, "fgState_%d", j);
            ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::OK, 1);
            result = stateClient.SetState(fgName, fgStateName, notifier);
            ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
            notificationWaiter.StartWaiting(60000);
            ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK, fgStateName, 1);
            result = stateClient.GetState(fgName, getStateBuffer,
                    sizeof(getStateBuffer), notifier);
            ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
            notificationWaiter.StartWaiting(60000);
        }
        //Set FG to OFF state again.
        ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::OK, 1);
        result = stateClient.SetState(fgName, FuncGroupState::OFF, notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
        notificationWaiter.StartWaiting(60000);
        ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK, FuncGroupState::OFF,
                1);
        result = stateClient.GetState(fgName, getStateBuffer,
                sizeof(getStateBuffer), notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
        notificationWaiter.StartWaiting(60000);
    }
}

/// \test Testing multiple parallel set state calls.
TEST_F(FuncGroupIntegrationTests, MultipleParallelSetState)
{
    //Send maximum allowed number of requests.
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    char fgName[32];
    memset(fgName, 0, sizeof(fgName));
    // Randomly selected state for this test. Higher number makes test take longer.
    const char* fgStateName = "fgState_2";
    ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::OK,
            utils::MAX_FUNC_GROUP_PARALLEL_REQUEST);
    for (uint32_t i = 0; i < utils::MAX_FUNC_GROUP_PARALLEL_REQUEST; i++)
    {
        sprintf(fgName, "fgName_%d", i);

        result = stateClient.SetState(fgName, fgStateName, notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }
    notificationWaiter.StartWaiting(60000);
    //Doing too many set state calls in parallel deterministically is difficult, as it depends on scheduling.
}

/// \test Testing multiple parallel get state calls.
TEST_F(FuncGroupIntegrationTests, MultipleParallelGetState)
{
    //Send maximum allowed number of requests.
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    char fgName[32];
    memset(fgName, 0, sizeof(fgName));
    // Randomly selected state for this test. Higher number makes test take longer.
    const char* fgStateName = "fgState_2";
    ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK, fgStateName,
            utils::MAX_FUNC_GROUP_PARALLEL_REQUEST);
    for (uint32_t i = 0; i < utils::MAX_FUNC_GROUP_PARALLEL_REQUEST; i++)
    {
        sprintf(fgName, "fgName_%d", i);
        result = stateClient.GetState(fgName, getStateBuffer,
                sizeof(getStateBuffer), notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }
    notificationWaiter.StartWaiting(60000);
}

/// \test Testing multiple parallel blocking get state calls.
TEST_F(FuncGroupIntegrationTests, MultipleParallelGetStateBlocking)
{
    //Send maximum allowed number of requests.
    uint32_t timeoutMs = 200;
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    char fgName[32];
    memset(fgName, 0, sizeof(fgName));
    // Randomly selected state for this test. Higher number makes test take longer.
    const char* fgStateName = "fgState_2";
    ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK, fgStateName,
            utils::MAX_FUNC_GROUP_PARALLEL_REQUEST);
    for (uint32_t i = 0; i < utils::MAX_FUNC_GROUP_PARALLEL_REQUEST; i++)
    {
        sprintf(fgName, "fgName_%d", i);
        result = stateClient.GetState(fgName, getStateBuffer,
                sizeof(getStateBuffer), notifier, timeoutMs);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }
    notificationWaiter.StartWaiting(60000);
}

/// \test Cleanup settings, set all FGs to off.
TEST_F(FuncGroupIntegrationTests, Cleanup)
{
    //Turn FGs off again. Also in parallel.
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    char fgName[32];
    memset(fgName, 0, sizeof(fgName));
    ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::OK,
            utils::MAX_FUNC_GROUP_PARALLEL_REQUEST);
    for (uint32_t i = 0; i < utils::MAX_FUNC_GROUP_PARALLEL_REQUEST; i++)
    {
        sprintf(fgName, "fgName_%d", i);
        result = stateClient.SetState(fgName, FuncGroupState::OFF, notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }
    notificationWaiter.StartWaiting(60000);
}

/// \test Invalid inputs to the FG client.
TEST_F(FuncGroupIntegrationTests, InvalidInputsLocal)
{
    //nullptr on set state.
    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState(nullptr, "State1",
            notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.SetState("FG1", nullptr, notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState(nullptr, getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState("FG1", nullptr, sizeof(getStateBuffer),
            notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState("FG1", getStateBuffer, 0, notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState("FG1", getStateBuffer, sizeof(getStateBuffer),
            notifier, 0);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// \test Test responses for non-configured function groups and states.
TEST_F(FuncGroupIntegrationTests, InvalidInputsRemote)
{
    //Unknown FG, set state
    ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::FAILED, 1);
    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState(
            "SomeUnknownFGwithARatherLongName", "fgState_2", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
    //Unknown state, set state
    //Check that FG exists first.
    ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK, FuncGroupState::OFF, 1);
    result = stateClient.GetState("fgName_1", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
    ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::FAILED, 1);
    result = stateClient.SetState("fgName_1", "Some Undefined Function Group State.",
            notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
    //Unknown group and state, set state
    ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::FAILED, 1);
    result = stateClient.SetState("some unknown func group.",
            "Some Undefined Function Group State.", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
    //Unknown FG, get state
    ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, "", 1);
    result = stateClient.GetState("Another unknown FG.", getStateBuffer,
            sizeof(getStateBuffer), notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
    //Correct FG, but return buffer too small, get state.
    //Go to some known state first.
    ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::OK, 1);
    result = stateClient.SetState("fgName_2", "fgState_2", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
    //Currently, this only causes a warning and a truncated response.
    ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK, "fgS", 1);
    result = stateClient.GetState("fgName_2", getStateBuffer, 4, notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
    //Cleanup
    ExpectSetStateNotification(::bosch::vrte::exm::StateClientResult::OK, 1);
    result = stateClient.SetState("fgName_2", FuncGroupState::OFF, notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    notificationWaiter.StartWaiting(60000);
}

}  // namespace testing
}  // namespace exm

//Test implementation:
//- Drive FG limit. -> EarlyApp_Config              MultipleSetState
//- Drive FG state limit. -> EarlyApp_Config        MultipleSetState
//- Drive FG and FG state limit.                    MultipleSetState
//- Drive parallel get state limit.                 MultipleParallelGetState
//- Drive parallel set state limit.                 MultipleParallelSetState
//- Bad inputs for state client                     InvalidInputsLocal
//- Good inputs for client, but not configured.     InvalidInputsRemote
