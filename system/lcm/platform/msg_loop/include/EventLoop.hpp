#ifndef MSG_LOOP_INCLUDE_EVENT_LOOP_HPP
#define MSG_LOOP_INCLUDE_EVENT_LOOP_HPP

#include "EventBase.hpp"

namespace stm
{
namespace msg_loop
{

class EventLoop
{
public:
    using Ptr = std::unique_ptr<EventLoop>;

    explicit EventLoop(const std::string &name)
    : _event_base{name}
    {}
    EventLoop(const EventLoop&) = delete;
    EventLoop(EventLoop&& that) = delete;
    EventLoop& operator=(const EventLoop& that) = delete;
    EventLoop& operator=(EventLoop&&) = delete;

    ~EventLoop() = default;

    void Start() const
    {
        _event_base.Start();
    }

    void Stop() const
    {
        _event_base.Stop();
    }

    void PostTask(std::function<void()> &&task) const
    {
        _event_base.PostTask(std::move(task));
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
};

}  // namespace msg_loop
}  // namespace stm

#endif // MSG_LOOP_INCLUDE_EVENT_LOOP_HPP
