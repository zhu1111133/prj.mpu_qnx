//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      StateResponseMsg.cpp
/// @brief     Definition of StateResponseMsg
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include "fgchnl/StateResponseMsg.hpp"
#include "log/Debug.hpp"
#include "utils/SerializeAdapter.hpp"
#include "utils/Try.hpp"

namespace exm
{

StateResponseMsg::StateResponseMsg(uint8_t transactionId, MessageType type,
        ::bosch::vrte::exm::StateClientResult setResult, const char* funcGroupName,
        const char* funcGroupStateName) :
        FuncGroupMessage(transactionId, type), stateResult(setResult), funcGroup(
                funcGroupName,
                utils::SerializableExternalString<uint16_t>::StringLength(funcGroupName,
                        utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)),
                funcGroupState(
                funcGroupStateName,
                utils::SerializableExternalString<uint16_t>::StringLength(funcGroupStateName,
                        utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME))
{
    header.payloadSize = (sizeof(stateResult)) + (funcGroup.GetSerializedSize())+ (funcGroupState.GetSerializedSize());
}

StateResponseMsg::StateResponseMsg(const FuncGroupMessage& base) :
        FuncGroupMessage(base), stateResult(::bosch::vrte::exm::StateClientResult::FAILED), funcGroup(), funcGroupState()
{

}

StateResponseMsg::~StateResponseMsg()
{
    // Intentionally empty.
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType StateResponseMsg::ParsePayload()
{
    if ((header.messageType != MessageType::GET_STATE_RESPONSE)
            && (header.messageType != MessageType::SET_STATE_RESPONSE)
                && (header.messageType != MessageType::GET_EXECUTION_ERROR_RESPONSE))
    {
        log::Log(Severity::WARN, "StateResponseMsg::ParsePayload: Invalid type.");
        return StdReturnType::INVALID_STATE;
    }

    uint32_t offset = 0U;
    TRY_MSG(utils::SerializeAdapter::DeSerialize(&stateResult,
            GetPayloadBuffer(), &offset, GetPayloadSize()), "StateResponseMsg::ParsePayload: Parsing stateResult failed.");
    TRY_MSG(funcGroup.DeSerialize(GetPayloadBuffer(), &offset,
                    GetPayloadSize()), "StateResponseMsg::ParsePayload: Parsing funcGroup failed.");
    TRY(funcGroupState.DeSerialize(GetPayloadBuffer(), &offset,
                    GetPayloadSize()));
    (void) offset;
    return StdReturnType::OK;
}

StdReturnType StateResponseMsg::PrepareMessage()
{
    TRY_MSG(FuncGroupMessage::PrepareMessage(), "StateResponseMsg::PrepareMessage: Preparing header failed.");
    
    uint32_t offset = 0U;
    TRY_MSG(utils::SerializeAdapter::Serialize(                                                 //Not covered : Not possible to achieve negative test condition for Serialize
                        static_cast<uint32_t>(stateResult), GetPayloadBuffer(), &offset,        //              because we serialize on integral/enum types, which cannot fail.
                        MAX_PAYLOAD_SIZE), "StateResponseMsg::PrepareMessage: Preparing stateResult failed.");
    TRY_MSG(funcGroup.Serialize(GetPayloadBuffer(), &offset,
                                MAX_PAYLOAD_SIZE), "StateResponseMsg::PrepareMessage: Preparing funcGroup failed.");
    TRY(funcGroupState.Serialize(GetPayloadBuffer(), &offset,
                        MAX_PAYLOAD_SIZE));
    (void) offset;
    return StdReturnType::OK;
}

} // namespace exm
