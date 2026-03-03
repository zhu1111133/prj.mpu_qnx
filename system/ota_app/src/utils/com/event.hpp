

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

/// @file         src/lib/com/event.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef EVENT_HPP
#define EVENT_HPP

#include "eventinfo.hpp"
#include "message.hpp"
#include "eventqueue.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:1050 # (optional) re-enable last rule; remove or adjust as needed */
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
class Event : public EventQueue<std::unique_ptr<Message>>
{
    static constexpr std::size_t kMaxSize{32UL};

public:
    using Ptr = std::unique_ptr<Event>;

    /// Explicit parameterized constructor
    explicit Event(const EventId srcId, const std::size_t size = kMaxSize);

    /// Copy Semantics
    Event(const Event&) = delete;
    /// Move Semantics
    Event(Event&& that) = delete;
    /// Copy Semantics
    Event& operator=(const Event& that) = delete;
    /// Move Semantics
    Event& operator=(Event&&) = delete;

    ~Event() override;

    /**
     * @brief  Sets an id to a message.
     * @param msg Referance of Message type.The message for which the id will be set.
     * @param seqId Identifier of type SeqId. If different then 0, this value will be used for the id of the message.
     * Otherwise a new id will be generated.
     * @return  The id set for the message. Either the new generated one or the provided seqId.
     */
    virtual SeqId setMsgId(Message& msg, const SeqId seqId = 0U) const;

    /**
     * @brief Sends the message to the receiver identified through DstPortId parameter.
     * @param id Identifier of type DstPortId. Identifies the message receiver.
     * @param msg Unique pointer of Message type. The message to be sent.
     */
    virtual void sendEvent(const DstEventId id, std::unique_ptr<Message>&& msg);

    /**
     * @brief Sends the message to the receiver identified through DstPortId parameter and sets and id for the message to be used internally.
     * @param seqid Identifier of type SeqId. If different then 0, this value will be used for the id of the message.
     * Otherwise a new id will be generated. This message id will only be used internally.
     * Please see SetMsgId method if there is the need to also get this id.
     * @param dstId Identifier of type DstPortId. Identifies the message receiver.
     * @param msg  Unique pointer of Message type. The message to be sent.
     */
    virtual void sendEvent(const SeqId seqid, const DstEventId dstId, std::unique_ptr<Message>&& msg) const;

    /**
     * @brief Sends the message to the receiver.
     * @param msg Unique pointer of Message type. The message to be sent.
     */
    virtual void sendEvent(std::unique_ptr<Message>&& msg);

    SrcEventId getSrcId() const;

private:
    EventInfo m_eventInfo{};
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //EVENT_HPP
