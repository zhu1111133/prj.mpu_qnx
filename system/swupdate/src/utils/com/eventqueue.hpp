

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

/// @file         src/lib/com/eventqueue.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef EVENTQUEUE_HPP
#define EVENTQUEUE_HPP
#include <queue>
#include <mutex>
#include <condition_variable>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
template <typename T>
class EventQueue
{
public:
    /// Explicit parameterized constructor
    explicit EventQueue(const std::size_t _size)
        : EventQueue(_size, false)
    {
    }

    EventQueue(const std::size_t _size, bool _end)
    {
        max = _size;
        endflag = _end;
    }

    /// Copy Semantics
    EventQueue(const EventQueue&) = delete;
    /// Move Semantics
    EventQueue(EventQueue&& that) noexcept = delete;
    /// Copy Semantics
    EventQueue& operator=(const EventQueue& that) = delete;
    /// Move Semantics
    EventQueue& operator=(EventQueue&&) = delete;

    /// Virtual destructor
    virtual ~EventQueue() = default;

    void send(T&& _data)
    {
        std::unique_lock<std::mutex> lk(mutexCond);
        /* PRQA S 5019 EOF #RB_DEVIATION_PJ-W3_certcppcm_5019 */
        condEnq.wait(lk, [this]() -> bool { return ((queue.size() != max) || endflag); });  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
        if (!endflag) {
            Enqueue(std::forward<decltype(_data)>(_data)); /*PRQA S 3845 EOF*/
            condDeq.notify_one();
        }
    }

    T recv()
    {
        std::unique_lock<std::mutex> lk(mutexCond);
        condDeq.wait(lk, [this]() -> bool { return (!queue.empty() || endflag); });  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
        T data;
        if (!endflag) {
            data = Dequeue();
            condEnq.notify_one();
        }
        return data;
    }

    void end()
    {
        endflag = true;
        condEnq.notify_all();
        condDeq.notify_all();
    }

private:
    void Enqueue(T&& data)
    {
        const std::lock_guard<std::mutex> lk(mutexQueue);
        queue.push(std::forward<decltype(data)>(data));
    }

    T Dequeue()
    {
        const std::lock_guard<std::mutex> lk(mutexQueue);
        T data = std::move(queue.front());
        queue.pop();
        return data;
    }

    std::queue<T> queue{};              /// message queue
    std::mutex mutexCond{};             /// condition of mutex
    std::mutex mutexQueue{};            /// mutex for the message queue
    std::condition_variable condEnq{};  /// condition of Enqueue
    std::condition_variable condDeq{};  /// condition of Dequeue
    std::size_t max{};                  /// max size of the message queue
    bool endflag{};                     /// variable which represent whether the message handling is ended or not.
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //EVENTQUEUE_HPP
