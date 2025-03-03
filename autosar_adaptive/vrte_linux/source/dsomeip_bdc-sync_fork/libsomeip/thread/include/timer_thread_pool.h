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
    timer_thread_pool() noexcept;
    void set_max_size(size_t pool_size);
    std::weak_ptr<timer_thread_impl> get_timer_thread();
    void release_timer_thread(std::weak_ptr<timer_thread_impl>& timer_thread_instance);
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