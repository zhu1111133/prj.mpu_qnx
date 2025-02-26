//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "timer_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
timer_manager::timer_manager() noexcept : m_stopped(false), m_initialized(false), m_timer_ids{}
{
    m_timer_ids.fill(0UL);
}

/**
 * \brief Destructor
 */
timer_manager::~timer_manager()
{
}

/**
 * \brief Initializes the timer class by starting the timer thread.
 */
void timer_manager::init()
{
    if (!m_initialized.exchange(true))
    {
        m_thread = std::thread([&]() { run_thread(); });
    }
    else
    {
        LOG_DEBUG("could not start timer manager: already running")
    }
}

/**
 * \brief Clear all existing timers threads in timer map.
 */
void timer_manager::stop()
{
    {
        std::lock_guard<std::mutex> lock(m_timer_map_mutex);
        m_stopped.store(true, std::memory_order_release);
        m_timer_map_cv.notify_one();
        m_timer_map.clear();
    }
    while (!m_thread.joinable())
    {
        std::this_thread::yield();
    }
    m_thread.join();
}

/**
 * \brief Responsible for monitoring timers running, invoking callback after they have expired,
 *        and deleting timer information associated with expired timers.
 */
void timer_manager::run_thread()
{
#ifdef _POSIX_THREADS
    pthread_t manager_thread = pthread_self();
    (void)pthread_setname_np(manager_thread, "tmanager_thread");
#endif
    while (!m_stopped.load(std::memory_order_acquire))
    {
        std::unique_lock<std::mutex> lock(m_timer_map_mutex);
        m_timer_map_cv.wait(lock, [this]() {
            return ((m_stopped.load(std::memory_order_acquire)) || (!m_timer_map.empty()));
        });

        if (!m_stopped.load(std::memory_order_acquire))
        {
            const uint64_t current_key{m_timer_map.begin()->first};
            const uint64_t current_time{get_current_time()};
            if (current_key > current_time)
            {
                static_cast<void>(
                    m_timer_map_cv.wait_for(lock,
                                            std::chrono::microseconds(m_timer_map.begin()->first - current_time),
                                            [this, &current_key]() {
                                                return ((m_stopped.load(std::memory_order_acquire))
                                                        || ((m_timer_map.begin() != m_timer_map.end())
                                                            && (m_timer_map.begin()->first != current_key)));
                                            }));
            }
        }

        if (m_stopped.load(std::memory_order_acquire))
        {
            break;
        }

        if ((m_timer_map.begin() != m_timer_map.end()) && (m_timer_map.begin()->first <= get_current_time()))
        {
            const uint64_t current_timeout = m_timer_map.begin()->first;
            auto head_timer                = m_timer_map.begin()->second.begin();
            while ((m_timer_map.begin() != m_timer_map.end()) && (head_timer != m_timer_map.begin()->second.end()))
            {
                if ((head_timer->second != nullptr) && (head_timer->second->callback != nullptr))
                {
                    lock.unlock();
                    head_timer->second->callback();
                    lock.lock();
                }
                if ((!m_timer_map.empty()) && (head_timer->second != nullptr)
                    && ((head_timer->second->is_periodic) && (!head_timer->second->is_stopped)))
                {
                    const uint64_t timeout_key{get_current_time() + head_timer->second->duration};
                    static_cast<void>(m_timer_map[timeout_key].emplace(head_timer->first, head_timer->second));
                }
                else
                {
                    release_id(head_timer->first);
                }

                if ((m_timer_map.begin() != m_timer_map.end()) && (!m_timer_map.begin()->second.empty()))
                {
                    head_timer = m_timer_map.begin()->second.erase(head_timer);
                }
            }
            if (m_timer_map.find(current_timeout) != m_timer_map.end())
            {
                static_cast<void>(m_timer_map.erase(current_timeout));
            }
        }
    }
}

/**
 * \brief Interface to start a timer which will invoke a callback upon expiration.
 * \param[in] duration Duration of the timer
 * \param[in] cbk Callback function to be invoked upon timer expiration
 * \param[in] is_periodic Determines whether timer is periodic or not
 * \param[in] name Name of the started timer
 * \return 2 byte unsigned integer which represents the timer
 */
uint16_t timer_manager::start(const std::chrono::seconds duration,
                              const std::function<void(void)>& cbk,
                              const bool is_periodic,
                              const ara::core::String& name) noexcept
{
    return start(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(duration).count()),
                 cbk,
                 is_periodic,
                 name);
}

