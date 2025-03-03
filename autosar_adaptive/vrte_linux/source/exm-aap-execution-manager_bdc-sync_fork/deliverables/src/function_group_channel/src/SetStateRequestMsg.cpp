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
/// @file      SetStateRequestMsg.cpp
/// @brief     Definition of Set State Message
/// @copyright Robert Bosch GmbH  2018
/// @author    Bastian Baetz
//=============================================================================
#include "fgchnl/SetStateRequestMsg.hpp"

#include "log/Debug.hpp"
#include "utils/Try.hpp"

namespace exm
{

SetStateRequestMsg::SetStateRequestMsg(uint8_t transactionId, const ::bosch::vrte::exm::StateClient::TransitionRequests& requests)
    : FuncGroupMessage(transactionId, MessageType::SET_STATE), content(), nrOfRequests()
{
    static_assert(::bosch::vrte::exm::StateClient::maxTransitionsPerRequest < UINT8_MAX, "The max size of a StateClient::TransitionRequests doesn't fit into a uint8_t");
    // It is ok to cast the size of the vector to uint8_t,
    // because we ensure at compile time that the max size is under UINT8_MAX
    nrOfRequests = static_cast<uint8_t>(requests.size());

    header.payloadSize = sizeof(nrOfRequests);
    for (auto iter = requests.cbegin(); iter != requests.cend(); iter++) //PRQA S 3707 # here the incrementatio is safe, as it is bound by cend()
    {
        const StringPair requestPair(iter->funcGroupName, iter->funcGroupStateName);
        (void)content.try_push_back(requestPair);
        header.payloadSize += requestPair.funcGroup.GetSerializedSize();
        header.payloadSize += requestPair.funcGroupState.GetSerializedSize();
    }
}

SetStateRequestMsg::SetStateRequestMsg(const FuncGroupMessage& base)
    : FuncGroupMessage(base), content(), nrOfRequests(0U) //PRQA S 2966 # All elements are initialized
{
}

SetStateRequestMsg::SetStateRequestMsg(const SetStateRequestMsg& other)
    : FuncGroupMessage(other)
    , content(other.content)
    , nrOfRequests(other.nrOfRequests)
{
}

SetStateRequestMsg::~SetStateRequestMsg()
{
    //Intentionally left empty.
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType SetStateRequestMsg::ParsePayload()
{
    if (header.messageType != MessageType::SET_STATE)
    {
        return StdReturnType::INVALID_STATE;
    }

    uint32_t offset = 0U;
    TRY_MSG(utils::SerializeAdapter::DeSerialize(&nrOfRequests, GetPayloadBuffer(), &offset, GetPayloadSize()), "SetStateRequestMsg::ParsePayload: Parsing nrOfRequests failed.");

    for (uint32_t i = 0U; i < nrOfRequests; i++)
    {
        StringPair requestPair;

        TRY_MSG(requestPair.funcGroup.DeSerialize(GetPayloadBuffer(), &offset, GetPayloadSize()), "SetStateRequestMsg::ParsePayload: Parsing data failed.");

        TRY_MSG(requestPair.funcGroupState.DeSerialize(GetPayloadBuffer(), &offset, GetPayloadSize()), "SetStateRequestMsg::ParsePayload: Parsing data failed.");

        TRY(content.try_push_back(requestPair)); //Not Covered: Not possible to make fail because it is hard to make nrOfRequests bigger than the vector capacity.
    }

    (void)offset;
    return StdReturnType::OK;
}

StdReturnType SetStateRequestMsg::PrepareMessage()
{
    TRY_MSG(FuncGroupMessage::PrepareMessage(), "SetStateRequestMsg::PrepareMessage: Preparing header failed.");

    uint32_t offset = 0U;

    TRY_MSG(utils::SerializeAdapter::Serialize(nrOfRequests, GetPayloadBuffer(), &offset, MAX_PAYLOAD_SIZE), //Not covered : Not possible to achieve negative test condition for Serialize
            "SetStateRequestMsg::PrepareMessage: Preparing message failed.");                                //              because we serialize on integral/enum types, which cannot fail.

    for (auto& element : content)
    {
        TRY_MSG(element.funcGroup.Serialize(GetPayloadBuffer(), &offset, MAX_PAYLOAD_SIZE), "SetStateRequestMsg::PrepareMessage: Preparing message failed.");

        TRY_MSG(element.funcGroupState.Serialize(GetPayloadBuffer(), &offset, MAX_PAYLOAD_SIZE), "SetStateRequestMsg::PrepareMessage: Preparing message failed.");
    }

    (void)offset;
    return StdReturnType::OK;
}

SetStateRequestMsg::StringPair::StringPair()
    : funcGroup(), funcGroupState()
{
}

SetStateRequestMsg::StringPair::StringPair(const char* funcGroupName, const char* funcGroupStateName)
    : funcGroup(funcGroupName, utils::SerializableExternalString<uint16_t>::StringLength(funcGroupName, utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)), funcGroupState(funcGroupStateName, utils::SerializableExternalString<uint16_t>::StringLength(funcGroupStateName, utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME))
{
}

} // namespace exm
