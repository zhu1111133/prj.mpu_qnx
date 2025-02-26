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

#include "timer_thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 * \param[in] init_state Initial state of the timer thread
 */
timer_thread_impl::timer_thread_impl(thread_state init_state)
    : m_is_success(false),
      m_state(init_state),
      m_cbk(nullptr),
      m_destroy(false),
      m_is_periodic(false),
      m_running(false),
      m_stop(false),
      m_restart(false),
      m_interval(std::chrono::microseconds(0)),
      m_start_pt(0)
{
}

/**
 * \brief Destructor
 */
timer_thread_impl::~timer_thread_impl()
{
    stop();
}

/**
 * \brief initializes timer_thread_impl
 */
void timer_thread_impl::init()
{
    try
    {
        auto weak_ptr_self = std::weak_ptr<timer_thread_impl>(shared_from_this());
        m_instance         = std::make_shared<std::thread>([weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            while ((weak_ptr_self_copy) && (!weak_ptr_self_copy->m_destroy))
            {
                // Mutex is used for the condition variable only
                // Condition variable is used to wait until m_running is true before starting the timer
                // or m_destroy is true to stop/destroy the thread
                std::unique_lock<std::mutex> run_lk(weak_ptr_self_copy->m_run_cv_mutex);
                weak_ptr_self_copy->m_run_cv.wait(run_lk, [weak_ptr_self_copy]() {
                    bool ret = true;
                    if (weak_ptr_self_copy)
                    {
                        ret = (weak_ptr_self_copy->m_running || weak_ptr_self_copy->m_destroy);
                    }
                    else
                    {
                        LOG_DEBUG("could not proceed active timer condition wait() : thread_impl object "
                                          "already expired")
                    }
                    return ret;
                });

                if ((weak_ptr_self_copy) && (weak_ptr_self_copy->m_running.load(std::memory_order_acquire)))
                {
                    run_lk.unlock();

                    while ((weak_ptr_self_copy) && (!weak_ptr_self_copy->m_stop))
                    {
                        // Mutex is used for the condition variable only
                        // Condition variable is used to wait until the specified timeout before invoking the callback
                        // or m_restart is true to restart the timer
                        // or m_running is false to stop the timer
                        std::unique_lock<std::mutex> restart_lk(weak_ptr_self_copy->m_restart_cv_mutex);
                        auto now                       = std::chrono::steady_clock::now();
                        weak_ptr_self_copy->m_start_pt = static_cast<uint32_t>(
                            std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count());

                        static_cast<void>(weak_ptr_self_copy->m_restart_cv.wait_until(
                            restart_lk, (now + weak_ptr_self_copy->get_timer_interval()), [weak_ptr_self_copy]() {
                                bool ret = true;
                                if (weak_ptr_self_copy)
                                {
                                    ret = (weak_ptr_self_copy->m_restart || weak_ptr_self_copy->m_stop);
                                }
                                else
                                {
                                    LOG_DEBUG(
                                        "could not proceed timer restart wait_until() : thread_impl object already "
                                                "expired")
                                }
                                return ret;
                            }));

                        if (weak_ptr_self_copy == nullptr)
                        {
                            break;
                        }

                        if (weak_ptr_self_copy->m_stop)
                        {
                            break;
                        }

                        if (weak_ptr_self_copy->m_restart)
                        {
                            weak_ptr_self_copy->m_restart = false;
                            continue;
                        }

                        restart_lk.unlock();

                        if (weak_ptr_self_copy->get_callback())
                        {
                            weak_ptr_self_copy->m_cbk();
                        }

                        if (!weak_ptr_self_copy->m_is_periodic)
                        {
                            break;
                        }
                    }

                    if (weak_ptr_self_copy)
                    {
                        run_lk.lock();
                        weak_ptr_self_copy->m_running.store(false, std::memory_order_release);

                        if (weak_ptr_self_copy->m_state.load(std::memory_order_acquire) == thread_state::E_FOR_RETURN)
                        {
                            run_lk.unlock();
                            weak_ptr_self_copy->reset_timer_thread();
                        }
                        else
                        {
                            weak_ptr_self_copy->set_callback(nullptr);
                        }
                    }
                }
            }
        });
#ifdef _POSIX_THREADS
        // move m_instance from shared_ptr to std::thread
        std::thread thread_converted = std::move(*m_instance.get());
        // name the thread
        pthread_t temp_thread   = thread_converted.native_handle();
        std::string thread_name = "timer_th" + std::to_string(thread_counter);
        thread_counter += 1;
        if (thread_counter > 100)
        {
            thread_counter = 0;
        }
        (void)pthread_setname_np(temp_thread, thread_name.c_str());
        // move back to shared_ptr
        m_instance = std::make_shared<std::thread>(std::move(thread_converted));
#endif
        m_is_success = true;
    }
    catch (const std::exception& e)
    {
        m_is_success = false;
        LOG_ERROR("could not initialize timer thread instance: exception occurred { exception:" << e.what() << "}")
    }
}

/**
 * \brief stop running timer/threads
 */
void timer_thread_impl::stop()
{
    if (!m_destroy)
    {
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            // stop running timer
            m_stop = true;
        }
        m_restart_cv.notify_one();
        {
            std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
            // stop m_instance loop
            m_destroy = true;
        }
        m_run_cv.notify_one();

        if (m_instance)
        {
            while (!m_instance->joinable())
            {
                std::this_thread::yield();
            }
            m_instance->join();
        }
    }
}

