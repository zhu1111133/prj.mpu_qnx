//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      FGCLT_Test_Base.hpp
 *  \brief
 *  \copyright Robert Bosch GmbH  2018
 *  \author    baetz
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
#ifndef QNX_EXM_TEST_COMPONENT_FGCLT_TEST_BASE_HPP_
#define QNX_EXM_TEST_COMPONENT_FGCLT_TEST_BASE_HPP_

#include "gtest/gtest.h"

#include <pthread.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#include "utils/Channel.hpp"
#include "utils/PrimaryConfig.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"

#include "fgchnl/FuncGroupMessages.hpp"
#include "bosch/vrte/exm/StateClient.hpp"
#include "fgclt/FuncGroupClient.hpp"
#include "fgclt/FuncGroupClientConfig.hpp"
#include "log/Debug.hpp"

#include "gmock_extra_action.hpp"
#include "ExpectationsWrapper.hpp"
#include "ManipulativeSendableMessage.hpp"

namespace exm
{

namespace testing
{

// Test notificator to test the special case where SetState or GetState calls are called during callbacks
class TestCallback_StateClientNotificator : public ::bosch::vrte::exm::IStateClientNotificator
{
public:

    TestCallback_StateClientNotificator(::bosch::vrte::exm::StateClient& _stateClient, ExpectationsWrapper& _expectationWaiter, ::testing::NiceMock<Mock_IStateClientNotificator>& _notifier):
        notifier(_notifier),
        expectationWaiter(_expectationWaiter),
        stateClient(_stateClient)
    {}

    void SetStatePartFinished(::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState){
        (void)result;
        (void)funcGroup;
        (void)funcGroupState;
        stateClient.SetState("FG1", "State1", notifier);
        expectationWaiter.SignalOneCall();
    }

    void SetStateFinished(::bosch::vrte::exm::StateClientResult result, uint32_t nrOfFailedTransitions) {
        (void)result;
        (void)nrOfFailedTransitions;
        stateClient.SetState("FG1", "State1", notifier);
        expectationWaiter.SignalOneCall();
    }

    void GetStateFinished(::bosch::vrte::exm::StateClientResult result, const char* funcGroupState, uint32_t funcGroupStateSize){
        (void)result;
        (void)funcGroupState;
        (void)funcGroupStateSize;

        char fgStateBuffer[255] = { 0 };
        stateClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notifier);

        expectationWaiter.SignalOneCall();
    }

private:

    ::testing::NiceMock<Mock_IStateClientNotificator>& notifier;
    ExpectationsWrapper& expectationWaiter;
    ::bosch::vrte::exm::StateClient& stateClient;
};

class FGCLT_Base_UT: public ::testing::Test
{
public:
    FGCLT_Base_UT()
    {
    }

    virtual ~FGCLT_Base_UT()
    {
    }

    virtual void SetUp()
    {
        //Create pipes
        uint8_t buffer[PIPE_BUF];
        int rv = -1;
        ssize_t readRv = -1;
        if (fds_1[0] < 0 || fds_1[1] < 0)
        {
            rv = pipe(fds_1);
            ASSERT_EQ(rv, 0);

            DEBUG_INFO_F("Created pipe: Read/Write: %d / %d", fds_1[0], fds_1[1]);
        }
        else
        {
            //Be careful and clear read descriptors before test, they are static.
            readRv = read(fds_1[0], buffer, sizeof(buffer));
            if ((-1 == readRv) && (EWOULDBLOCK == errno))
            {
                readRv = 0;
            }
            ASSERT_GE(readRv, 0);
        }
        if (fds_2[0] < 0 || fds_2[1] < 0)
        {
            rv = pipe(fds_2);
            ASSERT_EQ(rv, 0);

            DEBUG_INFO_F("Created pipe: Read/Write: %d / %d", fds_2[0], fds_2[1]);
        }
        else
        {
            //Be careful and clear read descriptors before test, they are static.
            readRv = read(fds_2[0], buffer, sizeof(buffer));
            if ((-1 == readRv) && (EWOULDBLOCK == errno))
            {
                readRv = 0;
            }
            ASSERT_GE(readRv, 0);
        }
        //Set pipes on dummy exm side
        StdReturnType result = exmChannel.Init(fds_2[0], fds_1[1]);
        ASSERT_EQ(result, StdReturnType::OK);

        //Necessary to set up client end, depending on tests.
    }

