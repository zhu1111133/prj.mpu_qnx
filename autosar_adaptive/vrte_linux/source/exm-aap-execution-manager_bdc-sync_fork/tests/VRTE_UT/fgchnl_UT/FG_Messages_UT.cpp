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

/// @page FG_Messages_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FG_Messages_UT
///      :id: TS_UT_FG_Messages
///      :status: accepted
///      :tests:
///         SC_EXM_FGCHNL
///
///      **Test Scope**
///
///          This test is focusing on Functional Group Messages.
///
///      **Test Design**
///
///          Google test with individual instances of a FuncGroupMessage in each test.
///
///      **Test cases**
///
///      .. doxygenpage:: FG_Messages_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupMessage Parse Payload**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, FuncGroupMessageParsePayload)
{
    FuncGroupMessage msg;

    // this function shall not e used and shall be replaced
    // by the specialized message;
    ASSERT_NE(msg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetStateRequestMsg Parse Payload Has WrongT ype**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, GetStateRequestMsgParsePayloadHasWrongType)
{
    FuncGroupMessage base(99, FuncGroupMessage::MessageType::INVALID);
    GetStateRequestMsg msg(base);

    ASSERT_NE(msg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetStateRequestMsg Prepare Message Has Wrong Type**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, GetStateRequestMsgPrepareMessageHasWrongType)
{
    FuncGroupMessage base(99, FuncGroupMessage::MessageType::INVALID);
    GetStateRequestMsg msg(base);

    ASSERT_NE(msg.PrepareMessage(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetStateRequestMsg Prepare Message Has Wrong String**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, GetStateRequestMsgPrepareMessageHasWrongString)
{
    GetStateRequestMsg msg(99, nullptr);

    ASSERT_NE(msg.PrepareMessage(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetStateRequestMsg Prepare Message Has Wrong Type**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, SetStateRequestMsgPrepareMessageHasWrongType)
{
    FuncGroupMessage base(99, FuncGroupMessage::MessageType::INVALID);
    SetStateRequestMsg msg(base);

    ASSERT_NE(msg.PrepareMessage(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetStateRequestMsg Parse Payload Has Wrong Type**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, SetStateRequestMsgParsePayloadHasWrongType)
{
    FuncGroupMessage base(99, FuncGroupMessage::MessageType::INVALID);
    SetStateRequestMsg msg(base);

    ASSERT_NE(msg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetStateRequestMsg Parse Payload Is Valid**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, SetStateRequestMsgParsePayloadIsValid)
{
    ::bosch::vrte::exm::StateClient::TransitionRequests requests;
    ::bosch::vrte::exm::FuncGroupTransition transition("FG", "state");

    ASSERT_OK(requests.try_push_back(transition));
    SetStateRequestMsg msg(99U, requests);

    ASSERT_EQ(msg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetStateRequestMsg Prepare Message Has Invalid FGName**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, SetStateRequestMsgPrepareMessageHasInvalidFGName)
{
    ::bosch::vrte::exm::StateClient::TransitionRequests requests;
    ::bosch::vrte::exm::FuncGroupTransition transition(nullptr, "state");

    ASSERT_OK(requests.try_push_back(transition));
    SetStateRequestMsg msg(99U, requests);

    ASSERT_NE(msg.PrepareMessage(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetStateRequestMsg Prepare Message Has Invalid State Name**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, SetStateRequestMsgPrepareMessageHasInvalidStateName)
{
    ::bosch::vrte::exm::StateClient::TransitionRequests requests;
    ::bosch::vrte::exm::FuncGroupTransition transition("FG", nullptr);

    ASSERT_OK(requests.try_push_back(transition));
    SetStateRequestMsg msg(99U, requests);

    ASSERT_NE(msg.PrepareMessage(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StateResponseMsg Prepare Message Has FuncGroupNameInvalid**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, StateResponseMsgPrepareMessageHasFuncGroupNameInvalid)
{
    StateResponseMsg msg( 99,
                          StateResponseMsg::MessageType::GET_STATE_RESPONSE,
                          ::bosch::vrte::exm::StateClientResult::OK,
                          nullptr, "state");

    ASSERT_NE(msg.PrepareMessage(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StateResponseMsg Prepare Message Has FuncGroupStateNameInvalid**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, StateResponseMsgPrepareMessageHasFuncGroupStateNameInvalid)
{
    StateResponseMsg msg( 99,
                          StateResponseMsg::MessageType::GET_STATE_RESPONSE,
                          ::bosch::vrte::exm::StateClientResult::OK,
                          "FG", nullptr);

    ASSERT_NE(msg.PrepareMessage(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StateResponseMsg Prepare Message Has Wrong Type**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, StateResponseMsgPrepareMessageHasWrongType)
{
    FuncGroupMessage base(99, FuncGroupMessage::MessageType::INVALID);
    StateResponseMsg msg(base);

    ASSERT_NE(msg.PrepareMessage(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StateResponseMsg Parse Payload Has Wrong Type**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, StateResponseMsgParsePayloadHasWrongType)
{
    FuncGroupMessage base(99, FuncGroupMessage::MessageType::INVALID);
    StateResponseMsg msg(base);

    ASSERT_NE(msg.ParsePayload(), StdReturnType::OK);
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Serialize Fail**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, SerializeFail)
{
    uint8_t messageBuffer[10U];
    uint32_t offset = 0U;
    FuncGroupMessage base(99, FuncGroupMessage::MessageType::GET_STATE);

    ASSERT_ERR(base.header.Serialize(messageBuffer,&offset,0U));
    offset = 0U;
    ASSERT_ERR(base.header.Serialize(messageBuffer,&offset,1U));
    offset = 0U;
    ASSERT_ERR(base.header.Serialize(messageBuffer,&offset,2U));
    offset = 0U;
    ASSERT_ERR(base.header.Serialize(messageBuffer,&offset,3U));
}

/// @page FG_Messages_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: DeSerialize Fail**
///
/// @endverbatim
/// @}
TEST(FG_Messages_UT, DeSerializeFail)
{
    uint8_t messageBuffer[10U];
    uint32_t offset = 0U;
    FuncGroupMessage base(99, FuncGroupMessage::MessageType::GET_STATE);

    ASSERT_ERR(base.header.DeSerialize(messageBuffer,&offset,0U));
    offset = 0U;
    ASSERT_ERR(base.header.DeSerialize(messageBuffer,&offset,1U));
    offset = 0U;
    ASSERT_ERR(base.header.DeSerialize(messageBuffer,&offset,2U));
    offset = 0U;
    ASSERT_ERR(base.header.DeSerialize(messageBuffer,&offset,3U));
}


}
}