/**
 * \brief Set callback function to be invoked when timer expired
 * \param[in] cbk Function to be called when timer expires
 */
void timer_thread_impl::set_callback(const std::function<void(void)>& cbk)
{
    std::lock_guard<std::mutex> lock(m_cbk_mutex);
    m_cbk = cbk;
}

/**
 * \brief Set timer interval in microseconds unit
 * \param[in] The interval/delay to be set in microseconds unit
 */
void timer_thread_impl::set_timer_interval(const std::chrono::microseconds interval)
{
    std::lock_guard<std::mutex> lock(m_interval_mutex);
    m_interval = interval;
}

/**
 * \brief Get callback function to be invoked when timer expired
 * \return cbk Function to be called when timer expires
 */
std::function<void(void)> timer_thread_impl::get_callback()
{
    std::lock_guard<std::mutex> lock(m_cbk_mutex);
    return m_cbk;
}

/**
 * \brief Get timer interval in microseconds unit
 * \return The interval/delay  in microseconds unit
 */
std::chrono::microseconds timer_thread_impl::get_timer_interval()
{
    std::lock_guard<std::mutex> lock(m_interval_mutex);
    return m_interval;
}

/**
 * \brief Signals the thread to run the set callback
 * \param[in] cbk Function to be called when timer expires
 */
void timer_thread_impl::start_timer(const std::function<void(void)>& cbk)
{
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (!m_running.load(std::memory_order_acquire))
    {
        m_running.store(true, std::memory_order_release);
        run_lk.unlock();
        set_callback(cbk);
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_stop    = false;
            m_restart = false;
        }
        m_start_pt = 0U;
        m_run_cv.notify_one();
    }
    else
    {
        run_lk.unlock();
        LOG_DEBUG("starting timer failed : timer already running")
    }
}

/**
 * \brief Resets threads setting to default
 *
 */
void timer_thread_impl::reset_timer_thread()
{
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (!m_running.load(std::memory_order_acquire))
    {
        run_lk.unlock();
        set_callback(nullptr);
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_stop    = false;
            m_restart = false;
        }
        m_start_pt = 0U;
        set_timer_interval(std::chrono::microseconds(0));
        m_state.store(thread_state::E_AVAILABLE, std::memory_order_release);
    }
    else
    {
        run_lk.unlock();
        LOG_DEBUG("resetting timer failed : timer already running")
    }
}

/**
 * \brief Sets the interval or delay when executing the callback function
 *
 * \param interval      The interval/delay to be set in microseconds unit
 * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
 */
void timer_thread_impl::set_timer(const std::chrono::microseconds interval, const bool is_periodic)
{
    if (interval.count() <= 0)
    {
        LOG_DEBUG("setting timer failed : interval is invalid { interval:" << interval.count() << "}")
    }
    else
    {
        set_timer_interval(interval);
        m_is_periodic = is_periodic;
    }
}

/**
 * \brief Sets the interval or delay when executing the callback function
 *
 * \param interval      The interval/delay to be set in milliseconds unit
 * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
 */
void timer_thread_impl::set_timer(const std::chrono::milliseconds interval, const bool is_periodic)
{
    set_timer(std::chrono::duration_cast<std::chrono::microseconds>(interval), is_periodic);
}

/**
 * \brief Sets the interval or delay when executing the callback function
 *
 * \param interval      The interval/delay to be set in seconds unit
 * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
 */
void timer_thread_impl::set_timer(const std::chrono::seconds interval, const bool is_periodic)
{
    set_timer(std::chrono::duration_cast<std::chrono::microseconds>(interval), is_periodic);
}

/**
 * \brief Stops the timer and the invocation of the callback function
 */
void timer_thread_impl::stop_timer()
{
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (m_running.load(std::memory_order_acquire))
    {
        run_lk.unlock();
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_stop = true;
        }
        m_restart_cv.notify_one();
    }
    else
    {
        run_lk.unlock();
        LOG_DEBUG("stopping timer failed : timer is not running")
    }
}

/**
 * \brief Restarts the timer and the invocation of the callback function
 */
void timer_thread_impl::restart_timer()
{
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (m_running.load(std::memory_order_acquire))
    {
        run_lk.unlock();
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_restart = true;
        }
        m_restart_cv.notify_one();
    }
    else
    {
        run_lk.unlock();
        LOG_DEBUG("restarting timer failed : timer is not running")
    }
}

/**
 * \brief Returns the remaining time before the invocation of callback
 *
 * \return The remaining time before the invocation of callback in microseconds unit
 */
uint32_t timer_thread_impl::get_remaining_time()
{
    uint32_t time_remaining = 0U;
    uint32_t now            = static_cast<uint32_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count());
    time_remaining = (now - m_start_pt);
    if (get_timer_interval().count() > static_cast<int64_t>(time_remaining))
    {
        return static_cast<uint32_t>(get_timer_interval().count()) - time_remaining;
    }
    else
    {
        return 0U;
    }
}

/**
 * \brief Checks if the thread's activity is running
 *
 * \return True when the timer and callback is already invoked or started, otherwise False
 */
bool timer_thread_impl::is_running() const
{
    return (m_running.load(std::memory_order_acquire));
}

int timer_thread_impl::thread_counter = 0;
} // namespace someip
} // namespace com
} // namespace ara
