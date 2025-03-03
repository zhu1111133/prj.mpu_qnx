#include "EventBase.hpp"

namespace stm
{
namespace msg_loop
{
namespace internal
{
EventBase::EventBase(const std::string &name)
: _name{name}
, _worker{_name.c_str()}
{
}

void EventBase::PostTask(std::function<void()> &&task) const
{
    std::ignore = _worker.sendAsync(new GenericJob(std::move(task)));
}

void EventBase::inner_PostEvent(std::unique_ptr<Message> &&msg)
{
    std::ignore = _worker.sendAsync(new InnerJob(*this, std::move(msg)));
}

void EventBase::Start() const
{
    std::ignore = _worker.start();
}

void EventBase::Stop() const
{
    _worker.exit(1);
    std::ignore = _worker.join();
}

void EventBase::RegisterEventCallback(MsgId msg_id, Job &&func)
{
    const std::lock_guard<std::mutex> lock{_func_map_mutex};
    if (_func_map.count(msg_id) > 0) {
        std::ignore = _func_map.erase(msg_id);
    }

    std::ignore = _func_map.emplace(msg_id, func);        /*PRQA S 4126*/
}

void EventBase::handleTask(std::unique_ptr<Message> &&msg)
{
    if (_func_map.count(msg->getMsgId()) != 0U) {
        _func_map[msg->getMsgId()](*msg.get());
    } else {
    }
}

}  // namespace internal
}  // namespace msg_loop
}  // namespace stm
