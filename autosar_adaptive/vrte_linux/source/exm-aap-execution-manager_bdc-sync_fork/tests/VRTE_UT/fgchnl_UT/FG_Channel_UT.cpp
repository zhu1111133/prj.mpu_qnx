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

#include <memory>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

#include "utils/Channel.hpp"
#include "gtest/gtest.h"
#include "fgchnl/FuncGroupMessages.hpp"
#include "bosch/vrte/exm/StateClient.hpp"

namespace exm
{

namespace testing
{

/// @class FG_Channel_UT
/// @brief Fixture for Functional Group Channel unit testing
///
/// @page FG_Channel_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FG_Channel_UT
///      :id: TS_UT_FG_Channel
///      :status: accepted
///      :tests:
///         SC_EXM_FGCHNL
///
///      **Test Scope**
///
///          This test is focusing on Functional Group Channel.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FG_Channel_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FG_Channel_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FG_Channel_UT: public ::testing::Test
{
public:
    FG_Channel_UT() :
            client(), controller()
    {

    }
    virtual ~FG_Channel_UT()
    {

    }
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        int32_t rv;

        //All descriptors are nonblocking.
        rv = pipe(fds_1);
        ASSERT_EQ(rv, 0);
        rv = fcntl(fds_1[0], F_SETFL, fcntl(fds_1[0], F_GETFL) | O_NONBLOCK);
        ASSERT_EQ(rv, 0);
        rv = fcntl(fds_1[1], F_SETFL, fcntl(fds_1[1], F_GETFL) | O_NONBLOCK);
        ASSERT_EQ(rv, 0);
        rv = pipe(fds_2);
        ASSERT_EQ(rv, 0);
        rv = fcntl(fds_2[0], F_SETFL, fcntl(fds_2[0], F_GETFL) | O_NONBLOCK);
        ASSERT_EQ(rv, 0);
        rv = fcntl(fds_2[1], F_SETFL, fcntl(fds_2[1], F_GETFL) | O_NONBLOCK);
        ASSERT_EQ(rv, 0);

        StdReturnType result = client.Init(fds_1[0], fds_2[1]);
        ASSERT_EQ(result, StdReturnType::OK);
        result = controller.Init(fds_2[0], fds_1[1]);
        ASSERT_EQ(result, StdReturnType::OK);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
        int32_t rv = -1;
        rv = close(fds_1[0]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_1[1]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_2[0]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_2[1]);
        EXPECT_EQ(rv, 0);
    }

    /// \brief Component Under Test 1
    Channel client;
    /// \brief Component Under Test 2
    Channel controller;

    class ManipulativeMessage: public FuncGroupMessage
    {
    public:
        ManipulativeMessage(uint8_t wrongProtocolId, uint8_t badMessageType,
                uint16_t wrongPayloadSize) :
                FuncGroupMessage()
        {
            header.protocolId = wrongProtocolId;
            header.messageType = static_cast<MessageType>(badMessageType);
            header.payloadSize = wrongPayloadSize;
        }

        static constexpr uint32_t CORRECT_SIZE = MAX_MESSAGE_SIZE;
        static constexpr uint32_t HEADER_SIZE = FuncGroupMessageHeader::HEADER_SERIAL_SIZE;

    };
protected:
    /// \brief File descriptor to set up pipe for communication.
    int fds_1[2];
    /// \brief File descriptor to set up pipe for communication.
    int fds_2[2];

    void CompareMessages(FuncGroupMessage& message1, FuncGroupMessage& message2)
    {
        ASSERT_EQ(message1.GetMessageSize(), message2.GetMessageSize());
        int cmpResult = memcmp(message1.GetMessage(), message2.GetMessage(),
                message1.GetMessageSize());
        ASSERT_EQ(cmpResult, 0);

        ASSERT_EQ(message1.getTransactionId(), message2.getTransactionId());
        ASSERT_EQ(message1.GetMessageType(), message2.GetMessageType());
    }

