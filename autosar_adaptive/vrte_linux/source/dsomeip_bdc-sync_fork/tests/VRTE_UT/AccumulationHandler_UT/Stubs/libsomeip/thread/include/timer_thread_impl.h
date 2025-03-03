#ifndef SOMEIP_LIB_TMR_THR_IMPL_H
#define SOMEIP_LIB_TMR_THR_IMPL_H

#include "defines.h"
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

#define D_ONE_MS static_cast<uint32_t>(0x1)
#define D_TEN_MS static_cast<uint32_t>(0xA)
#define D_TWENTY_MS static_cast<uint32_t>(0x14)
#define D_ONE_HUNDRED_MS static_cast<uint32_t>(0x64)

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

    uint32_t get_remaining_time();

    bool is_running();

    static void register_set_timer_stub(std::function<void(uint32_t)> handler);
    static void register_stop_timer_stub(std::function<void(void)> handler);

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
    std::shared_ptr<std::thread> m_instance;

    std::mutex m_run_cv_mutex;
    std::mutex m_restart_cv_mutex;
    std::mutex m_cbk_mutex;
    std::mutex m_interval_mutex;

    std::condition_variable m_run_cv;
    std::condition_variable m_restart_cv;
    static std::function<void(uint32_t)> m_timer_handler;
    static std::function<void(void)> m_stop_timer_handler;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TMR_THR_IMPL_H