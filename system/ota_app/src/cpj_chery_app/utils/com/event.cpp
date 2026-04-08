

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
Event::Event(const EventId srcId, const std::size_t size)
    : EventQueue<std::unique_ptr<Message>>{size}
    , m_eventInfo{EventInfo(srcId)}
{
    EventManager::registerEvent(srcId, *this);
}

Event::~Event()
{
    try {
        EventManager::unRegisterEvent(m_eventInfo.getSrcId());
    }
    // coco begin validated: unRegisterEvent() does not throw, catch block is unreachable
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    // coco end
    // coco begin validated: unreachable catch-all since unRegisterEvent() does not throw any exceptions
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
    // coco end
}

SeqId Event::setMsgId(Message& msg, const SeqId seqId) const
{
    msg.setSrcId(m_eventInfo.getSrcId());
    return EventManager::setMsgSeqId(msg, seqId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void Event::sendEvent(const DstEventId id, std::unique_ptr<Message>&& msg)
{
    msg->setSrcId(m_eventInfo.getSrcId());
    EventManager::sendEvent(id, std::move(msg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void Event::sendEvent(const SeqId seqid, const DstEventId dstId, std::unique_ptr<Message>&& msg) const
{
    msg->setSrcId(m_eventInfo.getSrcId());
    EventManager::sendEvent(seqid, dstId, std::move(msg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void Event::sendEvent(std::unique_ptr<Message>&& msg)
{
    EventQueue<std::unique_ptr<Message>>::send(std::move(msg));
}

SrcEventId Event::getSrcId() const
{
    return m_eventInfo.getSrcId();
}
}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
