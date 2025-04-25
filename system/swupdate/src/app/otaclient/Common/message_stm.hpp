

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Common/message_stm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGE_STM_HPP
#define MESSAGE_STM_HPP
#include "message.hpp"
#include "messageinfo.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

using StmSystemMode = enum class SystemMode : uint8_t {
    kIdle = 0x00U,
    kSyncing = 0x01U,
    kUpdate = 0x02U,
    kNormal = 0x03U,
    kError = 0x04U,
};

class MessageStm : public Message
{
public:
    explicit MessageStm(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
};

class StmEnterUpdateModeReq : public MessageStm
{
public:
    explicit StmEnterUpdateModeReq(StmSystemMode mode = StmSystemMode::kUpdate)
        : MessageStm{MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode)}
        , m_systemMode{mode}
    {
    }

    StmSystemMode getSystemMode() const
    {
        return m_systemMode;
    }

private:
    StmSystemMode m_systemMode{StmSystemMode::kIdle};
};

class StmExitUpdateModeReq : public MessageStm
{
public:
    explicit StmExitUpdateModeReq(StmSystemMode mode = StmSystemMode::kNormal)
        : MessageStm{MessageInfo(MsgType::kPrcReq, MsgId::kStmExitUpdateMode)}
        , m_systemMode{mode}
    {
    }

    StmSystemMode getSystemMode() const
    {
        return m_systemMode;
    }

private:
    StmSystemMode m_systemMode{StmSystemMode::kIdle};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_STM_HPP
