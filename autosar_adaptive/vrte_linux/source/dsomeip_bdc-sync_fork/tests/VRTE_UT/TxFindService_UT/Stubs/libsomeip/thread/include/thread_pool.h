#ifndef SOMEIP_THREAD_POOL_H
#define SOMEIP_THREAD_POOL_H
#include "ara/core/vector.h"
#include "thread_impl.h"

#include <atomic>
#include <condition_variable>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <thread>

#include <queue>

namespace ara
{
namespace com
{
namespace someip
{
using thread_pool_t = ara::core::Vector<std::shared_ptr<thread_impl>>;

enum class thread_pool_mode : uint8_t
{
    DEFAULT               = 0x00,
    CLOSE_CONN_TCP_SERVER = 0x01
};

class thread_pool : public std::enable_shared_from_this<thread_pool>
{
public:
    thread_pool();
    std::weak_ptr<thread_impl> get_thread();
    std::weak_ptr<thread_impl> get_dispatcher();
    void set_max_size(size_t thread_pool_size, size_t dispatcher_pool_size = 0U);
    void stop();

    // Stub for resetting thread pool and dispatcher size
    void reset_pool_size()
    {
        m_thread_pool_size     = 0;
        m_dispatcher_pool_size = 0;
    };

    size_t get_thread_pool_size()
    {
        std::lock_guard<std::mutex> thread_lock(m_thread_pool_mutex);
        return m_thread_pool.size();
    }

    bool is_empty()
    {
        std::lock_guard<std::mutex> thread_lock(m_thread_pool_mutex);
        return m_thread_pool.empty();
    }

    // Stubs for controlling thread pool based on mode which was set
    void set_run_cbk(std::function<void(void)> cbk)
    {
        m_run_cbk = cbk;
    };
    void set_run_mode(thread_pool_mode mode)
    {
        m_run_mode = mode;
    };

    uint8_t m_run_count;

private:
    thread_pool_t m_thread_pool;
    thread_pool_t m_dispatcher_pool;
    size_t m_thread_pool_size;
    size_t m_dispatcher_pool_size;
    bool m_stop_thread_pool;

    std::mutex m_thread_pool_mutex;
    std::mutex m_dispatcher_pool_mutex;
    std::mutex m_available_mutex;
    std::condition_variable m_available_cv;

    thread_pool_mode m_run_mode;

    // Callback which will be called depending on current run mode
    std::function<void(void)> m_run_cbk;
};

extern thread_pool m_thr_pool;

} // namespace someip
} // namespace com
} // namespace ara

#endif