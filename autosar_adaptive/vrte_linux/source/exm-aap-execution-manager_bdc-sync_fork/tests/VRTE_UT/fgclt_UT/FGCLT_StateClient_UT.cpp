//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2018
 *  \author    baetz
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"

#include <pthread.h>
#include <string.h>

#include "bosch/vrte/exm/StateClient.hpp"
#include "utils/EnVariables.hpp"
#include "FGCLT_Base_UT.hpp"

namespace exm
{

namespace testing
{

/// @class    FGCLT_StateClient_UT
/// @brief Test fixture for tests of the StateClient class.
/// Tests the complete StateClient library. As there is a single
/// global object in the background, the component under test is not
/// destroyed and rebuilt after each test.
/// In effect, failing tests may adversely affect the following tests.
///
/// @page FGCLT_StateClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGCLT_StateClient_UT
///      :id: TS_UT_FGCLT_StateClient
///      :status: accepted
///      :tests: SC_EXM_FGCLT
///
///      **Test Scope**
///
///           This test is focusing on the functionality of the StateClient class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for the FGCLT_StateClient_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FGCLT_StateClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGCLT_StateClient_UT: public FGCLT_Base_UT
{
public:
    FGCLT_StateClient_UT() :
            stateClient(), localClient()
    {

    }

    virtual ~FGCLT_StateClient_UT()
    {
        int result = unsetenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR);
        EXPECT_EQ(result, 0);
        result = unsetenv(utils::CLIENT_SEND_PIPE_ENV_VAR);
        EXPECT_EQ(result, 0);
    }
    void SetUp()
    {
        FGCLT_Base_UT::SetUp();
        //Set env vars to read from StateClient
        //Reserve buffer for int string, unint64 is about 10^18, so 20 chars should be sufficient with margin.
        char buffer[20];
        int rv = sprintf(buffer, "%d", fds_1[0]);
        ASSERT_GT(rv, 0);
        //Set the env var. Overwriting old value should not be necessary.
        rv = setenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, buffer, 0);
        ASSERT_EQ(rv, 0);

        rv = sprintf(buffer, "%d", fds_2[1]);
        ASSERT_GT(rv, 0);
        //Set the env var. Overwriting old value should not be necessary.
        rv = setenv(utils::CLIENT_SEND_PIPE_ENV_VAR, buffer, 0);
        ASSERT_EQ(rv, 0);
    }

    void TearDown()
    {
        FGCLT_Base_UT::TearDown();
    }
    ::bosch::vrte::exm::StateClient stateClient; //!< Component Under Test

protected:
    FuncGroupClient localClient;
};

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, SetStateBasic)
{
    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);

    ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);

    WaitForResponses();
    //Short time wait is necessary here and in all following tests to
    //avoid a "race condition" in FuncGroupJob to affect tests
    //which execute in fast succession. (A job may not be freed yet at the
    //beginning of the next test, see comment in FuncGroupJob.cpp, l. 251).
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, GetStateBasic)
{
    const char* fgState = "TestState_1";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    ::bosch::vrte::exm::StateClientResult result = stateClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);

    ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, fgState);

    WaitForResponses();
    int strTest = strcmp(fgStateBuffer, fgState);
    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of GetState call with timeout functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, GetStateTimeout)
{
    const uint32_t overallTimeoutMs = 1500;
    const uint32_t inTransitionRepetitions = 10;
    const char* fgCurrentState = "FinallyReachedThisState";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    ::bosch::vrte::exm::StateClientResult result = stateClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier, overallTimeoutMs);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);

    //Repeatedly send a number of IN_TRANSITION messages
    for (uint32_t i = 0; i < inTransitionRepetitions; i++)
    {
        WaitForShortTimeInterval();
        ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::IN_TRANSITION, "");
    }
    ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, fgCurrentState);

    WaitForResponses();

    int strTest = strcmp(fgStateBuffer, fgCurrentState);
    ASSERT_EQ(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check SetState Callbacks**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, CheckSetStateCallbacks)
{
    const char* funcGroup = "FG1";
    const char* funcGroupState = "State1";

    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState(funcGroup, funcGroupState,
            notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);
    ExpectCorrectSetStatePartFinishedCalls(1, funcGroup, funcGroupState);
    ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);

    WaitForResponses();
    WaitForShortTimeInterval();
}

// /// @page FGCLT_StateClient_TestCases
// /// @{
// /// @verbatim embed:rst:leading-slashes
// /// **Test case: Test callback deadlocks for SetState**
// ///
// /// @endverbatim
// /// @}
// TEST_F(FGCLT_StateClient_UT, SetStateCallbackDeadlock)
// {
//     TestCallback_StateClientNotificator test_notificator(stateClient,
//             expectationWaiter, notifier);
//     expectationWaiter.IncrementExpectationsBy(2);