    void SendReceiveAndCompare(FuncGroupMessage& messageToSend,
            FuncGroupMessage* receivedMessage)
    {
        StdReturnType result = client.SendMessage(&messageToSend);
        ASSERT_EQ(result, StdReturnType::OK);

        result = controller.ReadNextMessage(receivedMessage);
        ASSERT_EQ(result, StdReturnType::OK);

        //Sent and received message are identical.
        CompareMessages(messageToSend, *receivedMessage);
    }

};

/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic sending and receiving of SetState messages through Channel**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, SetStateRequestMessage)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    const char* funcGroup = "TestGroup_1";
    uint32_t funcGroupLength = strlen(funcGroup);
    const char* funcGroupState = "TestState_1";
    uint32_t funcGroupStateLength = strlen(funcGroupState);
    ::bosch::vrte::exm::FuncGroupTransition trans1(funcGroup, funcGroupState);
    ::bosch::vrte::exm::StateClient::TransitionRequests requests;
    ASSERT_TRUE(requests.Push_back(trans1));
    SetStateRequestMsg originalMsg(1, requests);
    FuncGroupMessage receivedMsg;
    SendReceiveAndCompare(originalMsg, &receivedMsg);

    //Convert to specific message
    SetStateRequestMsg convertedReceivedMsg(receivedMsg);
    result = convertedReceivedMsg.ParsePayload();
    ASSERT_EQ(result, StdReturnType::OK);

    //Should basically be identical to original message...
    CompareMessages(receivedMsg, convertedReceivedMsg);

    //...but we can also do an end-to-end content check.
    ASSERT_EQ(convertedReceivedMsg.content.size(), originalMsg.content.size());
    for (uint32_t i = 0; i < convertedReceivedMsg.content.size(); i++) {
        ASSERT_EQ(convertedReceivedMsg.content[i].funcGroup.getLength(), originalMsg.content[i].funcGroup.getLength());
        ASSERT_STREQ(convertedReceivedMsg.content[i].funcGroup.getString(), originalMsg.content[i].funcGroup.getString());
        ASSERT_EQ(convertedReceivedMsg.content[i].funcGroupState.getLength(), originalMsg.content[i].funcGroupState.getLength());
        ASSERT_STREQ(convertedReceivedMsg.content[i].funcGroupState.getString(), originalMsg.content[i].funcGroupState.getString());
    }
    //And we can check with the original input:
    ASSERT_STREQ(convertedReceivedMsg.content[0].funcGroup.getString(), funcGroup);
    ASSERT_EQ(convertedReceivedMsg.content[0].funcGroup.getLength(), funcGroupLength);
    ASSERT_STREQ(convertedReceivedMsg.content[0].funcGroupState.getString(), funcGroupState);
    ASSERT_EQ(convertedReceivedMsg.content[0].funcGroupState.getLength(), funcGroupStateLength);
}

/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic sending and receiving of Bulk SetState messages through Channel**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, SetStateRequestMessageBulk)
{

    int rv = -1;

    char buffer[::bosch::vrte::exm::StateClient::maxTransitionsPerRequest][32] = {0};
    char state_buffer[::bosch::vrte::exm::StateClient::maxTransitionsPerRequest][32] = {0};

    for (uint32_t i = 0; i < ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest; i++)
    {
        rv = sprintf(buffer[i], "FuncGroup_%d\n", i);
        ASSERT_GT(rv, 0);
        rv = sprintf(state_buffer[i], "FuncGroupState_%d\n", i);
    }



    // Outer loop. At least one message shall be in request
    for (uint32_t j = 1; j < ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest; j++)
    {
        // Fill test message
        ::bosch::vrte::exm::StateClient::TransitionRequests container;

        for(uint32_t i = 0; i < j; i++)
        {
            ::bosch::vrte::exm::FuncGroupTransition transition(buffer[i], state_buffer[i]);
            ASSERT_TRUE(container.Push_back(transition));
        }

        SetStateRequestMsg request(1, container);
        FuncGroupMessage receivedMsg;
        SendReceiveAndCompare(request, &receivedMsg);

        //Convert to specific message
        StdReturnType result = StdReturnType::GENERAL_ERROR;
        SetStateRequestMsg convertedReceivedMsg(receivedMsg);
        result = convertedReceivedMsg.ParsePayload();
        ASSERT_EQ(result, StdReturnType::OK);

        //Should basically be identical to original message...
        CompareMessages(receivedMsg, convertedReceivedMsg);

        //...but we can also do an end-to-end content check.
        ASSERT_EQ(convertedReceivedMsg.content.size(), request.content.size());
        for (uint32_t i = 0; i < convertedReceivedMsg.content.size(); i++) {
            ASSERT_EQ(convertedReceivedMsg.content[i].funcGroup.getLength(), request.content[i].funcGroup.getLength());
            ASSERT_STREQ(convertedReceivedMsg.content[i].funcGroup.getString(), request.content[i].funcGroup.getString());
            ASSERT_EQ(convertedReceivedMsg.content[i].funcGroupState.getLength(), request.content[i].funcGroupState.getLength());
            ASSERT_STREQ(convertedReceivedMsg.content[i].funcGroupState.getString(), request.content[i].funcGroupState.getString());
        }

        //And we can check with the original input:
        for(uint32_t i = 0; i < convertedReceivedMsg.content.size(); i++)
        {
            ASSERT_STREQ(convertedReceivedMsg.content[i].funcGroup.getString(), buffer[i]);
            ASSERT_EQ(convertedReceivedMsg.content[i].funcGroup.getLength(), strlen(buffer[i]));
            ASSERT_STREQ(convertedReceivedMsg.content[i].funcGroupState.getString(), state_buffer[i]);
            ASSERT_EQ(convertedReceivedMsg.content[i].funcGroupState.getLength(), strlen(state_buffer[i]));
        }

    }

}

