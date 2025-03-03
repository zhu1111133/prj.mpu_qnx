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

#include "thread_pool.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 *
 */
thread_pool::thread_pool() noexcept : m_thread_pool_size(0), m_dispatcher_pool_size(0), m_stop_thread_pool(false)
{
}

/**
 * \brief Sets the max pool size based on configured size
 * \param[in] thread_pool_size Number of threads in the pool
 * \param[in] dispatcher_pool_size Number of dispatch in the pool
 */
void thread_pool::set_max_size(size_t thread_pool_size, size_t dispatcher_pool_size)
{
    // Initialize thread pool
    if (thread_pool_size > 0U)
    {
        if (m_thread_pool_size == 0U)
        {
            m_thread_pool_size = thread_pool_size;
            LOG_DEBUG("Thread pool max size is set to" << m_thread_pool_size)
        }
        else
        {
            LOG_DEBUG("Thread pool max size is already set to" << m_thread_pool_size)
        }
    }
    else
    {
        LOG_DEBUG("could not set new thread pool size: max thread is zero.")
    }

    // Initialize dispatch pool
    if (dispatcher_pool_size > 0U)
    {
        if (m_dispatcher_pool_size == 0U)
        {
            m_dispatcher_pool_size = dispatcher_pool_size;
            LOG_DEBUG("Dispatcher pool max size is set to" << m_dispatcher_pool_size)
        }
        else
        {
            LOG_DEBUG("Dispatcher pool max size is already set to" << m_dispatcher_pool_size)
        }
    }
    else
    {
        LOG_DEBUG("could not set new dispatcher pool size: max dispatch thread is zero.")
    }
}

/**
 * \brief Frees threads used
 *
 */
void thread_pool::stop()
{
    {
        std::lock_guard<std::mutex> thread_lock(m_thread_pool_mutex);

        if (m_thread_pool.size() > 0U)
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
        if (m_dispatcher_pool.size() > 0U)
        {
            for (auto& dispatch : m_dispatcher_pool)
            {
                dispatch->stop();
            }
            m_dispatcher_pool.clear();
        }
    }
}

/**
 * \brief Gets a single thread from the thread pool
 * \return A weak pointer to a thread in the thread pool
 */
std::weak_ptr<thread_impl> thread_pool::get_thread()
{
    std::weak_ptr<thread_impl> ret_ptr;
    bool is_available = false;
    std::lock_guard<std::mutex> lock(m_thread_pool_mutex);

    if (m_thread_pool_size > 0U)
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
                    auto pool_it = m_thread_pool.emplace(m_thread_pool.cend(),
                                                         std::make_shared<thread_impl>(thread_state::E_IN_USE));
                    (*pool_it)->init();
                    ret_ptr = *pool_it;
                    LOG_TRACE("New Thread has been successfully created, current pool size:" << m_thread_pool.size())
                }
                catch (const std::exception& e)
                {
                    LOG_ERROR("could not add new thread instance to pool: exception occurred { exception:" << e.what()
                                                                                                           << "}")
                }
            }
            else
            {
                LOG_ERROR("acquiring thread failed : max pool size { pool size: " << m_thread_pool.size()
                                                                                  << " } is already reached")
            }
        }
    }
    else
    {
        LOG_ERROR("cannot create thread, thread pool size is set to" << m_thread_pool.size())
    }

    return ret_ptr;
}

/**
 * \brief Gets a single thread from the dispatcher pool
 *
 * \return A weak pointer to a thread in the dispatcher pool
 */
std::weak_ptr<thread_impl> thread_pool::get_dispatcher()
{
    std::weak_ptr<thread_impl> ret_ptr;
    bool is_available = false;
    std::lock_guard<std::mutex> lock(m_dispatcher_pool_mutex);

    if (m_dispatcher_pool_size > 0U)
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
                    auto pool_it = m_dispatcher_pool.emplace(m_dispatcher_pool.cend(),
                                                             std::make_shared<thread_impl>(thread_state::E_IN_USE));
                    (*pool_it)->init(m_available_cv);
                    ret_ptr = *pool_it;
                    LOG_TRACE("New Thread has been successfully created, current pool size:" << m_dispatcher_pool.size())
                }
                catch (const std::exception& e)
                {
                    LOG_ERROR("could not add new thread instance to pool: exception occurred { exception:" << e.what()
                                                                                                           << "}")
                }
            }
            else
            {
                std::unique_lock<std::mutex> avail_lock(m_available_mutex);
                m_available_cv.wait(avail_lock, [this, &ret_ptr]() {
                    bool notify_cv{false};

                    if (m_stop_thread_pool)
                    {
                        m_stop_thread_pool = false;
                        notify_cv          = true;
                    }
                    else
                    {
                        thread_pool_t::iterator pool_it;
                        for (pool_it = m_dispatcher_pool.begin(); pool_it != m_dispatcher_pool.end(); ++pool_it)
                        {
                            if ((*pool_it)->m_state.load(std::memory_order_acquire) == thread_state::E_AVAILABLE)
                            {
                                (*pool_it)->m_state.store(thread_state::E_IN_USE, std::memory_order_release);
                                ret_ptr   = *pool_it;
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
    else
    {
        LOG_ERROR("cannot create dispatcher thread, dispatcher pool size is set to" << m_dispatcher_pool.size())
    }

    return ret_ptr;
}

} // namespace someip
} // namespace com
} // namespace ara