/**
 * \brief Interface to start a timer which will invoke a callback upon expiration.
 * \param[in] duration Duration of the timer
 * \param[in] cbk Callback function to be invoked upon timer expiration
 * \param[in] is_periodic Determines whether timer is periodic or not
 * \param[in] name Name of the started timer
 * \return 2 byte unsigned integer which represents the timer
 */
uint16_t timer_manager::start(const std::chrono::milliseconds duration,
                              const std::function<void(void)>& cbk,
                              const bool is_periodic,
                              const ara::core::String& name) noexcept
{
    return start(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(duration).count()),
                 cbk,
                 is_periodic,
                 name);
}

/**
 * \brief Interface to start a timer which will invoke a callback upon expiration.
 * \param[in] duration Duration of the timer
 * \param[in] cbk Callback function to be invoked upon timer expiration
 * \param[in] is_periodic Determines whether timer is periodic or not
 * \param[in] name Name of the started timer
 * \return 2 byte unsigned integer which represents the timer
 */
uint16_t timer_manager::start(const std::chrono::microseconds duration,
                              const std::function<void(void)>& cbk,
                              const bool is_periodic,
                              const ara::core::String& name) noexcept
{
    return start(static_cast<uint64_t>(duration.count()), cbk, is_periodic, name);
}

/**
 * \brief Starts a timer which will invoke a callback upon expiration.
 * \param[in] duration Duration of the timer
 * \param[in] cbk Callback function to be invoked upon timer expiration
 * \param[in] is_periodic Determines whether timer is periodic or not
 * \param[in] name Name of the started timer
 * \return 2 byte unsigned integer which represents the timer
 */
uint16_t timer_manager::start(const uint64_t micro_duration,
                              const std::function<void(void)>& cbk,
                              const bool is_periodic,
                              const ara::core::String& name)
{
    uint16_t timer_id{validate_timer(micro_duration, name, cbk)};
    if (timer_id > 0U)
    {
        std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
        timer_instance->name        = name;
        timer_instance->duration    = static_cast<uint32_t>(micro_duration & 0xFFFFFFFF);
        timer_instance->callback    = cbk;
        timer_instance->is_periodic = is_periodic;

        std::unique_lock<std::mutex> lock(m_timer_map_mutex);
        /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        const uint64_t previous_first_key{(!m_timer_map.empty() ? m_timer_map.begin()->first : 0U)};
        const uint64_t current_time{get_current_time()};
        static_cast<void>(m_timer_map[current_time + micro_duration].emplace(timer_id, timer_instance));
        LOG_TRACE("successfully started timer"
                  << "{ name: " << name << ", "
                  << "id: " << timer_id << " }")

        if (m_timer_map.begin()->first != previous_first_key)
        {
            lock.unlock();
            m_timer_map_cv.notify_one();
        }
    }
    else
    {
        LOG_DEBUG("could not start timer : no unique timer id available"
                  << " { "
                  << "name: " << name << " }")
    }

    return timer_id;
}

/**
 * \brief Stops a timer which is currently running.
 * \param[in] timer_id ID of the timer
 * \return True if timer was successfully stopped, False otherwises
 */
bool timer_manager::stop(const uint16_t timer_id)
{
    bool is_success{false};

    std::lock_guard<std::mutex> lock(m_timer_map_mutex);
    auto itr_timer = m_timer_map.begin();
    while (itr_timer != m_timer_map.end())
    {
        if (itr_timer->second.count(timer_id) > 0U)
        {
            const uint64_t current_time{get_current_time()};

            if (itr_timer->second[timer_id] == nullptr)
            {
                LOG_DEBUG("could not stop timer : timer information is null"
                          << "id: " << timer_id << " }")
                delete_info(itr_timer->first, timer_id);
            }
            else
            {
                ara::core::String timer_name{itr_timer->second[timer_id]->name};
                if (itr_timer->first <= current_time)
                {
                    if (!itr_timer->second[timer_id]->is_periodic)
                    {
                        LOG_DEBUG("could not stop timer : timer has already expired"
                                  << "{ name: " << timer_name << ", "
                                  << "id: " << timer_id << " }")
                    }
                    else
                    {
                        itr_timer->second[timer_id]->is_stopped = true;
                        is_success                              = true;
                    }
                }
                else
                {
                    delete_info(itr_timer->first, timer_id);
                    is_success = true;
                }

                if (is_success)
                {
                    LOG_TRACE("Successfully stopped timer"
                              << "{ name: " << timer_name << ", "
                              << "id: " << timer_id << " }")
                }
            }

            break;
        }
        ++itr_timer;
    }

    if (itr_timer == m_timer_map.end())
    {
        LOG_DEBUG("could not stop timer : timer does not exist"
                  << "id: " << timer_id << " }")
    }

    return is_success;
}

