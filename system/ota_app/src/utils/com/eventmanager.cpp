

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

/// @file         src/lib/com/eventmanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "eventmanager.hpp"
#include "logcontextcapturer.hpp"

/* PRQA S 2442,5003 EOF */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
EventMap EventManager::m_eventMap{};

SeqId EventManager::m_seqId{0};

std::mutex EventManager::m_mtxReg;

using bosch::bsw::swupdate::log::Logger;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
void EventManager::registerEvent(const EventId id, Event& event)
{
    const std::lock_guard<std::mutex> lock(m_mtxReg);
    if (m_eventMap.count(id) == 0) {
        std::ignore = m_eventMap.emplace(id, &event);
    }
}
void EventManager::unRegisterEvent(const EventId id)
{
    const std::lock_guard<std::mutex> lock(m_mtxReg);
    if (m_eventMap.count(id) != 0U) {
        std::ignore = m_eventMap.erase(id);
    }
}
SeqId EventManager::setMsgSeqId(Message& msg, const SeqId seqId)
{
    const std::lock_guard<std::mutex> lock(m_mtxReg);
    return SetMsgSeqIdImpl(msg, seqId);
}
void EventManager::sendEvent(const DstEventId id, std::unique_ptr<Message>&& msg) /* PRQA S 3082 EOF #RB_DEVIATION_PJ-W3_qacpp_3082 */
{
    const std::lock_guard<std::mutex> lock(m_mtxReg);
    if (0 != m_eventMap.count(id)) {
        // filter
        if (msg->getMsgId() == MsgId::kPmTransferData) {
        }
        else {
            std::ostringstream out;
            out << "dst:";
            out << id << " ";
            out << *(msg.get());
            TraceL << out.str();
        }
        m_eventMap[id]->sendEvent(std::move(msg));
    }
}
void EventManager::sendEvent(const SeqId seqId, const DstEventId dstId, std::unique_ptr<Message>&& msg)
{
    const std::lock_guard<std::mutex> lock(m_mtxReg);
    if (m_eventMap.count(dstId) != 0UL) {
        std::ignore = SetMsgSeqIdImpl(*msg.get(), seqId);

        // filter
        if (msg->getMsgId() == MsgId::kPmTransferData) {
        }
        else {
            std::ostringstream out;
            out << "dst:";
            out << dstId << " ";
            out << *(msg.get());
            TraceL << out.str();
        }
        m_eventMap[dstId]->sendEvent(std::move(msg));
    }
}
SeqId EventManager::SetMsgSeqIdImpl(Message& msg, const SeqId seqId)
{
    SeqId tempSeqId{0};
    if (seqId != 0) {
        tempSeqId = seqId;
    }
    else {
        ++m_seqId;
        if (m_seqId == 0) {
            ++m_seqId;
        }
        tempSeqId = m_seqId;
    }
    msg.setSeqId(tempSeqId);
    return tempSeqId;
}
}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
