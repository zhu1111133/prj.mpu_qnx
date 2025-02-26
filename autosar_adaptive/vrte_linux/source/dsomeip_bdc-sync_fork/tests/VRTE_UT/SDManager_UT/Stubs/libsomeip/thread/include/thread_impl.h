#ifndef SOMEIP_THREAD_IMPL_H
#define SOMEIP_THREAD_IMPL_H
#include "enumeration_types.h"
#include "log_manager.h"

#include <atomic>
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
class thread_impl : public std::enable_shared_from_this<thread_impl>
{
public:
    thread_impl(thread_state init_state);
    ~thread_impl();
    void init();
    void init(std::condition_variable& available_cv);
    void stop();
    void run(const std::function<void(void)>& cbk);

    bool m_is_success;
    std::atomic<thread_state> m_state;

private:
    void set_callback(const std::function<void(void)>& cbk);
    std::function<void(void)> get_callback();

    std::shared_ptr<std::thread> m_instance;
    std::function<void(void)> m_cbk;
    std::mutex m_run_mutex;
    std::mutex m_cbk_mutex;
    std::condition_variable m_run_cv;

    std::atomic_bool m_running;
    std::atomic_bool m_stopped;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
