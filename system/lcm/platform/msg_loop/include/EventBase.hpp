#ifndef MSG_LOOP_INCLUDE_EVENT_BASE_HPP
#define MSG_LOOP_INCLUDE_EVENT_BASE_HPP

#include "EventId.hpp"
#include "message.hpp"
#include <map>

#pragma GCC diagnostic push     /*PRQA S 1040*/
#pragma GCC diagnostic ignored "-Wunused-variable"      /*PRQA S 1040*/
#pragma GCC diagnostic ignored "-Wunused-parameter"     /*PRQA S 1040*/
#include "CBaseWorker.h"
#include "CBaseLoopTimer.h"
#pragma GCC diagnostic pop  /*PRQA S 1040*/

using ipc::fdbus::CBaseJob; /*PRQA S 2523*/
using ipc::fdbus::CBaseWorker;  /*PRQA S 2523*/
using ipc::fdbus::CBaseLoopTimer;   /*PRQA S 2523*/
namespace stm
{
namespace msg_loop
{
template<typename T, bool IS_REPEAT>
class GenericTimer : public CBaseLoopTimer
{
public:
    using Ptr = std::unique_ptr<GenericTimer>;

    typedef void (T::*M)();
    GenericTimer(int32_t interval, T& monitor, M method)
    : CBaseLoopTimer(interval, IS_REPEAT)
    , _monitor(monitor)
    , _method(method)
    {

    }

    ~GenericTimer() override = default;

    GenericTimer(GenericTimer&) = delete;
    GenericTimer& operator=(const GenericTimer&) = delete;

    bool Enable(int32_t interval = -1)
    {
        return this->enable(interval);
    }

    bool Disable()
    {
        return this->disable();
    }

    void SetMethod(M method)
    {
        _method = method;
    }

    bool IsRunning() const
    {
        return this->running();
    }
private:
    void run() override
    {
        (_monitor.*_method)();
    }

private:
    T& _monitor;
    M _method;
};
template<typename T>
using OneshotTimer = GenericTimer<T, false>;
template<typename T>
using RepeatedTimer = GenericTimer<T, true>;

namespace internal
{

class EventBase
{
public:
    using Ptr = std::unique_ptr<EventBase>;

    explicit EventBase(const std::string &name);

    EventBase(const EventBase&) = delete;
    EventBase(EventBase&& that) = delete;
    EventBase& operator=(const EventBase& that) = delete;
    EventBase& operator=(EventBase&&) = delete;

    ~EventBase() = default;

    void Start() const;
    void Stop() const;

    void PostTask(std::function<void()> &&task) const;
    void inner_PostEvent(std::unique_ptr<Message> &&msg);

    using Job = std::function<void(Message&)>;

    /// @brief WARN:Not allowed to register after Start() called
    /// @param msg_id 
    /// @param func 
    void RegisterEventCallback(MsgId msg_id, Job &&func);

    template<typename T, bool repeat>
    void AttachTimer(GenericTimer<T, repeat> &timer) const
    {
        std::ignore = timer.attach(&_worker, false);
    }

    template<typename T, bool repeat>
    void DeattachTimer(GenericTimer<T, repeat> &timer) const
    {
        std::ignore = timer.attach(nullptr, false);
    }

private:
    void handleTask(std::unique_ptr<Message> &&msg);
    class InnerJob : public CBaseJob
    {
    public:
        InnerJob(EventBase &event, std::unique_ptr<Message> &&msg)
        : CBaseJob{}
        , _event{event}
        , _msg{std::move(msg)}
        {}
    protected:
        void run(Ptr &ref) override
        {
            std::ignore = ref;
            _event.handleTask(std::move(_msg));
        }

    private:
        EventBase &_event;
        std::unique_ptr<Message> _msg;
    };

class GenericJob : public CBaseJob
{
public:
    explicit GenericJob(std::function<void()> &&task)
    : CBaseJob{}
    , _task{task}
    {}
protected:
    void run(Ptr &ref) override
    {
        std::ignore = ref;
        _task();
    }
private:
    std::function<void()> _task;
};

private:
    std::string _name;
    mutable CBaseWorker _worker;
    std::mutex _func_map_mutex{};
    std::map<MsgId, Job> _func_map{};
};
} // namespace internal

} // namespace msg_loop
} // namespace stm

#endif  // MSG_LOOP_INCLUDE_EVENT_BASE_HPP
