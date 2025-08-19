//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupMessage.cpp
/// @brief     Definition of FuncGroupMessage
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include "fgchnl/FuncGroupMessage.hpp"

#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

#include "log/Debug.hpp"
#include "utils/SerializeAdapter.hpp"
#include "utils/Try.hpp"

namespace exm
{

FuncGroupMessage::FuncGroupMessage(uint8_t transactionId, MessageType messageType_)
    : IChannelMessage(), header(transactionId, messageType_), messageBuffer()
{
     uint8_t* const msgBffr = messageBuffer;
    (void)memset(msgBffr, 0, sizeof(messageBuffer)); //PRQA S 4127 # Only initializing array elements with zero in ctor
}

FuncGroupMessage::FuncGroupMessage()
    : IChannelMessage(), header(0U, MessageType::INVALID), messageBuffer()
{
     uint8_t* const msgBffr = messageBuffer;
    (void)memset(msgBffr, 0, sizeof(messageBuffer)); //PRQA S 4127 # Only initializing array elements with zero in ctor
}

FuncGroupMessage::FuncGroupMessage(const FuncGroupMessage& other)
    : IChannelMessage(), header(other.header.transactionId, other.header.messageType), messageBuffer()
{
    header.payloadSize = other.header.payloadSize;
    header.protocolId = other.header.protocolId;
    uint8_t* const msgBffr = messageBuffer;
    (void)memcpy(msgBffr, other.GetMessage(), other.GetMessageSize()); //PRQA S 4127 # copy operation performed for copy ctor
}

FuncGroupMessage::~FuncGroupMessage()
{
} // Not Covered: Only the deleting destructor is not covered. We don't use the heap.

uint32_t FuncGroupMessage::GetHeaderSize() const
{
    return header.GetSerializedSize();
}

StdReturnType FuncGroupMessage::ParseHeader()
{
    // Deserialize from internal buffer.
    uint32_t offset = 0U;
    const uint8_t* const msgBffr = messageBuffer;
    TRY_MSG(header.DeSerialize(msgBffr, &offset, sizeof(messageBuffer)), //Not covered : Not possible to achieve negative test condition for DeSerialize
            "ConfigMessage::parseHeader: DeSerialization failed.");      //              because we de-serialize on integral/enum types, which cannot fail.
    (void)offset;
    return header.check(MAX_PAYLOAD_SIZE);
}

uint8_t* FuncGroupMessage::GetHeaderBuffer()
{
    return messageBuffer;
}

FuncGroupMessage::MessageType FuncGroupMessage::GetMessageType() const
{
    return header.messageType;
}

uint8_t* FuncGroupMessage::GetPayloadBuffer()
{
    return messageBuffer + header.GetSerializedSize(); //PRQA S 3705 # Here the pointer arithmetic is needed, as we want to get the message content for serialization/deserialization
}

uint32_t FuncGroupMessage::GetPayloadSize() const
{
    return header.payloadSize;
}

const uint8_t* FuncGroupMessage::GetMessage() const
{
    return messageBuffer;
}

uint32_t FuncGroupMessage::GetMessageSize() const
{
    return header.GetSerializedSize() + header.payloadSize;
}

uint8_t FuncGroupMessage::getTransactionId() const
{
    return header.transactionId;
}

StdReturnType FuncGroupMessage::FuncGroupMessageHeader::Serialize(
    uint8_t* const buffer, uint32_t* const offset, uint32_t const maxSize) const
{
    TRY(utils::SerializeAdapter::Serialize(protocolId, //Not covered : Not possible to achieve negative test condition for Serialize
                                           buffer,
                                           offset,
                                           maxSize));                     //              because we serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::Serialize(transactionId, buffer, offset, //Not covered : Not possible to achieve negative test condition for Serialize
                                           maxSize));                     //              because we serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::Serialize(messageType, buffer, offset,   //Not covered : Not possible to achieve negative test condition for Serialize
                                           maxSize));                     //              because we serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::Serialize(payloadSize, buffer, offset,   //Not covered : Not possible to achieve negative test condition for Serialize
                                           maxSize));                     //              because we serialize on integral/enum types, which cannot fail.

    return StdReturnType::OK;
}

