#ifndef EVENTMANAGER_HPP
#define EVENTMANAGER_HPP

#include <map>

#include "EventId.hpp"
#include "message.hpp"


namespace stm
{
namespace msg_loop
{
namespace internal
{
class Event;
using EventMap = std::map<EventId, Event*>;

class EventManager
{
public:
    /// Explicit parameterized constructor
    explicit EventManager() noexcept                    = default;
    virtual ~EventManager()                             = default;
    EventManager(const EventManager&)                   = delete;
    EventManager(EventManager&& _that) noexcept         = delete;
    EventManager& operator=(const EventManager& that)   = delete;
    EventManager& operator=(EventManager&&)             = delete;

    static void registerEvent(const EventId id, Event& event);
    static void unRegisterEvent(const EventId id);
    static SeqId SetMsgSeqId(Message& msg);
    static SeqId GetSeqId();
    static void SendEvent(const DstEventId dst_id, std::unique_ptr<Message>&& msg);

private:
    static SeqId getSeqId();
    static EventMap m_eventMap;
    static SeqId m_seqId;
    static std::mutex m_mtxReg;
};

}  // namespace internal
}  // namespace msg_loop
}  // namespace stm

#endif  //EVENTMANAGER_HPP
