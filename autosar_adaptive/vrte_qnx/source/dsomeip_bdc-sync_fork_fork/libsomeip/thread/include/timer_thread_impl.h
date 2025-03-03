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

#ifndef SOMEIP_LIB_TMR_THR_IMPL_H
#define SOMEIP_LIB_TMR_THR_IMPL_H

#include "enumeration_types.h"
#include "log_manager.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>
#include <unistd.h>

#ifdef _POSIX_THREADS
#    include <pthread.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Reusable thread implementation class used for timers
 */
class timer_thread_impl : public std::enable_shared_from_this<timer_thread_impl>
{
public:
    /**
     * \brief Constructor
     * \param[in] init_state Initial state of the timer thread
     */
    timer_thread_impl(thread_state init_state);
    /**
     * \brief Destructor
     */
    ~timer_thread_impl();
    // rule of five
    /**
     * \brief This function is deleted
     */
    timer_thread_impl() = delete;
    /**
     * \brief This function is deleted
     */
    timer_thread_impl(const timer_thread_impl&) = delete;
    /**
     * \brief This function is deleted
     */
    timer_thread_impl(timer_thread_impl&&) = delete;
    /**
     * \brief This function is deleted
     */
    timer_thread_impl& operator=(const timer_thread_impl&) = delete;
    /**
     * \brief This function is deleted
     */
    timer_thread_impl& operator=(timer_thread_impl&&) = delete;

    /**
     * \brief initializes timer_thread_impl
     */
    void init();
    /**
     * \brief stop running timer/threads
     */
    void stop();
    /**
     * \brief Resets threads setting to default
     */
    void reset_timer_thread();
    /**
     * \brief Signals the thread to run the set callback
     * \param[in] cbk Function to be called when timer expires
     */
    void start_timer(const std::function<void(void)>& cbk);
    /**
     * \brief Restarts the timer and the invocation of the callback function
     */
    void restart_timer();
    /**
     * \brief Stops the timer and the invocation of the callback function
     */
    void stop_timer();

    /**
     * \brief Sets the interval or delay when executing the callback function
     * \param interval      The interval/delay to be set in microseconds unit
     * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
     */
    void set_timer(const std::chrono::microseconds interval, const bool is_periodic = false);
    /**
     * \brief Sets the interval or delay when executing the callback function
     * \param interval      The interval/delay to be set in milliseconds unit
     * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
     */
    void set_timer(const std::chrono::milliseconds interval, const bool is_periodic = false);
    /**
     * \brief Sets the interval or delay when executing the callback function
     * \param interval      The interval/delay to be set in seconds unit
     * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
     */
    void set_timer(const std::chrono::seconds interval, const bool is_periodic = false);

    /**
     * \brief Returns the remaining time before the invocation of callback
     * \return The remaining time before the invocation of callback in microseconds unit
     */
    uint32_t get_remaining_time();

    /**
     * \brief Checks if the thread's activity is running
     * \return True when the timer and callback is already invoked or started, otherwise False
     */
    bool is_running() const;

    /* RULECHECKER_comment(1, 2, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    bool m_is_success;
    std::atomic<thread_state> m_state;

private:
    void set_callback(const std::function<void(void)>& cbk);
    void set_timer_interval(const std::chrono::microseconds interval);

    std::chrono::microseconds get_timer_interval();
    std::function<void(void)> get_callback();

    std::function<void(void)> m_cbk;

    std::atomic<bool> m_destroy;
    std::atomic<bool> m_is_periodic;
    std::atomic<bool> m_running;
    std::atomic<bool> m_stop;
    std::atomic<bool> m_restart;
    std::chrono::microseconds m_interval;
    std::atomic<uint32_t> m_start_pt;
    std::shared_ptr<std::thread> m_instance{};

    std::mutex m_run_cv_mutex{};
    std::mutex m_restart_cv_mutex{};
    std::mutex m_cbk_mutex{};
    std::mutex m_interval_mutex{};

    std::condition_variable m_run_cv{};
    std::condition_variable m_restart_cv{};
    static int thread_counter;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TMR_THR_IMPL_H
