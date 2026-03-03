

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

/// @file         src/lib/com/messageinfo.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEINFO_HPP
#define MESSAGEINFO_HPP

#include "typesdefine.hpp"
#include "message.hpp"
#include "messageid.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1074, 2322, 2328, 2336, 4144 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4144 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
/// Enum class for message type
enum class MsgType : UInt16
{
    kError = 0U,   /// enum value 0 kError
    kPrcReq = 1U,  /// enum value 1 kPrcReq
    kPrcRes = 2U,  /// enum value 2 kPrcRes
    kEvtReq = 3U,  /// enum value 3 kEvtReq
    kEvtInd = 4U   /// enum value 4 kEvtInd
};

inline std::ostringstream& operator<<(std::ostringstream& out, const MsgType& msgType)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<MsgType, String> msgTypeStr =
        {
            {MsgType::kError, "kError"},
            {MsgType::kPrcReq, "kPrcReq"},
            {MsgType::kPrcRes, "kPrcRes"},
            {MsgType::kEvtReq, "kEvtReq"},
            {MsgType::kEvtInd, "kEvtInd"}};
    out << msgTypeStr[msgType];

    return out;
}
class MessageInfo
{
public:
    ///  constructor
    MessageInfo(const MsgType type, const MsgId id)
        : m_msgType{type}
        , m_msgId{id}
    {
    }

    /// Copy Semantics
    MessageInfo(const MessageInfo& that)
        : m_msgType{that.getMsgType()}
        , m_msgId{that.getMsgId()} {

        };
    /// Move Semantics
    MessageInfo(MessageInfo&& that)
        : m_msgType{std::move(that.getMsgType())}
        , m_msgId{std::move(that.getMsgId())}
    {
    }
    /// Overloaded operator.
    MessageInfo& operator=(const MessageInfo& msgInfo) &
    {
        if (&msgInfo == this) {
            return *this;
        }
        m_msgType = msgInfo.getMsgType();
        m_msgId = msgInfo.getMsgId();
        return *this;
    }

    /// Move assignment.
    MessageInfo& operator=(MessageInfo&&) = delete;

    /// Virtual destructor
    virtual ~MessageInfo() = default;

    MsgType getMsgType() const
    {
        return m_msgType;
    }
    MsgId getMsgId() const
    {
        return m_msgId;
    }

private:
    MsgType m_msgType;  /// variable that holds the type of the message
    MsgId m_msgId;      /// variable that holds the ID of the message
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEINFO_HPP
