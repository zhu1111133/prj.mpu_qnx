

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Common/message_power.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGE_POWER_HPP
#define MESSAGE_POWER_HPP

#include "message.hpp"
#include "messageinfo.hpp"
#include "upgradehistory.hpp"
#include "recoverypersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using swupdate::com::ErrorCode;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::SeqId;

class MessagePower : public Message
{
public:
    MessagePower(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }
};

class PowerResetReq : public MessagePower
{
public:
    PowerResetReq()
        : MessagePower(MessageInfo(MsgType::kPrcReq, MsgId::kRecoveryResetPower))
    {
    }
};
}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_POWER_HPP