    virtual void TearDown()
    {
        //FDs will never be closed, as FGClient is static and will remain initialized (also in real use case).
        //Always clear read descriptors after test.
        uint8_t buffer[PIPE_BUF];
        ssize_t readRv;
        if(-1 != fds_1[0])
        {
            readRv = 0;
            readRv = read(fds_1[0], buffer, sizeof(buffer));
            if ((-1 == readRv) && (EWOULDBLOCK == errno))
            {
                readRv = 0;
            }
            ASSERT_GE(readRv, 0);
        }
        if(-1 != fds_1[0])
        {
            readRv = 0;
            readRv = read(fds_2[0], buffer, sizeof(buffer));
            if ((-1 == readRv) && (EWOULDBLOCK == errno))
            {
                readRv = 0;
            }
            ASSERT_GE(readRv, 0);
        }
    }

    Channel exmChannel;        //!< Communication partner.

    ::testing::NiceMock<Mock_IStateClientNotificator> notifier;

    ExpectationsWrapper expectationWaiter;



    static constexpr const uint64_t LONG_BREAK_NS = 50000000;
    static constexpr const uint64_t SHORT_BREAK_NS = 3000000;

    static constexpr const uint32_t DEFAULT_READ_WAIT_MS = 200;
protected:
    /// \brief File descriptor to set up pipe for communication.
    static int fds_1[2];
    /// \brief File descriptor to set up pipe for communication.
    static int fds_2[2];

    void ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult result,
            uint32_t contentNr)
    {
        uint32_t timeout = DEFAULT_READ_WAIT_MS;
        //Wait for next message
        StdReturnType rv = exmChannel.WaitForNewData(timeout);
        ASSERT_EQ(rv, StdReturnType::OK);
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
                setRequest.content[contentNr].funcGroup.getString(),
                setRequest.content[contentNr].funcGroupState.getString());
        rv = exmChannel.SendMessage(&response);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    void ReplyNextSetStateMessagesForBulkWith(::bosch::vrte::exm::StateClientResult result)
    {
        uint32_t timeout = DEFAULT_READ_WAIT_MS;
        //Wait for next message
        StdReturnType rv = exmChannel.WaitForNewData(timeout);
        ASSERT_EQ(rv, StdReturnType::OK);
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

        for(auto &req : setRequest.content)
        {
            StateResponseMsg response(setRequest.getTransactionId(),
                    StateResponseMsg::MessageType::SET_STATE_RESPONSE, result,
                    req.funcGroup.getString(),
                    req.funcGroupState.getString());
            rv = exmChannel.SendMessage(&response);
            ASSERT_EQ(rv, StdReturnType::OK);
        }
    }

    void CheckNoMsgArrived()
    {
        uint32_t timeout = DEFAULT_READ_WAIT_MS;
        //Wait for next message
        StdReturnType rv = exmChannel.WaitForNewData(timeout);
        ASSERT_EQ(rv, StdReturnType::TIMEOUT);
    }

    void ReplyNextSetStateMessagesForBulkWithOneFailingMessage(int idxOfFailingMsg)
    {
        uint32_t timeout = DEFAULT_READ_WAIT_MS;
        //Wait for next message
        StdReturnType rv = exmChannel.WaitForNewData(timeout);
        ASSERT_EQ(rv, StdReturnType::OK);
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

        int i = 0;
        for(auto &req : setRequest.content)
        {
            if(i == idxOfFailingMsg)
            {
                StateResponseMsg response(setRequest.getTransactionId(),
                                    StateResponseMsg::MessageType::SET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::FAILED,
                                    req.funcGroup.getString(),
                                    req.funcGroupState.getString());
                rv = exmChannel.SendMessage(&response);
            }
            else
            {
                StateResponseMsg response(setRequest.getTransactionId(),
                                    StateResponseMsg::MessageType::SET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK,
                                    req.funcGroup.getString(),
                                    req.funcGroupState.getString());
                rv = exmChannel.SendMessage(&response);
            }
            ASSERT_EQ(rv, StdReturnType::OK);
            i++;
        }
    }

