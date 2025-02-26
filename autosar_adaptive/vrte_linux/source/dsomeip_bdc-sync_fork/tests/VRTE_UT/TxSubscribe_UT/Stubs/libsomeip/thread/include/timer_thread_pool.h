#ifndef SOMEIP_LIB_TMR_THR_POOL_H
#define SOMEIP_LIB_TMR_THR_POOL_H
#include "ara/core/vector.h"
#include "enumeration_types.h"
#include "timer_thread_impl.h"

#include <iostream>
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
using timer_thread_pool_t = ara::core::Vector<std::shared_ptr<timer_thread_impl>>;

class timer_thread_pool
{
public:
    timer_thread_pool();
    void set_max_size(size_t pool_size);
    std::weak_ptr<timer_thread_impl> get_timer_thread();
    void release_timer_thread(std::weak_ptr<timer_thread_impl>& timer_thread_instance);
    void stop();

    // Stub for resetting thread pool and dispatcher size
    bool is_empty()
    {
        // return true is pool size is reset in stop()
        std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
        return m_timer_thread_pool.empty();
    }

    // Stub for resetting thread pool and dispatcher size
    void reset_pool_size()
    {
        std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
        m_pool_size = 0;
    }

    // TxSubscribe timer related stubs
    void set_release_timer_thread_handler_stub(std::function<void(void)> release_timer_thread_handler);
    std::function<void(void)> m_release_timer_thread_handler;

    timer_thread_pool_t m_timer_thread_pool;
    size_t m_pool_size;
    std::mutex m_timer_thread_pool_mutex;
};

extern timer_thread_pool m_tmr_thr_pool;

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TMR_THR_POOL_H