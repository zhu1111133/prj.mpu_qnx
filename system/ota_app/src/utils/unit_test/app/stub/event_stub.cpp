#include "event.hpp"

namespace bosch {
namespace bsw {
namespace swupdate {
namespace com {

Event::Event(const EventId srcId, const std::size_t size)
    : EventQueue<std::unique_ptr<Message>>{size}
    , m_eventInfo{EventInfo(srcId)}
{
}

Event::~Event() = default;

SeqId Event::setMsgId(Message& msg, const SeqId seqId) const
{
    msg.setSrcId(m_eventInfo.getSrcId());
    return seqId;
}

void Event::sendEvent(const DstEventId id, std::unique_ptr<Message>&& msg)
{
    static_cast<void>(id);
    static_cast<void>(msg);
}

void Event::sendEvent(const SeqId seqid, const DstEventId dstId, std::unique_ptr<Message>&& msg) const
{
    static_cast<void>(seqid);
    static_cast<void>(dstId);
    static_cast<void>(msg);
}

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
