//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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

/**
 * \brief Timer thread pool class, uses reuseble threads of type timer_thread_impl
 */
class timer_thread_pool
{
public:
    /**
     * \brief Constructor
     */
    timer_thread_pool() noexcept;
    /**
     * \brief Sets the max pool size based on configured size
     * \param[in] pool_size as size_t for size of timer thread pool
     */
    void set_max_size(size_t pool_size);
    /**
     * \brief Returns a weak ptr of an available Timer Thread from the pool
     * \return std::weak_ptr<timer_thread_impl>
     */
    std::weak_ptr<timer_thread_impl> get_timer_thread();
    /**
     * \brief Releases Timer Thread and return it to the pool as available Timer Thread
     * \param[in] timer_thread_instance The weak ptr of the Timer Thread to release
     */
    void release_timer_thread(std::weak_ptr<timer_thread_impl>& timer_thread_instance);
    /**
     * \brief Stop running timer threads
     */
    void stop();

private:
    timer_thread_pool_t m_timer_thread_pool{};

    size_t m_pool_size;

    std::mutex m_timer_thread_pool_mutex{};
};

extern timer_thread_pool m_tmr_thr_pool;

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TMR_THR_POOL_H