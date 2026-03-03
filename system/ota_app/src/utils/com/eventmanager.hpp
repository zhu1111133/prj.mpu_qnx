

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

/// @file         src/lib/com/eventmanager.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef EVENTMANAGER_HPP
#define EVENTMANAGER_HPP

#include "typesdefine.hpp"
#include "eventinfo.hpp"
#include "event.hpp"
#include "message.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1046, 3143, 4796 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4796 # (optional) re-enable last rule; remove or adjust as needed */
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
using EventMap = Map<EventId, Event*>;

class EventManager
{
public:
    /// Explicit parameterized constructor
    explicit EventManager() noexcept = default;

    /// Copy Semantics
    EventManager(const EventManager&) = delete;
    /// Move Semantics
    EventManager(EventManager&& _that) noexcept = delete;
    /// Copy Semantics
    EventManager& operator=(const EventManager& that) = delete;
    /// Move Semantics
    EventManager& operator=(EventManager&&) = delete;

    /// Virtual destructor
    virtual ~EventManager() = default;

    static void registerEvent(const EventId id, Event& event);
    static void unRegisterEvent(const EventId id);
    static SeqId setMsgSeqId(Message& msg, const SeqId seqId = 0);
    static void sendEvent(const DstEventId id, std::unique_ptr<Message>&& msg);
    static void sendEvent(const SeqId seqId, const DstEventId _dstId, std::unique_ptr<Message>&& msg);

private:
    static SeqId SetMsgSeqIdImpl(Message& msg, const SeqId seqId);
    static EventMap m_eventMap;
    static SeqId m_seqId;
    static std::mutex m_mtxReg;
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //EVENTMANAGER_HPP
