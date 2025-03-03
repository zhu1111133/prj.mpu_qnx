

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

/// @file         src/app/Ucm/Common/message_stm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef MESSAGE_STM_HPP
#define MESSAGE_STM_HPP

#include <vector>

#include "message.hpp"
#include "messageinfo.hpp"
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageStm : public Message
{
public:
    explicit MessageStm(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    /// Copy Semantics
    MessageStm(const MessageStm&) = default;
    /// Move Semantics
    MessageStm(MessageStm&& that) noexcept = delete;
    /// Copy Semantics
    MessageStm& operator=(const MessageStm& that) = default;
    /// Move Semantics
    MessageStm& operator=(MessageStm&&) = delete;
    ~MessageStm() override {} /*PRQA S 2635, 0204 EOF*/
};

class StmParamCheckFinishInd : public MessageStm
{
public:
    explicit StmParamCheckFinishInd(const Bool& result)
        : MessageStm(MessageInfo(MsgType::kEvtInd, MsgId::kStmParamCheckFinish))
        , m_result{result}
    {
    }

    Bool getResult() const
    {
        return m_result;
    }

private:
    Bool m_result{false};
};

}  // namespace param
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_STM_HPP
