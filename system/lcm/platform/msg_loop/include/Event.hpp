#ifndef EVENT_HPP
#define EVENT_HPP

#include "EventId.hpp"
#include "message.hpp"
#include "EventBase.hpp"
#include "eventmanager.hpp"

namespace stm
{
namespace msg_loop
{
namespace internal
{
class Event
{
public:
    using Ptr = std::unique_ptr<Event>;

    /// Explicit parameterized constructor
    explicit Event(const EventId src_id);

    Event(const Event&) = delete;
    Event(Event&& that) = delete;
    Event& operator=(const Event& that) = delete;
    Event& operator=(Event&&) = delete;

    ~Event() = default;

    void Start();
    void Stop() const;

    SeqId setMsgId(Message &msg) const;
    SeqId getSeqId() const;

    /**
	 * @brief Sends the message to the receiver identified through DstPortId parameter.
	 * @param id Identifier of type DstPortId. Identifies the message receiver.
	 * @param _msg Unique pointer of Message type. The message to be sent.
	 */
    void SendEvent(const DstEventId dst_id, std::unique_ptr<Message> &&msg) const;

    void PostTask(std::function<void()> &&task) const;
    void inner_PostEvent(std::unique_ptr<Message> &&msg);

    void RegisterEventCallback(MsgId msg_id, std::function<void(Message&)> &&func)
    {
        _event_base.RegisterEventCallback(msg_id, std::move(func));
    }

    template<typename T, bool repeat>
    void AttachTimer(GenericTimer<T, repeat> &timer) const
    {
        _event_base.AttachTimer(timer);
    }

    template<typename T, bool repeat>
    void DeattachTimer(GenericTimer<T, repeat> &timer)
    {
        _event_base.DeattachTimer(timer);
    }

private:
    internal::EventBase _event_base;
    const SrcEventId _src_id;
};

}  // namespace internal
}  // namespace msg_loop
}  // namespace stm

#endif  //EVENT_HPP