/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic sending and receiving of SetStateResponse messages through Channel**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, SetStateResponseMessage)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    StateResponseMsg originalMsg(2, StateResponseMsg::MessageType::SET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::CANCELLED, "FG1", "");
    FuncGroupMessage receivedMsg;
    SendReceiveAndCompare(originalMsg, &receivedMsg);

    //Convert to specific message
    StateResponseMsg convertedReceivedMsg(receivedMsg);
    result = convertedReceivedMsg.ParsePayload();
    ASSERT_EQ(result, StdReturnType::OK);

    //Should basically be identical to original message...
    CompareMessages(receivedMsg, convertedReceivedMsg);

    //...but we can also do an end-to-end content check.
    ASSERT_EQ(convertedReceivedMsg.stateResult, ::bosch::vrte::exm::StateClientResult::CANCELLED);
}

/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic sending and receiving of GetState messages through Channel**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, GetStateRequestMessage)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    int cmpResult = -1;
    const char* funcGroup = "ALongerTestGroup_2";
    uint32_t funcGroupLength = strlen(funcGroup);

    GetStateRequestMsg originalMsg(26, funcGroup);
    FuncGroupMessage receivedMsg;
    SendReceiveAndCompare(originalMsg, &receivedMsg);

    //Convert to specific message
    GetStateRequestMsg convertedReceivedMsg(receivedMsg);
    result = convertedReceivedMsg.ParsePayload();
    ASSERT_EQ(result, StdReturnType::OK);

    //Should basically be identical to original message...
    CompareMessages(receivedMsg, convertedReceivedMsg);

    //...but we can also do an end-to-end content check.
    ASSERT_EQ(convertedReceivedMsg.funcGroup.getLength(), funcGroupLength);
    cmpResult = strncmp(convertedReceivedMsg.funcGroup.getString(), funcGroup,
            funcGroupLength);
    ASSERT_EQ(cmpResult, 0);
}

/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic sending and receiving of GetStateResponse messages through Channel**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, GetStateResponseMessage)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    int cmpResult = -1;
    const char* funcGroup = "That's the original function group of the request.";
    uint32_t funcGroupLength = strlen(funcGroup);
    const char* funcGroupState = "HeyThatsAnAmazinglyEvenLongerTestState_1";
    uint32_t funcGroupStateLength = strlen(funcGroupState);

    StateResponseMsg originalMsg(12, StateResponseMsg::MessageType::GET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK, funcGroup, funcGroupState);
    FuncGroupMessage receivedMsg;
    SendReceiveAndCompare(originalMsg, &receivedMsg);

    //Convert to specific message
    StateResponseMsg convertedReceivedMsg(receivedMsg);
    result = convertedReceivedMsg.ParsePayload();
    ASSERT_EQ(result, StdReturnType::OK);

    //Should basically be identical to original message...
    CompareMessages(receivedMsg, convertedReceivedMsg);

    //...but we can also do an end-to-end content check.
    ASSERT_EQ(convertedReceivedMsg.funcGroup.getLength(),
            funcGroupLength);
    cmpResult = strncmp(convertedReceivedMsg.funcGroup.getString(),
            funcGroup, funcGroupLength);
    ASSERT_EQ(cmpResult, 0);

    ASSERT_EQ(convertedReceivedMsg.funcGroupState.getLength(),
            funcGroupStateLength);
    cmpResult = strncmp(convertedReceivedMsg.funcGroupState.getString(),
            funcGroupState, funcGroupStateLength);
    ASSERT_EQ(cmpResult, 0);
}