StdReturnType FuncGroupMessage::FuncGroupMessageHeader::DeSerialize(
    const uint8_t* const buffer, uint32_t* const offset, uint32_t const maxSize)
{
    TRY(utils::SerializeAdapter::DeSerialize(&protocolId, //Not covered : Not possible to achieve negative test condition for DeSerialize
                                             buffer,
                                             offset,
                                             maxSize));              //              because we de-serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::DeSerialize(&transactionId, buffer, //Not covered : Not possible to achieve negative test condition for DeSerialize
                                             offset,
                                             maxSize));                    //              because we de-serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::DeSerialize(&messageType, buffer, offset, //Not covered : Not possible to achieve negative test condition for DeSerialize
                                             maxSize));                    //              because we de-serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::DeSerialize(&payloadSize, buffer, offset, //Not covered : Not possible to achieve negative test condition for DeSerialize
                                             maxSize));                    //              because we de-serialize on integral/enum types, which cannot fail.

    (void)protocolId;
    (void)transactionId;
    (void)messageType;
    (void)payloadSize;
    return StdReturnType::OK;
}

uint32_t FuncGroupMessage::FuncGroupMessageHeader::GetSerializedSize() const
{
    return HEADER_SERIAL_SIZE;
}

FuncGroupMessage::FuncGroupMessageHeader::FuncGroupMessageHeader(
    uint8_t transactionId_, MessageType messageType_)
    : ISerialize(), protocolId(PROTOCOL_ID), transactionId(transactionId_), messageType(messageType_), payloadSize(0U)
{
}

StdReturnType FuncGroupMessage::FuncGroupMessageHeader::check(const uint32_t max_payload_size) const
{
    if (protocolId != PROTOCOL_ID)
    {
        log::Log(Severity::WARN, "FuncGroupMessage::parseHeader: Illegal protocol ID.");
        return StdReturnType::GENERAL_ERROR;
    }

    if (payloadSize > max_payload_size)
    {
        log::Log(Severity::WARN, "FuncGroupMessage::parseHeader: Payload size doesn't fit into the buffer.");
        return StdReturnType::GENERAL_ERROR;
    }

    StdReturnType rv = StdReturnType::OK;
    /* RULECHECKER_comment(1, 1, check_switch_case_count, "In M6-4-5 a case is allowed to be empty and has multiple case clauses.And the switch statement is more readable.", false) */
    switch (messageType)
    {
        case MessageType::SET_STATE:
        case MessageType::SET_STATE_RESPONSE:
        case MessageType::GET_STATE:
        case MessageType::GET_STATE_RESPONSE:
        case MessageType::GET_EXECUTION_ERROR:
        case MessageType::GET_EXECUTION_ERROR_RESPONSE:
            break;

        default:
            log::Log(Severity::WARN, "FuncGroupMessage::parseHeader: Illegal message type.");
            rv = StdReturnType::GENERAL_ERROR;
            break;
    }

    return rv;
}

StdReturnType FuncGroupMessage::ParsePayload()
{
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType FuncGroupMessage::PrepareMessage()
{
    //Check header before sending.
    TRY(header.check(MAX_PAYLOAD_SIZE));

    uint32_t offset = 0U;
    uint8_t* const msgBffr =  messageBuffer;
    TRY(header.Serialize(msgBffr, &offset,   //PRQA S 4126,4127 #No further check required for arguments with TRY statement
            sizeof(messageBuffer)));     //Not covered : Not possible to achieve negative test condition for Serialize because we serialize on integral/enum types, which cannot fail.
   return StdReturnType::OK;
}

} // namespace exm
