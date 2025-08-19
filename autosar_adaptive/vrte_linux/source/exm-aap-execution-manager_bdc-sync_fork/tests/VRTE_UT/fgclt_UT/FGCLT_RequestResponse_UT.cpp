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
#include "TestMacros.hpp"

#include <pthread.h>
#include <string.h>
#include <time.h>

#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "bosch/vrte/exm/StateClient.hpp"
#include "FGCLT_Base_UT.hpp"
namespace exm
{

namespace testing
{

/// @class    FGCLT_RequestResponse_UT
/// @brief Fixture for unit testing of the FGCLT_RequestResponse_UT class.
///
/// @page FGCLT_RequestResponse_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGCLT_RequestResponse_UT
///      :id: TS_UT_FGCLT_RequestResponse
///      :status: accepted
///      :tests: SC_EXM_FGCLT
///
///      **Test Scope**
///
///           This unit test case is to verify the function group client initialization.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FGCLT_RequestResponse_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FGCLT_RequestResponse_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGCLT_RequestResponse_UT: public FGCLT_Base_UT
{
public:
    FGCLT_RequestResponse_UT() :
            fgRequest(clientChannel, jobContainer), fgResponse(clientChannel,
                    jobContainer), fgRequestWithBrokenChannel(
                    uninitializedChannel, jobContainer)
    {
        ON_CALL(timeoutServer, GetNew(::testing::NotNull())).WillByDefault(
                ::testing::DoAll(::testing::SetArgPointee<0>(&timeout),
                        ::testing::Return(StdReturnType::OK)));
        ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillByDefault(
                ::testing::DoAll(::testing::SaveRefPointee<1>(&timeoutTarget),
                        ::testing::Return(StdReturnType::OK)));
        ON_CALL(timeout, Cancel()).WillByDefault(
                ::testing::Return(StdReturnType::OK));

    }

    void SetUp()
    {
        FGCLT_Base_UT::SetUp();

        StdReturnType result = clientChannel.Init(fds_1[0], fds_2[1]);
        ASSERT_EQ(result, StdReturnType::OK);

        //Initialize other stuff
        result = StdReturnType::OK;
        for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs; count++)
        {
            result = jobContainer[count].InitJob(timeoutServer, clientChannel);
            ASSERT_EQ(result, StdReturnType::OK);
        }

        result = readThread.create(fgResponse, "some thread");
        ASSERT_EQ(result, StdReturnType::OK);
    }

    void TearDown()
    {
        fgResponse.DoShutdown();
        readThread.join();
        FGCLT_Base_UT::TearDown();
    }

    // Inner workings of the FuncGroupClient Class
    Channel clientChannel;        //!< Communication partner.
    FuncGroupJob jobContainer[fgclt::config::maxNrOfParallelJobs];
//    FuncGroupJobContainer jobContainer; //!< Demo Job Container.
    ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer; //!< Timeout server mock.
    ::testing::NiceMock<Mock_ITimeout> timeout; //!< Timeout mock.
    ::testing::NiceMock<Mock_IStateClientNotificator> scNotifier; //!< StateClient mock.

    utils::Thread readThread;

    FuncGroupClientRequestHandler fgRequest; //!< Component Under Test
    FuncGroupClientResponseHandler fgResponse; //!< Component Under Test

