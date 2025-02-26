#include "timer_thread_pool.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
timer_thread_pool::timer_thread_pool() : m_pool_size(0)
{
}

void timer_thread_pool::set_max_size(size_t pool_size)
{
    if (m_pool_size == 0)
    {
        m_pool_size = pool_size;
        for (size_t pool_itr = 0; pool_itr < pool_size; pool_itr++)
        {
            try
            {
                m_timer_thread_pool.emplace(m_timer_thread_pool.end(),
                                            std::make_shared<timer_thread_impl>(thread_state::E_AVAILABLE));
            }
            catch (const std::exception& e)
            {
                std::cout << "exception occurred in timer_thread_pool::set_max_size { exception:" << e.what() << "}"
                          << std::endl;
            }
        }
    }
}

void timer_thread_pool::stop()
{
    std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
    if (m_timer_thread_pool.size() > 0)
    {
        for (auto& timer : m_timer_thread_pool)
        {
            timer->stop();
        }
        m_timer_thread_pool.clear();
    }
    m_pool_size = 0;
}

std::weak_ptr<timer_thread_impl> timer_thread_pool::get_timer_thread()
{
    std::weak_ptr<timer_thread_impl> ret_ptr;
    std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
    if (!m_timer_thread_pool.empty())
    {
        timer_thread_pool_t::iterator pool_it;
        for (pool_it = m_timer_thread_pool.begin(); pool_it != m_timer_thread_pool.end(); ++pool_it)
        {
            if ((*pool_it)->m_state.load(std::memory_order_acquire) == thread_state::E_AVAILABLE)
            {
                (*pool_it)->m_state.store(thread_state::E_IN_USE, std::memory_order_release);
                (*pool_it)->init();
                ret_ptr = *pool_it;
                break;
            }
        }
    }

    return ret_ptr;
}

void timer_thread_pool::release_timer_thread(std::weak_ptr<timer_thread_impl>& timer_thread_instance)
{
    if (m_release_timer_thread_handler)
    {
        m_release_timer_thread_handler();
    }
    std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
    timer_thread_pool_t::iterator pool_it;
    std::shared_ptr<timer_thread_impl> release_timer_ptr{timer_thread_instance.lock()};
    for (pool_it = m_timer_thread_pool.begin(); pool_it != m_timer_thread_pool.end(); ++pool_it)
    {
        if ((*pool_it) == release_timer_ptr)
        {
            if (((*pool_it)->m_state.load(std::memory_order_acquire) == thread_state::E_IN_USE)
                && (*pool_it)->is_running())
            {
                (*pool_it)->m_state.store(thread_state::E_FOR_RETURN, std::memory_order_release);
            }
            else if ((*pool_it)->m_state.load(std::memory_order_acquire) != thread_state::E_FOR_RETURN)
            {
                (*pool_it)->reset_timer_thread();
            }

            break;
        }
    }
}

void timer_thread_pool::set_release_timer_thread_handler_stub(std::function<void(void)> release_timer_thread_handler)
{
    m_release_timer_thread_handler = release_timer_thread_handler;
}

} // namespace someip
} // namespace com
} // namespace ara