//TODO: Repair tests in PJIF-15779
/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Sending multiple messages and fetching them correctly**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, MultipleMessages)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    int cmpResult = -1;
    const char* funcGroup = "FunctionGroupOfFirstRequest";
    uint32_t funcGroupLength = strlen(funcGroup);
    const char* funcGroupState = "GroupStateOfFirstRequest";
    uint32_t funcGroupStateLength = strlen(funcGroupState);
    const char* funcGroup2 = "FunctionGroupOfSecondRequestWithALoooooooongName";
    uint32_t funcGroupLength2 = strlen(funcGroup2);
    const char* funcGroupState2 = "S2";
    uint32_t funcGroupStateLength2 = strlen(funcGroupState2);

    //Send messages
    ::bosch::vrte::exm::StateClient::TransitionRequests container1, container2;
    ::bosch::vrte::exm::FuncGroupTransition transition1(funcGroup, funcGroupState);
    ::bosch::vrte::exm::FuncGroupTransition transition2(funcGroup2, funcGroupState2);
    ASSERT_TRUE(container1.Push_back(transition1));
    ASSERT_TRUE(container2.Push_back(transition2));

    SetStateRequestMsg firstMsg(1, container1);
    SetStateRequestMsg secondMsg(2, container2);
    GetStateRequestMsg thirdMsg(3, funcGroup);
    GetStateRequestMsg fourthMsg(4, funcGroup2);

    result = client.SendMessage(&firstMsg);
    ASSERT_EQ(result, StdReturnType::OK);
    result = client.SendMessage(&secondMsg);
    ASSERT_EQ(result, StdReturnType::OK);
    result = client.SendMessage(&thirdMsg);
    ASSERT_EQ(result, StdReturnType::OK);
    result = client.SendMessage(&fourthMsg);
    ASSERT_EQ(result, StdReturnType::OK);

    //Receive first message
    FuncGroupMessage receivedMsg;
    result = controller.ReadNextMessage(&receivedMsg);
    ASSERT_EQ(result, StdReturnType::OK);
    CompareMessages(firstMsg, receivedMsg);
    //Convert to specific type
    SetStateRequestMsg receivedFirstMsg(receivedMsg);
    result = receivedFirstMsg.ParsePayload();
    ASSERT_EQ(result, StdReturnType::OK);
    //Check content
    ASSERT_EQ(receivedFirstMsg.content[0].funcGroup.getLength(), funcGroupLength);
    cmpResult = strncmp(receivedFirstMsg.content[0].funcGroup.getString(), funcGroup,
            funcGroupLength);
    ASSERT_EQ(cmpResult, 0);
    ASSERT_EQ(receivedFirstMsg.content[0].funcGroupState.getLength(),
            funcGroupStateLength);
    cmpResult = strncmp(receivedFirstMsg.content[0].funcGroupState.getString(),
            funcGroupState, funcGroupStateLength);
    ASSERT_EQ(cmpResult, 0);

    //Receive next message, reuse receivedMsg.
    result = controller.ReadNextMessage(&receivedMsg);
    ASSERT_EQ(result, StdReturnType::OK);
    CompareMessages(secondMsg, receivedMsg);
    //Convert to specific type
    SetStateRequestMsg receivedSecondMsg(receivedMsg);
    result = receivedSecondMsg.ParsePayload();
    ASSERT_EQ(result, StdReturnType::OK);
    //Check content
    ASSERT_EQ(receivedSecondMsg.content[0].funcGroup.getLength(), funcGroupLength2);
    cmpResult = strncmp(receivedSecondMsg.content[0].funcGroup.getString(), funcGroup2,
            funcGroupLength2);
    ASSERT_EQ(cmpResult, 0);
    ASSERT_EQ(receivedSecondMsg.content[0].funcGroupState.getLength(),
            funcGroupStateLength2);
    cmpResult = strncmp(receivedSecondMsg.content[0].funcGroupState.getString(),
            funcGroupState2, funcGroupStateLength2);
    ASSERT_EQ(cmpResult, 0);

    //Receive next message, reuse receivedMsg.
    result = controller.ReadNextMessage(&receivedMsg);
    ASSERT_EQ(result, StdReturnType::OK);
    CompareMessages(thirdMsg, receivedMsg);
    //Convert to specific message
    GetStateRequestMsg receivedThirdMsg(receivedMsg);
    result = receivedThirdMsg.ParsePayload();
    ASSERT_EQ(result, StdReturnType::OK);
    //Check content
    ASSERT_EQ(receivedThirdMsg.funcGroup.getLength(), funcGroupLength);
    cmpResult = strncmp(receivedThirdMsg.funcGroup.getString(), funcGroup,
            funcGroupLength);
    ASSERT_EQ(cmpResult, 0);

    //Receive next message, reuse receivedMsg.
    result = controller.ReadNextMessage(&receivedMsg);
    ASSERT_EQ(result, StdReturnType::OK);
    CompareMessages(fourthMsg, receivedMsg);
    //Convert to specific message
    GetStateRequestMsg receivedFourthMsg(receivedMsg);
    result = receivedFourthMsg.ParsePayload();
    ASSERT_EQ(result, StdReturnType::OK);
    //Check content
    ASSERT_EQ(receivedFourthMsg.funcGroup.getLength(), funcGroupLength2);
    cmpResult = strncmp(receivedFourthMsg.funcGroup.getString(), funcGroup2,
            funcGroupLength2);
    ASSERT_EQ(cmpResult, 0);

}