//     ::bosch::vrte::exm::StateClientResult result = stateClient.SetState("FG1", "State1",
//             test_notificator);
//     ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

//     ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 2);

//     ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);
//     ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);
//     ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);

//     WaitForResponses();
//     WaitForShortTimeInterval();
// }

// /// @page FGCLT_StateClient_TestCases
// /// @{
// /// @verbatim embed:rst:leading-slashes
// /// **Test case: Test callback deadlocks for GetState**
// ///
// /// @endverbatim
// /// @}
// TEST_F(FGCLT_StateClient_UT, GetStateCallbackDeadlock)
// {
//     TestCallback_StateClientNotificator test_notificator(stateClient,
//             expectationWaiter, notifier);
//     expectationWaiter.IncrementExpectationsBy(1);

//     const char* fgState = "TestState_1";
//     char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
//     { 0 };
//     ::bosch::vrte::exm::StateClientResult result = stateClient.GetState("FG1", fgStateBuffer,
//             sizeof(fgStateBuffer), test_notificator);
//     ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

//     ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, fgState);
//     ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, fgState);

//     WaitForResponses();
//     int strTest = strcmp(fgStateBuffer, fgState);
//     ASSERT_EQ(strTest, 0);
//     WaitForShortTimeInterval();
// }

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful GetState call, but returned state string is longer than buffer**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, LongResponse)
{
    const char* fgState = "AVeryLongStateResponseWhichIsLargerThanThirtyTwo";
    char fgStateBuffer[32] =
    { 0 };
    ::bosch::vrte::exm::StateClientResult result = stateClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);

    ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, fgState);

    WaitForResponses();
    //Response will be truncated, therefore this test fails.
    int strTest = strcmp(fgStateBuffer, fgState);
    ASSERT_NE(strTest, 0);
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Get and SetState calls with invalid inputs**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, InvalidInput)
{
    //nullptr on set state.
    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState(nullptr, "State1",
            notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.SetState("FG1", nullptr, notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    result = stateClient.GetState(nullptr, fgStateBuffer, sizeof(fgStateBuffer),
            notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState("FG1", nullptr, sizeof(fgStateBuffer),
            notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState("FG1", fgStateBuffer, 0, notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);

    result = stateClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, 0);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple set state requests in parallel to the job limit**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, MultipleSetStateRequests)
{
    //Send maximum allowed number of requests.
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = stateClient.SetState("FG1", "State1", notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }

    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);
    //Ack as many replies
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);
    }

    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple set state requests in parallel over job limit**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, TooManySetStateRequests)
{
    //Send maximum allowed number of requests.
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = stateClient.SetState("FG1", "State1", notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }
    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);
    //...and one more:
    result = stateClient.SetState("FG1", "State1", notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
    //Ack maximum number of replies.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);
    }
    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple get state requests in parallel up to the job limit**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, MultipleGetStateRequests)
{

    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    //Send maximum allowed number of requests.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = stateClient.GetState("FG1", fgStateBuffer,
                sizeof(fgStateBuffer), notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }

    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);
    //Ack as many replies
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, "State_1");
    }

    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple get state requests in parallel over the job limit**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, TooManyGetStateRequests)
{

    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    //Send maximum allowed number of requests.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = stateClient.GetState("FG1", fgStateBuffer,
                sizeof(fgStateBuffer), notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }
    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);
    //...and one more:
    result = stateClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
    //Ack maximum number of replies.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, "State_2");
    }
    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple blocking get state requests in parallel up to the job limit**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, MultipleBlockingGetStateRequests)
{
    const uint32_t overallTimeoutMs = 500;
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    //Send maximum allowed number of requests.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = stateClient.GetState("FG1", fgStateBuffer,
                sizeof(fgStateBuffer), notifier, overallTimeoutMs);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }

    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);
    //Ack as many replies
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, "State_1");
    }

    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke too many blocking get state requests in parallel**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, TooManyBlockingGetStateRequests)
{
    const uint32_t overallTimeoutMs = 500;
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    //Send maximum allowed number of requests.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = stateClient.GetState("FG1", fgStateBuffer,
                sizeof(fgStateBuffer), notifier, overallTimeoutMs);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }
    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);
    //...and one more:
    result = stateClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, overallTimeoutMs);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
    //Ack maximum number of replies.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, "State_2");
    }
    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple set state requests and check if responses are handled when they come in bulk**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, MultipleResponses)
{
    //Send maximum allowed number of requests.
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = stateClient.SetState("FG1", "State1", notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }

    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);

    //Ack as many replies, but in bulk
    uint32_t timeout = DEFAULT_READ_WAIT_MS;
    //Wait for messages
    StdReturnType rv = exmChannel.WaitForNewData(timeout);
    ASSERT_EQ(rv, StdReturnType::OK);
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        //Read request and generate response.
        FuncGroupMessage request;
        rv = exmChannel.ReadNextMessage(&request);
        ASSERT_EQ(rv, StdReturnType::OK);
        //Check message type
        ASSERT_EQ(request.GetMessageType(),
                FuncGroupMessage::MessageType::SET_STATE);
        SetStateRequestMsg setRequest(request);
        rv = setRequest.ParsePayload();
        ASSERT_EQ(rv, StdReturnType::OK);
        StateResponseMsg response(request.getTransactionId(),
                StateResponseMsg::MessageType::SET_STATE_RESPONSE, result,
                setRequest.content[0].funcGroup.getString(),
                setRequest.content[0].funcGroupState.getString());
        rv = exmChannel.SendMessage(&response);
        ASSERT_EQ(rv, StdReturnType::OK);
    }
    //Wait for responses on client side.
    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Mix get and set state requests**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, MixedRequests)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    //Mix get and set state requests:
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        if (count % 2 == 0)
        {
            result = stateClient.SetState("FG1", "State1", notifier);
        }
        else
        {
            result = stateClient.GetState("FG1", fgStateBuffer,
                    sizeof(fgStateBuffer), notifier);
        }

        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    }

    int nrOfSetStateCalls = fgclt::config::maxNrOfParallelJobs / 2
            + (fgclt::config::maxNrOfParallelJobs % 2 == 0 ? 0 : 1);
    int nrOfGetStateCalls = fgclt::config::maxNrOfParallelJobs / 2;
    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK, nrOfSetStateCalls);
    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK, nrOfGetStateCalls);

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        if (count % 2 == 0)
        {
            ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);
            ;
        }
        else
        {
            ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, "State_X");
        }
    }
    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test various error responses for get and set state requests**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, ErrorResponses)
{
    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::CANCELLED, 1);
    ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::CANCELLED, 0);
    WaitForResponses();
    WaitForShortTimeInterval();

    result = stateClient.SetState("FG2", "State2", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::FAILED, 1);
    ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::FAILED, 0);
    WaitForResponses();
    WaitForShortTimeInterval();

    result = stateClient.SetState("FG2", "State2", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, 1);
    ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, 0);
    WaitForResponses();
    WaitForShortTimeInterval();

    const char* fgState = "";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    result = stateClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::IN_TRANSITION, 1);
    ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::IN_TRANSITION, fgState);

    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that jobs are actually freed when error responses are received by repeating the requests**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, ManyErrorResponses)
{
    static constexpr uint32_t multiplicator = 2;
    for (uint32_t i = 0; i < multiplicator * fgclt::config::maxNrOfParallelJobs;
            i++)
    {
        ::bosch::vrte::exm::StateClientResult result = stateClient.SetState("FG1", "State1",
                notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
        ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::CANCELLED, 1);
        ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::CANCELLED, 0);
        WaitForResponses();

        result = stateClient.SetState("FG2", "State2", notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
        ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::FAILED, 1);
        ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::FAILED, 0);
        WaitForResponses();

        result = stateClient.SetState("FG2", "State2", notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
        ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, 1);
        ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, 0);
        WaitForResponses();

        const char* fgState = "";
        char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
        { 0 };
        result = stateClient.GetState("FG1", fgStateBuffer,
                sizeof(fgStateBuffer), notifier);
        ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

        ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::IN_TRANSITION, 1);
        ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::IN_TRANSITION, fgState);

        WaitForResponses();
        WaitForShortTimeInterval();
    }
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test wrong assignment of env vars: Random ints**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, RandomEnvVar)
{

    char buffer[20];
    int result = -1;
    ::bosch::vrte::exm::StateClientResult scResult = ::bosch::vrte::exm::StateClientResult::FAILED;

    //1. Assign some random numbers, but not the pipe fd's to env vars.
    //Unset current env vars
    result = unsetenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);
    result = unsetenv(utils::CLIENT_SEND_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);

    //Set new values.
    result = sprintf(buffer, "%d", 15);
    ASSERT_GT(result, 0);
    result = setenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, buffer, 0);
    ASSERT_EQ(result, 0);
    result = sprintf(buffer, "%d", 27);
    ASSERT_GT(result, 0);
    result = setenv(utils::CLIENT_SEND_PIPE_ENV_VAR, buffer, 0);

    scResult = localClient.SetState("FG1", "State1", notifier);
    ASSERT_NE(scResult, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test assignment of -1 to env vars**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, NegativeFDs)
{
    //Unset current env vars
    int result = unsetenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);
    result = unsetenv(utils::CLIENT_SEND_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);

    char buffer[20];
    //Assign some random numbers, but not the pipe fd's to env vars.
    result = sprintf(buffer, "%d", -1);
    ASSERT_GT(result, 0);
    result = setenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, buffer, 0);
    ASSERT_EQ(result, 0);
    result = sprintf(buffer, "%d", -1);
    ASSERT_GT(result, 0);
    result = setenv(utils::CLIENT_SEND_PIPE_ENV_VAR, buffer, 0);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    ::bosch::vrte::exm::StateClientResult scResult = localClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_NE(scResult, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test assignment a good read file descriptor, but a broken write descriptor**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, ReadOkWriteBroken)
{
    //Unset current env vars
    int result = unsetenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);
    result = unsetenv(utils::CLIENT_SEND_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);

    char buffer[20];
    //Assign some random numbers, but not the pipe fd's to env vars.
    result = sprintf(buffer, "%d", fds_1[0]);
    ASSERT_GT(result, 0);
    result = setenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, buffer, 0);
    ASSERT_EQ(result, 0);
    result = sprintf(buffer, "ERROR!");
    ASSERT_GT(result, 0);
    result = setenv(utils::CLIENT_SEND_PIPE_ENV_VAR, buffer, 0);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    ::bosch::vrte::exm::StateClientResult scResult = localClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_NE(scResult, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test assignment a good write file descriptor, but a broken read descriptor**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, WriteOkReadBroken)
{
    //Unset current env vars
    int result = unsetenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);
    result = unsetenv(utils::CLIENT_SEND_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);

    char buffer[20];
    //Assign some random numbers, but not the pipe fd's to env vars.
    result = sprintf(buffer, "Bla, bla.");
    ASSERT_GT(result, 0);
    result = setenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, buffer, 0);
    ASSERT_EQ(result, 0);
    result = sprintf(buffer, "%d", fds_2[1]);
    ASSERT_GT(result, 0);
    result = setenv(utils::CLIENT_SEND_PIPE_ENV_VAR, buffer, 0);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    ::bosch::vrte::exm::StateClientResult scResult = localClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_NE(scResult, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test assignment of nothing to env vars**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, NothingAsFd)
{
    //Assign nothing to env vars.
    //Unset current env vars
    int result = unsetenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);
    result = unsetenv(utils::CLIENT_SEND_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    ::bosch::vrte::exm::StateClientResult scResult = localClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier, 1000);
    ASSERT_NE(scResult, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test assignment of nothing to env vars. Try doing a call twice. Maybe someone messed up init check**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, NothingAsFdDoubleTry)
{
    //Assign nothing to env vars.
    //Unset current env vars
    int result = unsetenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);
    result = unsetenv(utils::CLIENT_SEND_PIPE_ENV_VAR);
    ASSERT_EQ(result, 0);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    ::bosch::vrte::exm::StateClientResult scResult = localClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier, 1000);
    ASSERT_NE(scResult, ::bosch::vrte::exm::StateClientResult::OK);

    scResult = localClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notifier,
            1000);
    ASSERT_NE(scResult, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Copy Construction and Copy assignment for state client**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, CopyCtorAndCopyAssignmentStateClient)
{
    bosch::vrte::exm::StateClient stateClient1, stateClient3;
    ASSERT_NO_FATAL_FAILURE(bosch::vrte::exm::StateClient stateClient2(stateClient1));
    ASSERT_NO_FATAL_FAILURE(stateClient3 = stateClient1);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState function**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, SetState)
{
    static constexpr uint8_t channels = utils::MAX_FUNC_GROUP_CHANNEL;
    ::bosch::vrte::exm::StateClient::TransitionRequests containers[channels];

    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState(*containers, notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    WaitForResponses();
    WaitForShortTimeInterval();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Set stateclient's state to "State1", then retrieve the execution error**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, GetExecutionError)
{
    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::CANCELLED, 1);
    ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::CANCELLED, 0);
    WaitForResponses();

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = { 0 };
    result = stateClient.GetExecutionError("FG1", fgStateBuffer, sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    WaitForResponses();
    WaitForShortTimeInterval();
}

//TODO: Add timeout tests once timeout server is ready (or mock it somehow).

}// namespace testing

}  // namespace exm
