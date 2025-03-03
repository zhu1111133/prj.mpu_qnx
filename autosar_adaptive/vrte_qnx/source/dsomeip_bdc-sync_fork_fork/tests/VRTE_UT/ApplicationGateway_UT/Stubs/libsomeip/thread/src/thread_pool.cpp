#include "thread_pool.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{

thread_pool::thread_pool() : m_thread_pool_size(0), m_dispatcher_pool_size(0), m_stop_thread_pool(false)
{
}

void thread_pool::set_max_size(size_t thread_pool_size, size_t dispatcher_pool_size)
{
    m_thread_pool_size = thread_pool_size;
    m_dispatcher_pool_size = dispatcher_pool_size;
}

void thread_pool::stop()
{
    {
        std::lock_guard<std::mutex> thread_lock(m_thread_pool_mutex);

        if (m_thread_pool.size() > 0)
        {
            for (auto& thread : m_thread_pool)
            {
                thread->stop();
            }
            m_thread_pool.clear();
        }
    }
    {
        std::lock_guard<std::mutex> avail_lock(m_available_mutex);
        m_stop_thread_pool = true;
        m_available_cv.notify_one();
    }
    {
        std::lock_guard<std::mutex> dispatcher_lock(m_dispatcher_pool_mutex);
        if (m_dispatcher_pool.size() > 0)
        {
            for (auto& dispatch : m_dispatcher_pool)
            {
                dispatch->stop();
            }
            m_dispatcher_pool.clear();
        }
    }
}

std::weak_ptr<thread_impl> thread_pool::get_thread()
{
    std::weak_ptr<thread_impl> ret_ptr;
    bool is_available = false;
    std::lock_guard<std::mutex> lock(m_thread_pool_mutex);

    if (m_thread_pool_size > 0)
    {
        if (!m_thread_pool.empty())
        {
            thread_pool_t::iterator pool_it;
            for (pool_it = m_thread_pool.begin(); pool_it != m_thread_pool.end(); ++pool_it)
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
            if (m_thread_pool.size() < m_thread_pool_size)
            {
                try
                {
                    auto pool_it = m_thread_pool.emplace(m_thread_pool.end(),
                                                         std::make_shared<thread_impl>(thread_state::E_IN_USE));
                    (*pool_it)->init();
                    ret_ptr = *pool_it;
                }
                catch (const std::exception& e)
                {
                    std::cout << "thread_pool::get_thread() : " << e.what() << "\n";
                }
            }
        }
    }

    return ret_ptr;
}

std::weak_ptr<thread_impl> thread_pool::get_dispatcher()
{
    std::weak_ptr<thread_impl> ret_ptr;
    bool is_available = false;
    std::lock_guard<std::mutex> lock(m_dispatcher_pool_mutex);

    if (m_dispatcher_pool_size > 0)
    {
        if (!m_dispatcher_pool.empty())
        {
            thread_pool_t::iterator pool_it;
            for (pool_it = m_dispatcher_pool.begin(); pool_it != m_dispatcher_pool.end(); ++pool_it)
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
            if (m_dispatcher_pool.size() < m_dispatcher_pool_size)
            {
                try
                {
                    auto pool_it = m_dispatcher_pool.emplace(m_dispatcher_pool.end(),
                                                             std::make_shared<thread_impl>(thread_state::E_IN_USE));
                    (*pool_it)->init(m_available_cv);
                    ret_ptr = *pool_it;
                }
                catch (const std::exception& e)
                {
                    std::cout << "thread_pool::get_dispatcher() : " << e.what() << "\n";
                }
            }
            else
            {
                std::unique_lock<std::mutex> avail_lock(m_available_mutex);
                m_available_cv.wait(avail_lock, [&]() {
                    bool notify_cv{false};

                    if (m_stop_thread_pool)
                    {
                        m_stop_thread_pool = false;
                        notify_cv = true;
                    }
                    else
                    {
                        thread_pool_t::iterator pool_it;
                        for (pool_it = m_dispatcher_pool.begin(); pool_it != m_dispatcher_pool.end(); ++pool_it)
                        {
                            if ((*pool_it)->m_state.load(std::memory_order_acquire) == thread_state::E_AVAILABLE)
                            {
                                (*pool_it)->m_state.store(thread_state::E_IN_USE, std::memory_order_release);
                                ret_ptr = *pool_it;
                                notify_cv = true;
                                break;
                            }
                        }
                    }

                    return notify_cv;
                });
            }
        }
    }

    return ret_ptr;
}

} // namespace someip
} // namespace com
} // namespace ara
