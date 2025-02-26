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

namespace ara
{
namespace com
{
namespace someip
{
class timer_thread_impl : public std::enable_shared_from_this<timer_thread_impl>
{
public:
    timer_thread_impl(thread_state init_state);
    ~timer_thread_impl();

    void init();
    void stop();
    void reset_timer_thread();

    void start_timer(const std::function<void(void)>& cbk);
    void restart_timer();
    void stop_timer();

    void set_timer(const std::chrono::microseconds interval, const bool is_periodic = false);
    void set_timer(const std::chrono::milliseconds interval, const bool is_periodic = false);
    void set_timer(const std::chrono::seconds interval, const bool is_periodic = false);

    bool is_running();

    static void reset_instance_stub(std::function<void(void)> cbk);
    static void set_start_timer_handler_stub(std::function<void(void)> start_timer_handler);
    void set_stop_timer_handler_stub(std::function<void(void)> stop_timer_handler);
    void set_restart_timer_handler_stub(std::function<void(void)> restart_timer_handler);

    void set_callback(const std::function<void(void)>& cbk);
    void set_timer_interval(const std::chrono::microseconds interval);

    std::function<void(void)> get_callback();
    std::chrono::microseconds get_timer_interval();

    std::atomic<thread_state> m_state;
    static std::function<void(void)> m_reset_handler;
    static std::function<void(void)> m_start_timer_handler;
    std::function<void(void)> m_stop_timer_handler;
    std::function<void(void)> m_restart_timer_handler;

    std::function<void(void)> m_cbk;

    std::atomic<bool> m_destroy;
    std::atomic<bool> m_is_periodic;
    std::atomic<bool> m_running;
    std::atomic<bool> m_stop;
    std::atomic<bool> m_restart;
    std::chrono::microseconds m_interval;
    std::shared_ptr<std::thread> m_instance;

    std::mutex m_run_cv_mutex;
    std::mutex m_restart_cv_mutex;
    std::mutex m_cbk_mutex;
    std::mutex m_interval_mutex;

    std::condition_variable m_run_cv;
    std::condition_variable m_restart_cv;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TMR_THR_IMPL_H