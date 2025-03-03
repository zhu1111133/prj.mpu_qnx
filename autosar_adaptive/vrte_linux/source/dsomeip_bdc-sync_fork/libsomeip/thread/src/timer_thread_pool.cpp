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

#include "timer_thread_pool.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
timer_thread_pool::timer_thread_pool() noexcept : m_pool_size(0)
{
}

/**
 * \brief Sets the max pool size based on configured size
 * \param[in] pool_size as size_t for size of timer thread pool
 */
void timer_thread_pool::set_max_size(size_t pool_size)
{
    if (m_pool_size == 0U)
    {
        m_pool_size = pool_size;
        LOG_DEBUG("Timer Thread pool max size is set to" << m_pool_size)
    }
    else
    {
        LOG_DEBUG("Timer Thread pool max size is already set to" << m_pool_size)
    }
}

/**
 * \brief Stop running timer threads
 */
void timer_thread_pool::stop()
{
    std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
    if (m_timer_thread_pool.size() > 0U)
    {
        for (auto& timer : m_timer_thread_pool)
        {
            timer->stop();
        }
        m_timer_thread_pool.clear();
    }
    m_pool_size = 0U;
}

/**
 * \brief Returns a weak ptr of an available Timer Thread from the pool
 * \return std::weak_ptr<timer_thread_impl>
 */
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
                auto pool_it = m_timer_thread_pool.emplace(m_timer_thread_pool.cend(),
                                                           std::make_shared<timer_thread_impl>(thread_state::E_IN_USE));
                (*pool_it)->init();
                ret_ptr = *pool_it;
                LOG_TRACE(
                    "New Timer Thread has been successfully created, current pool size:" << m_timer_thread_pool.size())
            }
            catch (const std::exception& e)
            {
                LOG_ERROR("could not add new thread instance to pool: exception occurred { exception:" << e.what()
                                                                                                       << "}")
            }
        }
        else
        {
            LOG_ERROR("acquiring timer thread failed : max pool size " << m_timer_thread_pool.size()
                                                                       << "is already reached")
        }
    }

    return ret_ptr;
}

/**
 * \brief Releases Timer Thread and return it to the pool as available Timer Thread
 * \param[in] timer_thread_instance The weak ptr of the Timer Thread to release
 */
void timer_thread_pool::release_timer_thread(std::weak_ptr<timer_thread_impl>& timer_thread_instance)
{
    std::lock_guard<std::mutex> lock(m_timer_thread_pool_mutex);
    timer_thread_pool_t::iterator pool_it;
    for (pool_it = m_timer_thread_pool.begin(); pool_it != m_timer_thread_pool.end(); ++pool_it)
    {
        if ((*pool_it) == timer_thread_instance.lock())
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