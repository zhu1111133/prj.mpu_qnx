#include "Event.hpp"

#include "eventmanager.hpp"

namespace stm
{
namespace msg_loop
{
namespace internal
{
EventMap EventManager::m_eventMap{};

SeqId EventManager::m_seqId{0};

std::mutex EventManager::m_mtxReg;

void EventManager::registerEvent(const EventId id, Event& event)    /*PRQA S 4283*/
{
    const std::lock_guard<std::mutex> lock(m_mtxReg);
    if (m_eventMap.count(id) == 0) {
        std::ignore = m_eventMap.emplace(id, &event);
    }
}

void EventManager::unRegisterEvent(const EventId id)
{
    const std::lock_guard<std::mutex> lock(m_mtxReg); /*PRQA S 3840*/
    if (m_eventMap.count(id) != 0U) { 
        std::ignore = m_eventMap.erase(id);
    }
}

SeqId EventManager::GetSeqId()
{
    return getSeqId();
}

SeqId EventManager::SetMsgSeqId(Message& msg)
{
    const SeqId seq_id = getSeqId();
    msg.setSeqId(seq_id);
    return seq_id;
}

void EventManager::SendEvent(const DstEventId dst_id, std::unique_ptr<Message>&& msg)
{
    const std::lock_guard<std::mutex> lock(m_mtxReg); /*PRQA S 3840*/
    if (0 != m_eventMap.count(dst_id)) {
        // filter
        std::ostringstream out;
        out << "dst:";
        out << dst_id << " ";
        out << *(msg.get());
        //TraceL << out.str();
        m_eventMap[dst_id]->inner_PostEvent(std::move(msg));
    }
}

SeqId EventManager::getSeqId()
{
    const std::lock_guard<std::mutex> lock(m_mtxReg); /*PRQA S 3840*/
    return ++m_seqId != 0 ? m_seqId : ++m_seqId;    /*PRQA S 3360*/
}

}  // namespace internal
}  // namespace msg_loop
}  // namespace stm