    void ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState)
    {
        uint32_t timeout = DEFAULT_READ_WAIT_MS;
        //Wait for next message
        StdReturnType rv = exmChannel.WaitForNewData(timeout);
        ASSERT_EQ(rv, StdReturnType::OK);

        //Read request and generate response.
        FuncGroupMessage request;
        rv = exmChannel.ReadNextMessage(&request);
        ASSERT_EQ(rv, StdReturnType::OK);
        //Check message type
        ASSERT_EQ(request.GetMessageType(),
                FuncGroupMessage::MessageType::GET_STATE);
        GetStateRequestMsg detailedRequest(request);

        rv = detailedRequest.ParsePayload();
        ASSERT_EQ(rv, StdReturnType::OK);

        StateResponseMsg response(request.getTransactionId(),
                StateResponseMsg::MessageType::GET_STATE_RESPONSE, result,
                detailedRequest.funcGroup.getString(), funcGroupState);
        rv = exmChannel.SendMessage(&response);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    void ReplyNextGetExecutionErrorMessageWith(::bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState)
    {
        uint32_t timeout = DEFAULT_READ_WAIT_MS;
        //Wait for next message
        StdReturnType rv = exmChannel.WaitForNewData(timeout);
        ASSERT_EQ(rv, StdReturnType::OK);
        //Read request and generate response.
        FuncGroupMessage request;
        rv = exmChannel.ReadNextMessage(&request);
        ASSERT_EQ(rv, StdReturnType::OK);
        //Check message type
        ASSERT_EQ(request.GetMessageType(),
                FuncGroupMessage::MessageType::GET_EXECUTION_ERROR);
        GetExecutionErrorRequestMsg geeRequest(request);
        rv = geeRequest.ParsePayload();
        ASSERT_EQ(rv, StdReturnType::OK);
        StateResponseMsg response(request.getTransactionId(),
                StateResponseMsg::MessageType::GET_EXECUTION_ERROR_RESPONSE, result,
                geeRequest.funcGroup.getString(),
                funcGroupState);
        rv = exmChannel.SendMessage(&response);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    void RespondToNextMessageWith(IChannelMessage* msg, bool setTransactionId)
    {
        uint32_t timeout = DEFAULT_READ_WAIT_MS;
        //Wait for next message
        StdReturnType rv = exmChannel.WaitForNewData(timeout);
        ASSERT_EQ(rv, StdReturnType::OK);
        //Read request and generate response.
        FuncGroupMessage request;
        rv = exmChannel.ReadNextMessage(&request);
        ASSERT_EQ(rv, StdReturnType::OK);

        if (setTransactionId)
        {
            //Hack to set correct transaction ID without adding a setTransactionId method to FuncGroupMessage
            rv = msg->PrepareMessage();
            ASSERT_EQ(rv, StdReturnType::OK);
            msg->GetHeaderBuffer()[1] = request.getTransactionId();
            rv = msg->ParseHeader();
            ASSERT_EQ(rv, StdReturnType::OK);
        }
        rv = exmChannel.SendMessage(msg);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    void DiscardNextMessage()
    {
        uint32_t timeout = DEFAULT_READ_WAIT_MS;
        //Wait for next message
        StdReturnType rv = exmChannel.WaitForNewData(timeout);
        ASSERT_EQ(rv, StdReturnType::OK);
        //Read request and generate response.
        FuncGroupMessage request;
        rv = exmChannel.ReadNextMessage(&request);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    void WaitForResponses()
    {
        expectationWaiter.StartWaiting(60000);
    }

    void WaitForTimeInterval()
    {
        timespec sleepTime
        { 0, LONG_BREAK_NS };
        clock_nanosleep(CLOCK_MONOTONIC, 0, &sleepTime, nullptr);
    }

    void WaitForShortTimeInterval()
    {
        timespec sleepTime
        { 0, SHORT_BREAK_NS };
        clock_nanosleep(CLOCK_MONOTONIC, 0, &sleepTime, nullptr);
    }

    void ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult expectedResult, int nrOfCalls)
    {
        expectationWaiter.IncrementExpectationsBy(nrOfCalls);
        ::bosch::vrte::exm::StateClientResult finalResult = ::bosch::vrte::exm::StateClientResult::FAILED;
        switch (expectedResult) {
        case ::bosch::vrte::exm::StateClientResult::OK:
            finalResult = ::bosch::vrte::exm::StateClientResult::OK;
            break;
        case ::bosch::vrte::exm::StateClientResult::TIMEOUT:
            finalResult = ::bosch::vrte::exm::StateClientResult::TIMEOUT;
            break;
        default:
            break;
        }
        EXPECT_CALL(notifier, SetStateFinished(finalResult, ::testing::_)).Times(nrOfCalls).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&expectationWaiter,
                        &ExpectationsWrapper::SignalOneCall));
    }

    void ExpectCorrectSetStatePartFinishedCalls(int nrOfCalls, const char* funcGroup, const char* funcGroupState)
    {
        expectationWaiter.IncrementExpectationsBy(nrOfCalls);
        EXPECT_CALL(notifier, SetStatePartFinished(::testing::_, ::testing::StrEq(funcGroup), ::testing::StrEq(funcGroupState))).Times(nrOfCalls).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&expectationWaiter,
                        &ExpectationsWrapper::SignalOneCall));
    }

    void ExpectSetStatePartFinishedCalls(::bosch::vrte::exm::StateClientResult expectedResult, int nrOfCalls)
    {
        expectationWaiter.IncrementExpectationsBy(nrOfCalls + 1); // wait for SetStatePartFinished & SetStateFinished

        ::bosch::vrte::exm::StateClientResult finalResult = ::bosch::vrte::exm::StateClientResult::FAILED;
        switch (expectedResult) {
        case ::bosch::vrte::exm::StateClientResult::OK:
            finalResult = ::bosch::vrte::exm::StateClientResult::OK;
            break;
        case ::bosch::vrte::exm::StateClientResult::TIMEOUT:
            finalResult = ::bosch::vrte::exm::StateClientResult::TIMEOUT;
            break;
        default:
            break;
        }

        EXPECT_CALL(notifier, SetStatePartFinished(finalResult, ::testing::_, ::testing::_)).Times(nrOfCalls)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter,
                        &ExpectationsWrapper::SignalOneCall));

        EXPECT_CALL(notifier, SetStateFinished(finalResult, ::testing::_)).Times(1)
                                .WillOnce(::testing::InvokeWithoutArgs(&expectationWaiter,
                                        &ExpectationsWrapper::SignalOneCall));
    }

    void ExpectSetStatePartFinishedCallsWhereOneFails(int nrOfCalls)
    {
        expectationWaiter.IncrementExpectationsBy(nrOfCalls + 1); // wait for SetStatePartFinished & SetStateFinished

        ::bosch::vrte::exm::StateClientResult failResult = ::bosch::vrte::exm::StateClientResult::FAILED;
        ::bosch::vrte::exm::StateClientResult finalResult = ::bosch::vrte::exm::StateClientResult::OK;

        EXPECT_CALL(notifier, SetStatePartFinished(finalResult, ::testing::_, ::testing::_)).Times(nrOfCalls-1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter,
                        &ExpectationsWrapper::SignalOneCall));
        EXPECT_CALL(notifier, SetStatePartFinished(failResult, ::testing::_, ::testing::_)).Times(1)
                        .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter,
                                &ExpectationsWrapper::SignalOneCall));

        EXPECT_CALL(notifier, SetStateFinished(failResult, ::testing::_)).Times(1)
                                .WillOnce(::testing::InvokeWithoutArgs(&expectationWaiter,
                                        &ExpectationsWrapper::SignalOneCall));
    }

    void ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult expectedResult, int nrOfCalls)
    {
        expectationWaiter.IncrementExpectationsBy(nrOfCalls);
        EXPECT_CALL(notifier, GetStateFinished(expectedResult,::testing::NotNull(),
                        ::testing::Le(utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME) )).Times(
                nrOfCalls).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&expectationWaiter,
                        &ExpectationsWrapper::SignalOneCall));
    }
};

}    // namespace testing

}  // namespace exm

#endif // QNX_EXM_TEST_COMPONENT_FGCLT_TEST_BASE_HPP_
