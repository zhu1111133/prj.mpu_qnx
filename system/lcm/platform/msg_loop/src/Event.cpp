#include "Event.hpp"
#include "eventmanager.hpp"

namespace stm
{
namespace msg_loop
{

namespace internal
{
Event::Event(const EventId src_id)
: _event_base{std::to_string(static_cast<uint32_t>(src_id))}
, _src_id{src_id}
{
}

void Event::Start()
{
    _event_base.Start();
    if (_src_id != EventId::EventAnonymous) {
        EventManager::registerEvent(_src_id, *this);
    }
}

void Event::Stop() const
{
    if (_src_id != EventId::EventAnonymous) {
        EventManager::unRegisterEvent(_src_id);
    }    
    _event_base.Stop();
}

SeqId Event::setMsgId(Message &msg) const
{
    msg.setSrcId(_src_id);
    const SeqId seq_id = EventManager::SetMsgSeqId(msg);
    return seq_id;
}

SeqId Event::getSeqId() const
{
    return EventManager::GetSeqId();
}

void Event::SendEvent(const DstEventId dst_id, std::unique_ptr<Message> &&msg) const /*PRQA S 2045 ++ #RB_DEVIATION_PJ-W3_qacpp_2045*/
{
    msg->setSrcId(_src_id);
    EventManager::SendEvent(dst_id, std::move(msg));
}

void Event::PostTask(std::function<void()> &&task) const
{
    _event_base.PostTask(std::move(task));
}

void Event::inner_PostEvent(std::unique_ptr<Message> &&msg)
{
    _event_base.inner_PostEvent(std::move(msg));
}

}  // namespace internal
}  // namespace msg_loop
}  // namespace stm