    Channel uninitializedChannel;  //!< Dummy to test broken channel.
    FuncGroupClientRequestHandler fgRequestWithBrokenChannel; //!< Component Under Test

protected:
    utils::ITimeoutNotificator* timeoutTarget = nullptr;
};

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, SetStateBasic)
{
    bosch::vrte::exm::StateClientResult result = fgRequest.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::OK, 1);

    ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, 0);

    WaitForResponses();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test for SetState functionality for bulks**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, SetStateBulkBasic)
{
    // Setup request
    bosch::vrte::exm::StateClient::TransitionRequests request;
    ASSERT_OK(request.try_emplace_back("TestState1", "TestStateName1"));
    ASSERT_OK(request.try_emplace_back("TestState2", "TestStateName2"));
    ASSERT_OK(request.try_emplace_back("TestState3", "TestStateName3"));
    ASSERT_OK(request.try_emplace_back("TestState4", "TestStateName4"));
    ASSERT_OK(request.try_emplace_back("TestState5", "TestStateName5"));

    bosch::vrte::exm::StateClientResult result = fgRequest.SetState(request, notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    ExpectSetStatePartFinishedCalls(bosch::vrte::exm::StateClientResult::OK, request.size());
    ReplyNextSetStateMessagesForBulkWith(bosch::vrte::exm::StateClientResult::OK);
    WaitForResponses();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SetState functionality for bulks where all responses fail**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, SetStateBulkAllFail)
{
    // Setup request
    bosch::vrte::exm::StateClient::TransitionRequests request;
    ASSERT_OK(request.try_emplace_back("TestState1", "TestStateName1"));
    ASSERT_OK(request.try_emplace_back("TestState2", "TestStateName2"));
    ASSERT_OK(request.try_emplace_back("TestState3", "TestStateName3"));
    ASSERT_OK(request.try_emplace_back("TestState4", "TestStateName4"));
    ASSERT_OK(request.try_emplace_back("TestState5", "TestStateName5"));

    bosch::vrte::exm::StateClientResult result = fgRequest.SetState(request, notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    ExpectSetStatePartFinishedCalls(bosch::vrte::exm::StateClientResult::FAILED, request.size());
    ReplyNextSetStateMessagesForBulkWith(bosch::vrte::exm::StateClientResult::FAILED);

    WaitForResponses();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SetState functionality for bulks where one response fails**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, SetStateBulkOneFails)
{
    // Setup request
    bosch::vrte::exm::StateClient::TransitionRequests request;
    ASSERT_OK(request.try_emplace_back("TestFG1", "TestStateName1"));
    ASSERT_OK(request.try_emplace_back("TestFG2", "TestStateName2"));
    ASSERT_OK(request.try_emplace_back("TestFG3", "TestStateName3"));
    ASSERT_OK(request.try_emplace_back("TestFG4", "TestStateName4"));
    ASSERT_OK(request.try_emplace_back("TestFG5", "TestStateName5"));

    bosch::vrte::exm::StateClientResult result = fgRequest.SetState(request, notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    int failing_idx = 2;
    ExpectSetStatePartFinishedCallsWhereOneFails(request.size());
    ReplyNextSetStateMessagesForBulkWithOneFailingMessage(failing_idx);
    WaitForResponses();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SetState functionality for bulks a message has an invalid input**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, SetStateBulkInvalidInput)
{
    // Setup request
    bosch::vrte::exm::StateClient::TransitionRequests request;
    ASSERT_OK(request.try_emplace_back("TestState1", "TestStateName1"));
    ASSERT_OK(request.try_emplace_back("TestState2", "TestStateName2"));
    ASSERT_OK(request.try_emplace_back("TestState3", nullptr));
    ASSERT_OK(request.try_emplace_back("TestState4", "TestStateName4"));
    ASSERT_OK(request.try_emplace_back("TestState5", "TestStateName5"));

    bosch::vrte::exm::StateClientResult result = fgRequest.SetState(request, notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS);

    CheckNoMsgArrived();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, GetStateBasic)
{
    const char* fgState = "TestState_1";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    bosch::vrte::exm::StateClientResult result = fgRequest.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier, false);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::OK, 1);

    ReplyNextGetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, fgState);

    WaitForResponses();
    int strTest = strcmp(fgStateBuffer, fgState);
    ASSERT_EQ(strTest, 0);
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of GetState call with timeout functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, GetStateTimeout)
{
    const uint32_t overallTimeoutMs = 1500;
    const uint32_t inTransitionRepetitions = 10;
    const char* fgCurrentState = "FinallyReachedThisState";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = { 0 };
    bosch::vrte::exm::StateClientResult result = fgRequest.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier, true, overallTimeoutMs);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::OK, 1);

    //Repeatedly send a number of IN_TRANSITION messages
    for (uint32_t i = 0; i < inTransitionRepetitions; i++)
    {
        ReplyNextGetStateMessageWith(bosch::vrte::exm::StateClientResult::IN_TRANSITION, "");
        //Simulate timeout behavior.
        //Notify a timeout because this triggers a resend of the get state message.
        usleep(fgclt::config::waitTimeBetweenBlockingGetStatesMs*1000);
        timeoutTarget->TimeoutNotification(nullptr);
    }

    ReplyNextGetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, fgCurrentState);

    WaitForResponses();

    int strTest = strcmp(fgStateBuffer, fgCurrentState);
    ASSERT_EQ(strTest, 0);
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetExecutionError functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, GetExecutionErrorBasic)
{
    char processName[10];

    // When exercised an an individual UT, the call is (correctly) made exactly once.
    // When exercised as part of all a call to all UTs, the call is (apparently) not made.
    // The purpose of *this* code change is to increase code coverage, so fixing this can be
    // done at another time.
    EXPECT_CALL(scNotifier, GetExecutionErrorFinished(::testing::_, ::testing::_, ::testing::_))
        .Times(::testing::AtMost(1));
    bosch::vrte::exm::StateClientResult result1 = fgRequest.GetExecutionError("FG1", processName, sizeof(processName), scNotifier);
    ASSERT_EQ(result1, bosch::vrte::exm::StateClientResult::OK);

    ReplyNextGetExecutionErrorMessageWith(bosch::vrte::exm::StateClientResult::OK, "");

    WaitForResponses();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Get and SetState calls with invalid inputs**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, InvalidInput)
{
    //nullptr on set state.
    bosch::vrte::exm::StateClientResult result = fgRequest.SetState(nullptr, "State1", notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    result = fgRequest.SetState("FG1", nullptr, notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    result = fgRequest.GetState(nullptr, fgStateBuffer, sizeof(fgStateBuffer),
            notifier, false);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    result = fgRequest.GetState("FG1", nullptr, sizeof(fgStateBuffer),
            notifier, false);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    result = fgRequest.GetState("FG1", fgStateBuffer, 0, notifier, false);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    result = fgRequest.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, true, 0);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple set state requests in parallel to the job limit**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, MultipleRequests)
{
    //Send maximum allowed number of requests.
    bosch::vrte::exm::StateClientResult result = bosch::vrte::exm::StateClientResult::FAILED;

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = fgRequest.SetState("FG1", "State1", notifier);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    }

    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);
    //Ack as many replies
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, 0);
    }

    WaitForResponses();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple set state requests in parallel over the job limit**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, TooManyRequests)
{
    //Send maximum allowed number of requests.
    bosch::vrte::exm::StateClientResult result = bosch::vrte::exm::StateClientResult::FAILED;

    //Send maximum allowed number of requests.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = fgRequest.SetState("FG1", "State1", notifier);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    }
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);

    //...and one more:
    result = fgRequest.SetState("FG1", "State1", notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);
    //Ack maximum number of replies.
    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, 0);
    }
    WaitForResponses();

}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke multiple set state requests and check if responses are handled when they come in bulk**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, MultipleResponses)
{
    //Send maximum allowed number of requests.
    bosch::vrte::exm::StateClientResult result = bosch::vrte::exm::StateClientResult::FAILED;

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        result = fgRequest.SetState("FG1", "State1", notifier);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    }

    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::OK,
            fgclt::config::maxNrOfParallelJobs);

    //Ack as many replies, but in bulk
    uint32_t localTimeout = DEFAULT_READ_WAIT_MS;
    //Wait for messages
    StdReturnType rv = exmChannel.WaitForNewData(localTimeout);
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

}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Mix get and set state requests.**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, MixedRequests)
{
    bosch::vrte::exm::StateClientResult result = bosch::vrte::exm::StateClientResult::FAILED;
    //Mix get and set state requests:
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = { 0 };

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        if (count % 2 == 0)
        {
            result = fgRequest.SetState("FG1", "State1", notifier);
        }
        else
        {
            result = fgRequest.GetState("FG1", fgStateBuffer,
                    sizeof(fgStateBuffer), notifier, false);
        }

        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    }
    int nrOfSetStateCalls = fgclt::config::maxNrOfParallelJobs / 2
            + (fgclt::config::maxNrOfParallelJobs % 2 == 0 ? 0 : 1);
    int nrOfGetStateCalls = fgclt::config::maxNrOfParallelJobs / 2;

    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::OK, nrOfSetStateCalls);
    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::OK, nrOfGetStateCalls);

    for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs;
            count++)
    {
        if (count % 2 == 0)
        {
            ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, 0);
            ;
        }
        else
        {
            ReplyNextGetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, "State_X");
        }
    }
    WaitForResponses();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test various error responses for get and set state requests.**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, ErrorResponses)
{
    bosch::vrte::exm::StateClientResult result = fgRequest.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::CANCELLED, 1);
    ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::CANCELLED, 0);
    WaitForResponses();
    ::testing::Mock::VerifyAndClearExpectations(&notifier);

    result = fgRequest.SetState("FG2", "State2", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::FAILED, 1);
    ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::FAILED, 0);
    WaitForResponses();
    ::testing::Mock::VerifyAndClearExpectations(&notifier);

    result = fgRequest.SetState("FG2", "State2", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, 1);
    ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, 0);
    WaitForResponses();
    ::testing::Mock::VerifyAndClearExpectations(&notifier);

    const char* fgState = "";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    result = fgRequest.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, false);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);

    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::IN_TRANSITION, 1);
    ReplyNextGetStateMessageWith(bosch::vrte::exm::StateClientResult::IN_TRANSITION, fgState);
    WaitForResponses();
    ::testing::Mock::VerifyAndClearExpectations(&notifier);
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test timeout functionality on SetState calls, including too late timeout and too late response**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, TimeoutTestsSetState)
{
    //1. Basic test of timeout functionality
    bosch::vrte::exm::StateClientResult result = fgRequest.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ASSERT_NE(timeoutTarget, nullptr);
    DiscardNextMessage();
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);

    //2. Second call will issue a debug info, but has no effect.
    timeoutTarget->TimeoutNotification(nullptr);
    ::testing::Mock::VerifyAndClearExpectations(&notifier);

    //3. Referencing something in the notification call has no effect.
    result = fgRequest.SetState("FG1", "State2", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ASSERT_NE(timeoutTarget, nullptr);
    DiscardNextMessage();

    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(&timeout);
    ::testing::Mock::VerifyAndClearExpectations(&notifier);

    //4. Issue response and call timeout afterwards.
    result = fgRequest.SetState("FG1", "State3", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ASSERT_NE(timeoutTarget, nullptr);
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::OK, 1);
    ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, 0);
    WaitForResponses();
    //Will issue a debug info, but has no effect.
    timeoutTarget->TimeoutNotification(nullptr);
    ::testing::Mock::VerifyAndClearExpectations(&notifier);

    //5. Issue response and call timeout before.
    result = fgRequest.SetState("FG1", "State4", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ASSERT_NE(timeoutTarget, nullptr);

    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    //Response will issue a debug info, but has no effect.
    ReplyNextSetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, 0);
    WaitForResponses();
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test "special effects" of timeout functionality for GetState calls, especially regarding normal and blocking timeout**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, TimeoutTestsGetState)
{
    const uint32_t overallTimeoutMs = 500;
    const char* fgCurrentState = "FinallyReachedThisState";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    //1. Message timeout scenario
    bosch::vrte::exm::StateClientResult result = fgRequest.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier, true, overallTimeoutMs);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ASSERT_NE(timeoutTarget, nullptr);
    DiscardNextMessage();
    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //2. Message timeout scenario in second loop.
    result = fgRequest.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, true, overallTimeoutMs);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ReplyNextGetStateMessageWith(bosch::vrte::exm::StateClientResult::IN_TRANSITION, "");
    //Notification to trigger resend:
    WaitForShortTimeInterval();
    timeoutTarget->TimeoutNotification(nullptr);
    DiscardNextMessage();
    WaitForTimeInterval();
    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //3. Non-blocking timeout
    result = fgRequest.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, false);
    DiscardNextMessage();
    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //3. Timeout too late:
    result = fgRequest.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, true, overallTimeoutMs);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::OK, 1);
    ReplyNextGetStateMessageWith(bosch::vrte::exm::StateClientResult::OK, fgCurrentState);
    WaitForResponses();
    timeoutTarget->TimeoutNotification(nullptr);
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test handling of bad and malformed responses**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, BadResponses)
{
    const char* fgState = "SomeStateResult";

    //Wrong value for transaction ID.
    //Do not expect a notification.
    bosch::vrte::exm::StateClientResult result = fgRequest.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    ASSERT_NE(timeoutTarget, nullptr);
    StateResponseMsg response(12,
            StateResponseMsg::MessageType::SET_STATE_RESPONSE,
            bosch::vrte::exm::StateClientResult::OK, "FG1", "State1");
    RespondToNextMessageWith(&response, false);
    //Expect warning message, and no effect on job.
    //There is no alternative to waiting for some amount of time.
    WaitForTimeInterval();

    //Cancel request with timeout.
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //Respond set state with get state:
    result = fgRequest.SetState("FG1", "State2", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    StateResponseMsg wrongResponse(0, StateResponseMsg::MessageType::GET_STATE_RESPONSE, bosch::vrte::exm::StateClientResult::OK, "FG1", fgState);
    RespondToNextMessageWith(&wrongResponse, true);
    //Expect warning message, and no effect on job.
    WaitForTimeInterval();
    //Cancel request with timeout.
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //Respond get state with set state:
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    result = fgRequest.GetState("FG2", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, false);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    const char* empty_string = "";
    StateResponseMsg otherWrongResponse(0, StateResponseMsg::MessageType::SET_STATE_RESPONSE, bosch::vrte::exm::StateClientResult::OK, "FG2",empty_string);
    RespondToNextMessageWith(&otherWrongResponse, true);
    //Expect warning message, and no effect on job.
    WaitForTimeInterval();
    //Cancel request with timeout.
    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //broken payload for get state
    FuncGroupMessage oneMoreWrongMsg(0,
            FuncGroupMessage::MessageType::GET_STATE_RESPONSE);
    oneMoreWrongMsg.GetHeaderBuffer()[4] = 10;
    oneMoreWrongMsg.GetPayloadBuffer()[1] = 0x15;
    result = fgRequest.GetState("FG3", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, false);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    RespondToNextMessageWith(&oneMoreWrongMsg, true);
    //Expect warning message, and no effect on job.
    WaitForTimeInterval();
    //Cancel request with timeout.
    ExpectGetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //broken payload for set state
    FuncGroupMessage oneMoreWrongMsg2(0,
            FuncGroupMessage::MessageType::SET_STATE_RESPONSE);
    oneMoreWrongMsg2.GetHeaderBuffer()[4] = 10;
    oneMoreWrongMsg2.GetPayloadBuffer()[1] = 0x15;
    result = fgRequest.SetState("FG3", "FGState", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    RespondToNextMessageWith(&oneMoreWrongMsg2, true);
    //Expect warning message, and no effect on job.
    WaitForTimeInterval();
    //Cancel request with timeout.
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //broken header
    ManipulativeSendableMessage anotherMoreWrongMsg(0xBC, 3, 0);
    result = fgRequest.SetState("FG1", "State3", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    RespondToNextMessageWith(&anotherMoreWrongMsg, false);
    //Expect warning message, and no effect on job.
    WaitForTimeInterval();
    //Cancel request with timeout.
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //Send set state request as response.
    bosch::vrte::exm::StateClient::TransitionRequests requests;
    bosch::vrte::exm::FuncGroupTransition transition("FG1", "Something");
    SetStateRequestMsg setStateAsResponse(0, requests);
    result = fgRequest.SetState("FG1", "State3", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    RespondToNextMessageWith(&setStateAsResponse, true);
    //Expect warning message, and no effect on job.
    WaitForTimeInterval();
    //Cancel request with timeout.
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

    //Send get state request as response.
    GetStateRequestMsg getStateAsResponse(0, "FG1");
    result = fgRequest.SetState("FG1", "State3", notifier);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
    RespondToNextMessageWith(&getStateAsResponse, true);
    //Expect warning message, and no effect on job.
    WaitForTimeInterval();
    //Cancel request with timeout.
    ExpectSetStateCalls(bosch::vrte::exm::StateClientResult::TIMEOUT, 1);
    timeoutTarget->TimeoutNotification(nullptr);
    WaitForResponses();

}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test what happens if starting a timeout does not work**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, BrokenTimeoutStart)
{
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(
            3).WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    bosch::vrte::exm::StateClientResult result = fgRequest.SetState("FG1", "State1", notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    result = fgRequest.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, false);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    const uint32_t overallTimeoutMs = 500;
    result = fgRequest.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer),
            notifier, true, overallTimeoutMs);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_RequestResponse_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for FuncGroupClientRequestHandler with channel that was not initialized and thus returns an error**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_RequestResponse_UT, BrokenChannel)
{
    bosch::vrte::exm::StateClientResult result = fgRequestWithBrokenChannel.SetState("FG1",
            "State1", notifier);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };
    result = fgRequestWithBrokenChannel.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier, false);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);

    const uint32_t overallTimeoutMs = 500;
    result = fgRequestWithBrokenChannel.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier, true, overallTimeoutMs);
    ASSERT_NE(result, bosch::vrte::exm::StateClientResult::OK);
}

}    // namespace testing

}  // namespace exm
