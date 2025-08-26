//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      GetStateRequestMsg.cpp
/// @brief     Definition of GetStateRequestMsg
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include "fgchnl/GetStateRequestMsg.hpp"
#include "log/Debug.hpp"
#include "utils/Try.hpp"

namespace exm
{

GetStateRequestMsg::GetStateRequestMsg(uint8_t transactionId,
        const char* funcGroupName) :
        FuncGroupMessage(transactionId, MessageType::GET_STATE), funcGroup(
                funcGroupName,
                utils::SerializableExternalString<uint16_t>::StringLength(funcGroupName,
                        utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME))
{
    header.payloadSize = funcGroup.GetSerializedSize();
}

GetStateRequestMsg::GetStateRequestMsg(const FuncGroupMessage& base) :
        FuncGroupMessage(base), funcGroup()
{
}

GetStateRequestMsg::~GetStateRequestMsg()
{
    // Intentionally empty.
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType GetStateRequestMsg::ParsePayload()
{
    if (header.messageType != MessageType::GET_STATE)
    {
        return StdReturnType::INVALID_STATE;
    }
    uint32_t offset = 0U;
    TRY(funcGroup.DeSerialize(GetPayloadBuffer(), &offset, GetPayloadSize()));

    (void) offset;
    return StdReturnType::OK;
}

StdReturnType GetStateRequestMsg::PrepareMessage()
{
    TRY_MSG(FuncGroupMessage::PrepareMessage(), "GetStateRequestMsg::PrepareMessage: Preparing header failed.");
    uint32_t offset = 0U;
    TRY(funcGroup.Serialize(GetPayloadBuffer(), &offset,
                MAX_PAYLOAD_SIZE));
    (void) offset;                      //offset was incremented so no need to check it.
    return StdReturnType::OK;
}

} // namespace exm
