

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

/// @file         src/lib/com/event.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "event.hpp"
#include "eventmanager.hpp"
#include "logcontextcapturer.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
Event::Event(const EventId _srcId, const std::size_t _size)
    : EventQueue<std::unique_ptr<Message>>(_size)
    , eventInfo(EventInfo(_srcId))
{
    EventManager::registerEvent(_srcId, *this);
}

Event::~Event()
{
    try {
        EventManager::unRegisterEvent(eventInfo.getSrcId());
    }
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
}

SeqId Event::setMsgId(Message& _msg, const SeqId _seqId) const
{
    _msg.setSrcId(eventInfo.getSrcId());
    return EventManager::setMsgSeqId(_msg, _seqId);
}

void Event::sendEvent(const DstEventId _id, std::unique_ptr<Message>&& _msg)
{
    _msg->setSrcId(eventInfo.getSrcId());
    EventManager::sendEvent(_id, std::move(_msg));
}

void Event::sendEvent(const SeqId _seqid, const DstEventId _dstId, std::unique_ptr<Message>&& _msg) const
{
    _msg->setSrcId(eventInfo.getSrcId());
    EventManager::sendEvent(_seqid, _dstId, std::move(_msg));
}

void Event::sendEvent(std::unique_ptr<Message>&& _msg)
{
    EventQueue<std::unique_ptr<Message>>::send(std::move(_msg));
}

SrcEventId Event::getSrcId() const
{
    return eventInfo.getSrcId();
}
}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
