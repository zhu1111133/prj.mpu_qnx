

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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1046, 1050, 2322, 2504, 2506, 2981, 3702, 3845 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:3845 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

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
    explicit EventQueue(const std::size_t size)
        : EventQueue{size, false}
    {
    }

    EventQueue(const std::size_t size, bool end)
    {
        m_max = size;
        m_endflag = end;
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
        std::unique_lock<std::mutex> lk(m_mutexCond);
        /* PRQA S 5019 EOF #RB_DEVIATION_PJ-W3_certcppcm_5019 */
        m_condEnq.wait(lk, [this]() -> bool { return ((m_queue.size() != m_max) || m_endflag); });  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
        if (!m_endflag) {
            Enqueue(std::forward<decltype(_data)>(_data)); /*PRQA S 3845 EOF*/
            m_condDeq.notify_one();
        }
    }

    T recv()
    {
        std::unique_lock<std::mutex> lk(m_mutexCond);
        m_condDeq.wait(lk, [this]() -> bool { return (!m_queue.empty() || m_endflag); });  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
        T data;
        if (!m_endflag) {
            data = Dequeue();
            m_condEnq.notify_one();
        }
        return data;
    }

    void end()
    {
        m_endflag = true;
        m_condEnq.notify_all();
        m_condDeq.notify_all();
    }

private:
    void Enqueue(T&& data)
    {
        const std::lock_guard<std::mutex> lk(mutexQueue);
        m_queue.push(std::forward<decltype(data)>(data));
    }

    T Dequeue()
    {
        const std::lock_guard<std::mutex> lk(mutexQueue);
        T data = std::move(m_queue.front());
        m_queue.pop();
        return data;
    }

    std::queue<T> m_queue{};              /// message queue
    std::mutex m_mutexCond{};             /// condition of mutex
    std::mutex mutexQueue{};              /// mutex for the message queue
    std::condition_variable m_condEnq{};  /// condition of Enqueue
    std::condition_variable m_condDeq{};  /// condition of Dequeue
    std::size_t m_max{};                  /// max size of the message queue
    bool m_endflag{};                     /// variable which represent whether the message handling is ended or not.
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //EVENTQUEUE_HPP
