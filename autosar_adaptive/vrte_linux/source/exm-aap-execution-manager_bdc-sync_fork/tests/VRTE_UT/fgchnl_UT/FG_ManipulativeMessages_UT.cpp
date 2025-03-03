#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define private public
#define protected public
#include "fgchnl/FuncGroupMessages.hpp"
#undef private
#undef protected

namespace exm
{
namespace testing
{

/// @page FG_ManipulativeMessages_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FG_ManipulativeMessages_UT
///      :id: TS_UT_FG_ManipulativeMessages
///      :status: accepted
///      :tests:
///         SC_EXM_FGCHNL
///
///      **Test Scope**
///
///          This test is focusing on broken Functional Group Messages.
///
///      **Test Design**
///
///          Google test with individual Functional Group messages, each formed in a broken way.
///
///      **Test cases**
///
///      .. doxygenpage:: FG_ManipulativeMessages_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page FG_ManipulativeMessages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StateResponseMsg Has Broken FG Name**
///
/// @endverbatim
/// @}
TEST(FG_ManipulativeMessages_UT, StateResponseMsgHasBrokenFGName)
{
    StateResponseMsg brokenMsg(99, FuncGroupMessage::MessageType::SET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK, "FG", "state");

    ASSERT_EQ(brokenMsg.PrepareMessage(), StdReturnType::OK);

    uint32_t offset = 0U;
    ::bosch::vrte::exm::StateClientResult stateResult = ::bosch::vrte::exm::StateClientResult::OK;
    ASSERT_EQ(utils::SerializeAdapter::DeSerialize(&stateResult,
            brokenMsg.GetPayloadBuffer(), &offset, brokenMsg.GetPayloadSize()), StdReturnType::OK);

    // we manipulate the size of the first string, so that it is not valid anymore
    // and tus make the parse fail
    uint8_t* buffer = brokenMsg.GetPayloadBuffer();
    buffer[offset+0] = 0xFF;
    buffer[offset+1] = 0xFF;

    ASSERT_NE(brokenMsg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_ManipulativeMessages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StateResponseMsg Has Broken FG State Name**
///
/// @endverbatim
/// @}
TEST(FG_ManipulativeMessages_UT, StateResponseMsgHasBrokenFGStateName)
{
    StateResponseMsg brokenMsg(99, FuncGroupMessage::MessageType::SET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK, "FG", "state");

    ASSERT_EQ(brokenMsg.PrepareMessage(), StdReturnType::OK);

    uint32_t offset = 0U;
    ::bosch::vrte::exm::StateClientResult stateResult = ::bosch::vrte::exm::StateClientResult::OK;
    ASSERT_EQ(utils::SerializeAdapter::DeSerialize(&stateResult,
            brokenMsg.GetPayloadBuffer(), &offset, brokenMsg.GetPayloadSize()), StdReturnType::OK);
    ASSERT_EQ(brokenMsg.funcGroup.DeSerialize(brokenMsg.GetPayloadBuffer(), &offset,
                    brokenMsg.GetPayloadSize()), StdReturnType::OK);

    // we manipulate the size of the second string, so that it is not valid anymore
    // and tus make the parse fail
    uint8_t* buffer = brokenMsg.GetPayloadBuffer();
    buffer[offset+0] = 0xFF;
    buffer[offset+1] = 0xFF;

    ASSERT_NE(brokenMsg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_ManipulativeMessages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetStateRequestMsg Has Broken FG Name**
///
/// @endverbatim
/// @}
TEST(FG_ManipulativeMessages_UT, SetStateRequestMsgHasBrokenFGName)
{
    ::bosch::vrte::exm::FuncGroupTransition transisiton("A", "B");
    ::bosch::vrte::exm::StateClient::TransitionRequests requests;
    ASSERT_OK(requests.try_push_back(transisiton));
    SetStateRequestMsg brokenMsg(99, requests);

    ASSERT_EQ(brokenMsg.PrepareMessage(), StdReturnType::OK);

    uint32_t offset = 0U;
    uint8_t nrOfRequests = 0;
    ASSERT_EQ(utils::SerializeAdapter::DeSerialize(&nrOfRequests,
            brokenMsg.GetPayloadBuffer(), &offset, brokenMsg.GetPayloadSize()), StdReturnType::OK);

    // we manipulate the size of the first string, so that it is not valid anymore
    // and tus make the parse fail
    uint8_t* buffer = brokenMsg.GetPayloadBuffer();
    buffer[offset+0] = 0xFF;
    buffer[offset+1] = 0xFF;

    ASSERT_NE(brokenMsg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_ManipulativeMessages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetStateRequestMsg Has Broken FG Sate Name**
///
/// @endverbatim
/// @}
TEST(FG_ManipulativeMessages_UT, SetStateRequestMsgHasBrokenFGSateName)
{
    ::bosch::vrte::exm::FuncGroupTransition transisiton("A", "B");
    ::bosch::vrte::exm::StateClient::TransitionRequests requests;
    ASSERT_OK(requests.try_push_back(transisiton));
    SetStateRequestMsg brokenMsg(99, requests);

    ASSERT_EQ(brokenMsg.PrepareMessage(), StdReturnType::OK);

    uint32_t offset = 0U;
    uint8_t nrOfRequests = 0;
    SetStateRequestMsg::StringPair requestPair;
    ASSERT_EQ(utils::SerializeAdapter::DeSerialize(&nrOfRequests,
            brokenMsg.GetPayloadBuffer(), &offset, brokenMsg.GetPayloadSize()), StdReturnType::OK);
    ASSERT_EQ(requestPair.funcGroup.DeSerialize(brokenMsg.GetPayloadBuffer(), &offset,
            brokenMsg.GetPayloadSize()), StdReturnType::OK);

    // we manipulate the size of the first string, so that it is not valid anymore
    // and tus make the parse fail
    uint8_t* buffer = brokenMsg.GetPayloadBuffer();
    buffer[offset+0] = 0xFF;
    buffer[offset+1] = 0xFF;

    ASSERT_NE(brokenMsg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_ManipulativeMessages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetStateRequestMsg Has Broken Payload Size**
///
/// @endverbatim
/// @}
TEST(FG_ManipulativeMessages_UT, SetStateRequestMsgHasBrokenPayloadSize)
{
    ::bosch::vrte::exm::FuncGroupTransition transisiton("A", "B");
    ::bosch::vrte::exm::StateClient::TransitionRequests requests;
    ASSERT_OK(requests.try_push_back(transisiton));
    SetStateRequestMsg msg(99, requests);

    ASSERT_EQ(msg.PrepareMessage(), StdReturnType::OK);

    for(int i=0; i<10; i++)
    {
        printf("[%d] -> %d\n", i, msg.messageBuffer[i]);
    }

    printf("Now manipulate message ...\n");
    const uint32_t wrongPaylodSize = FuncGroupMessage::MAX_MESSAGE_SIZE + 1000;
    msg.messageBuffer[3] = static_cast<uint8_t>(wrongPaylodSize >> 24);
    msg.messageBuffer[4] = static_cast<uint8_t>(wrongPaylodSize >> 16);
    msg.messageBuffer[5] = static_cast<uint8_t>(wrongPaylodSize >> 8);
    msg.messageBuffer[6] = static_cast<uint8_t>(wrongPaylodSize >> 0);

    for(int i=0; i<10; i++)
    {
        printf("[%d] -> %d\n", i, msg.messageBuffer[i]);
    }

    SetStateRequestMsg received(msg);

    ASSERT_NE(received.ParseHeader(), StdReturnType::OK);
    ASSERT_EQ(received.header.payloadSize, wrongPaylodSize);
}

}
}
