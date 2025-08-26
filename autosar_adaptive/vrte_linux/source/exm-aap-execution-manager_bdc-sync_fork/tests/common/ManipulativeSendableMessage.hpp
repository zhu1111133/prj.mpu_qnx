//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ManupulativeSendableMessage.hpp
/// @brief     Definition of ManupulativeSendableMessage
/// @author    baetz
//=============================================================================
#ifndef MANIPULATIVESENDABLEMESSAGE_HPP_
#define MANIPULATIVESENDABLEMESSAGE_HPP_

#include "fgchnl/FuncGroupMessage.hpp"

namespace exm
{

namespace testing
{

class ManipulativeSendableMessage: public FuncGroupMessage
{
public:
    ManipulativeSendableMessage(uint8_t wrongProtocolId, uint8_t badMessageType,
            uint16_t wrongPayloadSize) :
            FuncGroupMessage()
    {
        header.protocolId = wrongProtocolId;
        header.messageType = static_cast<MessageType>(badMessageType);
        header.payloadSize = wrongPayloadSize;
    }
    StdReturnType PrepareMessage()
    {
        //Omit header check.
        uint32_t offset = 0;
        return header.Serialize(messageBuffer, &offset, sizeof(messageBuffer));
    }
};

}  // namespace testing

}  // namespace exm

#endif // MANIPULATIVESENDABLEMESSAGE_HPP_