/**
 * \brief Restarts a timer which is currently running.
 * \param[in] timer_id ID of the timer
 * \return True if timer was successfully restarted, False otherwise
 */
bool timer_manager::restart(const uint16_t timer_id)
{
    bool is_success{false};

    std::lock_guard<std::mutex> lock(m_timer_map_mutex);
    auto itr_timer = m_timer_map.begin();
    while (itr_timer != m_timer_map.end())
    {
        if (itr_timer->second.count(timer_id) > 0U)
        {
            if (itr_timer->second[timer_id] == nullptr)
            {
                LOG_DEBUG("could not restart timer : timer information is null"
                          << "id: " << timer_id << " }")
                delete_info(itr_timer->first, timer_id);
            }
            else
            {
                ara::core::String timer_name{itr_timer->second[timer_id]->name};
                if (itr_timer->first <= get_current_time())
                {
                    if (!itr_timer->second[timer_id]->is_periodic)
                    {
                        LOG_DEBUG("could not restart timer : timer has already expired"
                                  << "{ name: " << timer_name << ", "
                                  << "id: " << timer_id << " }")
                    }
                    else
                    {
                        LOG_DEBUG("could not restart timer : callback is being invoked"
                                  << "{ name: " << timer_name << ", "
                                  << "id: " << timer_id << " }")
                    }
                }
                else
                {
                    const auto max_runtime{std::chrono::nanoseconds(std::chrono::steady_clock::duration::max().count())};
                    const uint64_t current_time{get_current_time()};
                    const auto available_runtime{
                        static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(max_runtime).count())
                        - current_time};
                    if ((available_runtime > 0U) && (available_runtime > itr_timer->second[timer_id]->duration))
                    {
                        static_cast<void>(m_timer_map[current_time + itr_timer->second[timer_id]->duration]
                                              .emplace(timer_id, itr_timer->second[timer_id]));
                        delete_info(itr_timer->first, timer_id, false);
                        is_success = true;

                        LOG_TRACE("Successfully restarted timer"
                                  << "{ name: " << timer_name << ", "
                                  << "id: " << timer_id << " }")
                    }
                    else
                    {
                        LOG_DEBUG("could not restart timer : possible buffer overflow encountered"
                                  << "{ name: " << timer_name << ", "
                                  << "id: " << timer_id << " }")
                        delete_info(itr_timer->first, timer_id);
                    }
                }
            }
            break;
        }
        ++itr_timer;
    }

    if (itr_timer == m_timer_map.end())
    {
        LOG_DEBUG("could not restart timer : timer does not exist"
                  << "id: " << timer_id << " }")
    }

    return is_success;
}

/**
 * \brief Deletes the timer information from the timer map.
 * \param[in] timeout_key Value of a certain point in time where a timer is expected to expire
 * \param[in] timer_id ID of the timer
 * \param[in] is_stopped Determines whether the timer was stopped or restarted
 */
void timer_manager::delete_info(const uint64_t timeout_key, const uint16_t timer_id, const bool is_stopped)
{
    const uint64_t previous_first_key{m_timer_map.begin()->first};
    static_cast<void>(m_timer_map[timeout_key].erase(timer_id));
    if (m_timer_map[timeout_key].empty())
    {
        static_cast<void>(m_timer_map.erase(timeout_key));
        if (is_stopped)
        {
            release_id(timer_id);
        }

        if ((m_timer_map.begin() == m_timer_map.end()) || (previous_first_key != m_timer_map.begin()->first))
        {
            m_timer_map_cv.notify_one();
        }
    }
}

/**
 * \brief Retrieves the current time in microseconds format.
 * \return 8 byte unsigned integer representing current time
 */
uint64_t timer_manager::get_current_time() noexcept
{
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count());
}

/**
 * \brief Retrieves a timer ID which is not used by any running timer.
 * \return unique timer ID
 */
