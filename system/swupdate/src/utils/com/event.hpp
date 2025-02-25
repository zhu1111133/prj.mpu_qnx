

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
    explicit Event(const EventId _srcId, const std::size_t _size = kMaxSize);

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
     * @param _msg Referance of Message type.The message for which the id will be set.
     * @param _seqId Identifier of type SeqId. If different then 0, this value will be used for the id of the message.
     * Otherwise a new id will be generated.
     * @return  The id set for the message. Either the new generated one or the provided seqId.
     */
    virtual SeqId setMsgId(Message& _msg, const SeqId _seqId = 0U) const;

    /**
     * @brief Sends the message to the receiver identified through DstPortId parameter.
     * @param _id Identifier of type DstPortId. Identifies the message receiver.
     * @param _msg Unique pointer of Message type. The message to be sent.
     */
    virtual void sendEvent(const DstEventId _id, std::unique_ptr<Message>&& _msg);

    /**
     * @brief Sends the message to the receiver identified through DstPortId parameter and sets and id for the message to be used internally.
     * @param _seqid Identifier of type SeqId. If different then 0, this value will be used for the id of the message.
     * Otherwise a new id will be generated. This message id will only be used internally.
     * Please see SetMsgId method if there is the need to also get this id.
     * @param _dstId Identifier of type DstPortId. Identifies the message receiver.
     * @param _msg  Unique pointer of Message type. The message to be sent.
     */
    virtual void sendEvent(const SeqId _seqid, const DstEventId _dstId, std::unique_ptr<Message>&& _msg) const;

    /**
     * @brief Sends the message to the receiver.
     * @param _msg Unique pointer of Message type. The message to be sent.
     */
    virtual void sendEvent(std::unique_ptr<Message>&& _msg);

    SrcEventId getSrcId() const;

private:
    EventInfo eventInfo{};
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //EVENT_HPP
