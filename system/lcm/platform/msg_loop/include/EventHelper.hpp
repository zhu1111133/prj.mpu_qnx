#ifndef MSG_LOOP_INCLUDE_EVENT_HELPER_HPP
#define MSG_LOOP_INCLUDE_EVENT_HELPER_HPP

#include <map>
#include <type_traits>

#include "Event.hpp"
#include "message.hpp"
#include "utilitymacros.hpp"
#include "EventId.hpp"

namespace stm
{
namespace msg_loop
{
class EventHelper
{
public:
    explicit EventHelper(EventId src_id)
    : _event{std::make_shared<internal::Event>(src_id)}
    {

    }

    ~EventHelper() = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(EventHelper);

    void RegisterEventCallback(MsgId msg_id, std::function<void(Message&)> &&func)  const
    {
        _event->RegisterEventCallback(msg_id, std::move(func));
    }

    void Start() const
    {
        _event->Start();
    }

    void Stop() const
    {
        _event->Stop();
    }

    // async request
    void PostTask(std::function<void()> &&task) const
    {
        _event->PostTask(std::move(task));
    }

    template<DstEventId dst_id>
    void SendEventTo(std::unique_ptr<MessageOneWayBase> &&msg_ptr) const
    {
        static_assert(dst_id != EventId::EventAnonymous, "destination is NOT allowed to Anonymous");
        _event->SendEvent(dst_id, std::move(msg_ptr));
    }
    template<DstEventId dst_id>
    void SendEventTo(std::unique_ptr<MessageAsyncRequestBase> &&msg_ptr) const
    {
        static_assert(dst_id != EventId::EventAnonymous, "destination is NOT allowed to Anonymous");
        _event->SendEvent(dst_id, std::move(msg_ptr));
    }
    template<typename T, bool repeat>
    void AttachTimer(GenericTimer<T, repeat> &timer) const
    {
        _event->AttachTimer(timer);
    }

    template<typename T, bool repeat>
    void DeattachTimer(GenericTimer<T, repeat> &timer) const
    {
        _event->DeattachTimer(timer);
    }
protected:
    SeqId getSeqId() const
    {
        return _event->getSeqId();
    }
    SeqId setMsgId(Message &msg) const
    {
        return _event->setMsgId(msg);
    }

    // wildcard, only allowed to be called by subclass
    template<DstEventId dst_id>
    void _sendEventTo(std::unique_ptr<Message> &&msg_ptr) const
    {
        static_assert(dst_id != EventId::EventAnonymous, "destination is NOT allowed to Anonymous");
        _event->SendEvent(dst_id, std::move(msg_ptr));
    }
private:
    std::shared_ptr<internal::Event> _event;
};

}  // namespace msg_loop
}  // namespace stm

#endif  // MSG_LOOP_INCLUDE_EVENT_HELPER_HPP
