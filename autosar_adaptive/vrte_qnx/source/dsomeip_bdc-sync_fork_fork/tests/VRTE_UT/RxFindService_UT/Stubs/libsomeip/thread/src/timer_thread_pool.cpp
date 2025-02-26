#include "timer_thread_pool.h"

#include <exception>


namespace ara
{
namespace com
{
namespace someip
{
extern bool m_release_invoked;

timer_thread_pool::timer_thread_pool() : m_pool_size(0)
{
}

void timer_thread_pool::set_max_size(size_t pool_size)
{
    if (m_pool_size == 0)
    {
        m_pool_size = pool_size;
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
    bool is_available = false;
    std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
    if (!m_timer_thread_pool.empty())
    {
        timer_thread_pool_t::iterator pool_it;
        for (pool_it = m_timer_thread_pool.begin(); pool_it != m_timer_thread_pool.end(); ++pool_it)
        {
            if ((*pool_it)->m_state.load(std::memory_order_acquire) == thread_state::E_AVAILABLE)
            {
                (*pool_it)->m_state.store(thread_state::E_IN_USE, std::memory_order_release);
                is_available = true;
                ret_ptr      = *pool_it;
                break;
            }
        }
    }

    if (!is_available)
    {
        if (m_timer_thread_pool.size() < m_pool_size)
        {
            try
            {
                auto pool_it = m_timer_thread_pool.emplace(m_timer_thread_pool.end(),
                                                           std::make_shared<timer_thread_impl>(thread_state::E_IN_USE));
                (*pool_it)->init();
                ret_ptr = *pool_it;
            }
            catch (const std::exception& e)
            {
                std::cout << "exception occurred in timer_thread_pool::get_timer_thread { exception:" << e.what() << "}"
                          << std::endl;
            }
        }
    }

    return ret_ptr;
}

void timer_thread_pool::release_timer_thread(std::weak_ptr<timer_thread_impl>& timer_thread_instance)
{
    m_release_invoked = true;
    std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
    timer_thread_pool_t::iterator pool_it;
    std::shared_ptr<timer_thread_impl> release_timer_ptr{timer_thread_instance.lock()};
    for (pool_it = m_timer_thread_pool.begin(); pool_it != m_timer_thread_pool.end(); ++pool_it)
    {
        if ((*pool_it) == release_timer_ptr)
        {
            if ((*pool_it)->is_running())
            {
                if ((*pool_it)->m_state.load(std::memory_order_acquire) == thread_state::E_IN_USE)
                {
                    (*pool_it)->m_state.store(thread_state::E_FOR_RETURN, std::memory_order_release);
                }
            }
            else
            {
                if (((*pool_it)->m_state.load(std::memory_order_acquire) == thread_state::E_IN_USE)
                    || ((*pool_it)->m_state.load(std::memory_order_acquire) == thread_state::E_AVAILABLE))
                {
                    (*pool_it)->reset_timer_thread();
                }
            }
            break;
        }
    }
}

} // namespace someip
} // namespace com
} // namespace ara