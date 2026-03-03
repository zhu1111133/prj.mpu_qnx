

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

/// @file         src/lib/com/message.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include "typesdefine.hpp"
#include "messageinfo.hpp"
#include "errorcode.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1046, 1050, 1074, 2107, 3168, 3721, 4268, 4400 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4400 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
// using ErrorCode = ara::core::ErrorCode;  /// using ara::core::ErrorCode
//using ErrorCode = UInt16;  /// using ara::core::ErrorCode

using SeqId = UInt16;

constexpr SeqId kNewSeqId{0U};  /// constant kNewSeqId{0}

class Message;
std::ostringstream& operator<<(std::ostringstream& out, const Message& msg);

class Message
{
    //protected:
public:
    using Result = ErrorCode;

    void setErrCode(const ErrorCode errCode)
    {
        //		m_result = Result(errCode);
        m_result = errCode;
        if (errCode != ErrorCode::Ok) {
            m_errFlag = true;
        }
    }

public:
    /// Parameterized constructor.
    explicit Message(const MessageInfo& msgInfo)
        : Message{msgInfo, 65535U, false}
    {
    }
    /// Delegated constructor.
    Message(const MessageInfo& msgInfo, SeqId seqId, bool flag)
        : m_seqId{seqId}, m_eventInfo{}, m_msgInfo{msgInfo}, m_errFlag{flag}
    {
    }
    /// Parameterized constructor.
    Message(const MessageInfo& msgInfo, const ErrorCode errCode)
        : Message{msgInfo, errCode, 65535U, false}
    {
    }

    Message(const MessageInfo& msgInfo, const ErrorCode errCode, SeqId seqId, bool flag)
        : m_seqId{seqId}, m_eventInfo{}, m_msgInfo{msgInfo}, m_errFlag{flag}
    {
        setErrCode(errCode);
    }

    /// Copy Semantics
    Message(const Message& that)
        : m_seqId{that.m_seqId}
        , m_eventInfo{that.m_eventInfo}
        , m_msgInfo{that.m_msgInfo}
        , m_errFlag{that.m_errFlag}
    {
    }
    /// Move Semantics
    Message(Message&& that) noexcept = delete;
    /// Copy Semantics
    Message& operator=(const Message& that) &
    {
        if (this == &that) {
            return *this;
        }
        m_seqId = that.m_seqId;
        m_eventInfo = that.m_eventInfo;
        m_msgInfo = that.m_msgInfo;
        m_errFlag = that.m_errFlag;
        return *this;
    }
    /// Move Semantics
    Message& operator=(Message&&) = delete;

    /// Virtual destructor
    virtual ~Message() = default;

    virtual bool isError() const
    {
        return m_errFlag;
    }
    virtual SeqId getSeqId() const
    {
        return m_seqId;
    }

    void setSeqId(const SeqId _seqId)
    {
        m_seqId = _seqId;
    }

    virtual MsgType getMsgType() const
    {
        return m_msgInfo.getMsgType();
    }

    virtual MsgId getMsgId() const
    {
        return m_msgInfo.getMsgId();
    }

    virtual SrcEventId getSrcId() const
    {
        return m_eventInfo.getSrcId();
    }

    void setSrcId(const SrcEventId _id)
    {
        m_eventInfo.setSrcId(_id);
    }

    /* PRQA S 2107 EOF #RB_DEVIATION_PJ-W3_qacpp_2107 */
    friend std::ostringstream& operator<<(std::ostringstream& out, const Message& msg)
    {
        out << " (src:";
        out << msg.m_eventInfo.getSrcId() << " ";
        out << " msgid:";
        out << msg.getMsgId() << " ";
        out << "Seq:[" << msg.m_seqId << "])";
        return out;
    }

    ErrorCode getErrCode() const
    {
        return m_result;
    }

private:
    SeqId m_seqId;                   /// sequence ID of the message
    EventInfo m_eventInfo;           /// object of type EventInfo
    MessageInfo m_msgInfo;           /// object of type MessageInfo
    bool m_errFlag{false};           /// flag for error
    Result m_result{ErrorCode::Ok};  /// Result for ErrorCode
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGE_HPP
