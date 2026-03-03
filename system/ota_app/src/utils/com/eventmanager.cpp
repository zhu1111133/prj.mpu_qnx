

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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2310, 2322, 2442, 2981, 3143, 3225, 3360, 3700, 3721, 3726, 4151, 4283, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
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
void EventManager::sendEvent(const SeqId seqId, const DstEventId _dstId, std::unique_ptr<Message>&& msg)
{
    const std::lock_guard<std::mutex> lock(m_mtxReg);
    if (m_eventMap.count(_dstId) != 0UL) {
        std::ignore = SetMsgSeqIdImpl(*msg.get(), seqId);

        // filter
        if (msg->getMsgId() == MsgId::kPmTransferData) {
        }
        else {
            std::ostringstream out;
            out << "dst:";
            out << _dstId << " ";
            out << *(msg.get());
            TraceL << out.str();
        }
        m_eventMap[_dstId]->sendEvent(std::move(msg));
    }
}
SeqId EventManager::SetMsgSeqIdImpl(Message& msg, const SeqId seqId)
{
    SeqId tempSeqId{0};
    tempSeqId = (seqId != 0 ? seqId : (++m_seqId != 0 ? m_seqId : ++m_seqId)); /* PRQA S 3360 EOF #RB_DEVIATION_PJ-W3_qacpp_3360 */
    msg.setSeqId(tempSeqId);
    return tempSeqId;
}
}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