/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test large and too large input strings**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, InputBoundaryCheck)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    static const size_t NAME_SIZE = 1024;
    char funcGroup[NAME_SIZE] =
    { 0 };
    char funcGroupState[NAME_SIZE] =
    { 0 };
    for (uint32_t count = 0; count < NAME_SIZE; count++)
    {
        funcGroup[count] = 65 + (count % 26);
        funcGroupState[count] = 97 + (count % 26);
    }
    funcGroup[255] = 0;
    funcGroupState[26] = 0;

    ::bosch::vrte::exm::StateClient::TransitionRequests container;
    ::bosch::vrte::exm::FuncGroupTransition transition(funcGroup, funcGroupState);
    ASSERT_TRUE(container.Push_back(transition));

    SetStateRequestMsg oneLarge(1, container);
    FuncGroupMessage receivedMsg;
    SendReceiveAndCompare(oneLarge, &receivedMsg);
    funcGroupState[26] = 'a';
    funcGroupState[255] = 0;

    SetStateRequestMsg limit(2, container);
    SendReceiveAndCompare(limit, &receivedMsg);
    funcGroup[255] = 'X';
    funcGroup[256] = 0;

    SetStateRequestMsg oneTooLarge(1, container);
    result = client.SendMessage(&oneTooLarge);
    //Will work because strings are truncated.
    EXPECT_EQ(result, StdReturnType::OK);

    funcGroupState[255] = 'X';
    funcGroupState[256] = 0;
    SetStateRequestMsg bothTooLarge(1, container);
    result = client.SendMessage(&bothTooLarge);
    //Will also work because strings are truncated.
    EXPECT_EQ(result, StdReturnType::OK);
    //Clean up
    result = controller.ReadNextMessage(&receivedMsg);
    EXPECT_EQ(result, StdReturnType::OK);
    result = controller.ReadNextMessage(&receivedMsg);
    EXPECT_EQ(result, StdReturnType::OK);
}