uint16_t timer_manager::get_id()
{
    const uint8_t TIMER_ID_IDX_BIT_COUNT      = 64U;
    const uint8_t TIMER_ID_LAST_IDX_BIT_COUNT = 63U;
    uint16_t timer_id{0U};
    // Iterate through the timer ID array and check if there is an available timer
    // Each index of an array represents 64 timer IDs (1 ID per bit)
    std::lock_guard<std::mutex> lock(m_id_mutex);
    for (size_t id_idx = 0U; id_idx < TIMER_ID_ARRAY_SIZE; id_idx++)
    {
        if (m_timer_ids[id_idx] < std::numeric_limits<uint64_t>::max())
        {
            // Last index of the array is an exception and will only hold 63 timer IDs
            // Iterate through each bit and check if there is an available timer ID
            /* RULECHECKER_comment(1, 2, check_conditional_as_sub_expression, "since this is not sub expression", false) */
            const uint8_t bit_limit{id_idx != (TIMER_ID_ARRAY_SIZE - 1U) ? TIMER_ID_IDX_BIT_COUNT
                                                                         : TIMER_ID_LAST_IDX_BIT_COUNT};
            for (uint8_t bit_pos = 0U; bit_pos < bit_limit; bit_pos++)
            {
                // If the bit value is 0, get timer ID and set bit to 1
                if ((m_timer_ids[id_idx] & (static_cast<uint64_t>(1) << bit_pos)) == 0U)
                {
                    m_timer_ids[id_idx] ^= (static_cast<uint64_t>(1) << bit_pos);
                    timer_id = static_cast<uint16_t>((id_idx * TIMER_ID_IDX_BIT_COUNT)
                                                     + (static_cast<size_t>(bit_pos) + 1U));
                    break;
                }
            }

            if (timer_id > 0U)
            {
                break;
            }
        }
    }

    return timer_id;
}

/**
 * \brief Releases the timer ID to be reused by other timers.
 * \param[in] timer_id ID of the timer
 */
void timer_manager::release_id(const uint16_t timer_id)
{
    const uint8_t TIMER_ID_IDX_BIT_COUNT = 64U;
    // Release the timer id by setting 0 on its bit position on the 64-bit value of 1 to 1024
    std::lock_guard<std::mutex> lock(m_id_mutex);
    m_timer_ids[(static_cast<size_t>(timer_id) / TIMER_ID_IDX_BIT_COUNT)] &= ~(
        1UL << ((timer_id - 1U) % TIMER_ID_IDX_BIT_COUNT));
}

/**
 * \brief Validates timer information.
 * \param[in] micro_duration Duration of the timer
 * \param[in] name Name of the started timer
 * \param[in] cbk Callback function to be invoked upon timer expiration
 * \return 2 byte unsigned integer which represents the timer
 */
uint16_t timer_manager::validate_timer(const uint64_t micro_duration,
                                       const ara::core::String& name,
                                       const std::function<void(void)>& cbk)
{
    const uint32_t MAX_TIMER_DURATION_VALUE = 16777214U;
    const auto MAX_TIMER_DURATION           = std::chrono::seconds(MAX_TIMER_DURATION_VALUE);

    uint16_t timer_id{0U};
    bool is_valid{true};
    if (cbk == nullptr)
    {
        is_valid = false;
        LOG_DEBUG("could not start timer : cbk is nullptr"
                  << "{ name: " << name << " }")
    }
    if ((is_valid)
        && ((std::chrono::microseconds(micro_duration) <= std::chrono::seconds(0))
            || (std::chrono::microseconds(micro_duration) > MAX_TIMER_DURATION)))
    {
        is_valid = false;
        LOG_DEBUG("could not start timer : duration is invalid"
                  << "{ name: " << name << " }")
    }

    const auto max_runtime{std::chrono::nanoseconds(std::chrono::steady_clock::duration::max().count())};
    const auto available_runtime{
        static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(max_runtime).count())
        - get_current_time()};
    if ((is_valid) && ((available_runtime <= 0U) && (available_runtime <= micro_duration)))
    {
        is_valid = false;
        LOG_DEBUG("could not start timer : possible buffer overflow encountered"
                  << " { name: " << name << " }")
    }
    if (is_valid)
    {
        timer_id = get_id();
    }

    return timer_id;
}

} // namespace someip
} // namespace com
} // namespace ara
