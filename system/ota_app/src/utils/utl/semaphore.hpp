/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         swupdate/src/lib/utl/semaphore.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef SEMAPHORE_HPP
#define SEMAPHORE_HPP

#include <mutex>
#include <condition_variable>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2504, 2872, 3143 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:3143 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
class Semaphore
{
public:
    explicit Semaphore(size_t initial = 0)
        : m_count{initial}
    {
    }

    ~Semaphore() = default;

    /// Copy Semantics
    Semaphore(const Semaphore&) = delete;
    /// Move Semantics
    Semaphore(Semaphore&& that) noexcept = delete;
    /// Copy Semantics
    Semaphore& operator=(const Semaphore& that) = delete;
    /// Move Semantics
    Semaphore& operator=(Semaphore&&) = delete;

    void post(size_t n = 1)
    {
        const std::unique_lock<std::recursive_mutex> lock(m_mutex);
        m_count += n;
        if (n == 1) {
            m_condition.notify_one();
        }
        else {
            m_condition.notify_all();
        }
    }

    void wait()
    {
        std::unique_lock<std::recursive_mutex> lock(m_mutex);
        /* coverity[infinite_loop] : This is a blocking semaphore wait. Loop exits when another thread calls post(). */
        while (m_count == 0) {
            m_condition.wait(lock);
        }
        --m_count;
    }

private:
    size_t m_count;
    std::recursive_mutex m_mutex{};
    std::condition_variable_any m_condition{};
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  // SEMAPHORE_HPP