/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test bad input and messages with bad content**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, BadInput)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    ssize_t writeResult = -1;

    result = client.SendMessage(nullptr);
    EXPECT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    result = controller.ReadNextMessage(nullptr);
    EXPECT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    //Bad protocol ID
    ManipulativeMessage firstBadMessage(0x05, 1, 0);
    result = client.SendMessage(&firstBadMessage);
    EXPECT_EQ(result, StdReturnType::GENERAL_ERROR);

    //Bad message Type
    ManipulativeMessage secondBadMessage(0xAA, 25, 0);
    result = client.SendMessage(&secondBadMessage);
    EXPECT_EQ(result, StdReturnType::GENERAL_ERROR);

    //Receiving end:
    uint8_t testMessageBuffer[16] =
    { 0 };
    //Protocol ID:
    testMessageBuffer[0] = 0xAA;
    //Transaction ID:
    testMessageBuffer[1] = 255;
    //Message Type:
    testMessageBuffer[2] =
            static_cast<uint8_t>(FuncGroupMessage::MessageType::SET_STATE);
    //Payload Size:
    testMessageBuffer[3] = 0;
    testMessageBuffer[4] = 0;
    testMessageBuffer[5] = 0;
    testMessageBuffer[6] = 0;
    //Send header (5 bytes) only.
    writeResult = write(fds_2[1], testMessageBuffer, 7);
    ASSERT_EQ(writeResult, 7);
    //Test correct understanding of testMessage
    FuncGroupMessage receivedMsg;
    result = controller.ReadNextMessage(&receivedMsg);
    ASSERT_EQ(result, StdReturnType::OK);

    //Manipulate:
    //Bad protocol ID
    testMessageBuffer[0] = 231;
    writeResult = write(fds_2[1], testMessageBuffer, 7);
    ASSERT_EQ(writeResult, 7);

    FuncGroupMessage receivedMsg1;
    result = controller.ReadNextMessage(&receivedMsg1);
    EXPECT_NE(result, StdReturnType::OK);

    //Revert, set bad MessageType
    testMessageBuffer[0] = 0xAA;
    testMessageBuffer[2] = 25;
    writeResult = write(fds_2[1], testMessageBuffer, 7);
    ASSERT_EQ(writeResult, 7);

    FuncGroupMessage receivedMsg2;
    result = controller.ReadNextMessage(&receivedMsg2);
    EXPECT_NE(result, StdReturnType::OK);

    //Revert, set bad Payload Size
    testMessageBuffer[2] =
            static_cast<uint8_t>(FuncGroupMessage::MessageType::SET_STATE);
    testMessageBuffer[4] = 64;

    //Send header only
    writeResult = write(fds_2[1], testMessageBuffer, 7);
    ASSERT_EQ(writeResult, 7);

    FuncGroupMessage receivedMsg3;
    result = controller.ReadNextMessage(&receivedMsg3);
    EXPECT_NE(result, StdReturnType::OK);

    //Send some payload bytes
    writeResult = write(fds_2[1], testMessageBuffer, sizeof(testMessageBuffer));
    ASSERT_EQ(writeResult, static_cast<ssize_t>(sizeof(testMessageBuffer)));

    FuncGroupMessage receivedMsg4;
    result = controller.ReadNextMessage(&receivedMsg4);
    EXPECT_NE(result, StdReturnType::OK);
}


/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Send Manipulative Message Has Wrong Pay load Size**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, SendManipulativeMessageHasWrongPayloadSize)
{
    // payload size is way too big
    ManipulativeMessage wrongSendMessage(0xAA, 1, ManipulativeMessage::CORRECT_SIZE + 500);
    FuncGroupMessage received;

    ASSERT_NE(client.SendMessage(&wrongSendMessage), StdReturnType::OK);
}

/// @page FG_Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Receive Manipulative Message Has Wrong Pay load Size**
///
/// @endverbatim
/// @}
TEST_F(FG_Channel_UT, ReceiveManipulativeMessageHasWrongPayloadSize)
{
    // payload size is way too big
    constexpr uint32_t wrongPaylodSize = ManipulativeMessage::CORRECT_SIZE + 2000;
    uint8_t buffer[wrongPaylodSize + ManipulativeMessage::HEADER_SIZE] = {0};
    buffer[0] = 0xAA;
    buffer[1] = 99;
    buffer[2] = 1;
    buffer[3] = static_cast<uint8_t>(wrongPaylodSize >> 24);
    buffer[4] = static_cast<uint8_t>(wrongPaylodSize >> 16);
    buffer[5] = static_cast<uint8_t>(wrongPaylodSize >> 8);
    buffer[6] = static_cast<uint8_t>(wrongPaylodSize >> 0);

    const ssize_t writeResult = write(fds_2[1], buffer, sizeof(buffer));
    ASSERT_EQ(writeResult, sizeof(buffer));

    FuncGroupMessage received;
    ASSERT_NE(controller.ReadNextMessage(&received), StdReturnType::OK);
}

}  // namespace testing
}  // namespace exm
