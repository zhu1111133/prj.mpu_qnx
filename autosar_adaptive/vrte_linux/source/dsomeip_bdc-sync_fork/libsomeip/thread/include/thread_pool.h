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

class thread_pool : public std::enable_shared_from_this<thread_pool>
{
public:
    thread_pool() noexcept;
    std::weak_ptr<thread_impl> get_thread();
    std::weak_ptr<thread_impl> get_dispatcher();
    void set_max_size(size_t thread_pool_size, size_t dispatcher_pool_size = 0U);
    void stop();

private:
    thread_pool_t m_thread_pool{};
    thread_pool_t m_dispatcher_pool{};
    size_t m_thread_pool_size;
    size_t m_dispatcher_pool_size;
    bool m_stop_thread_pool;

    std::mutex m_thread_pool_mutex{};
    std::mutex m_dispatcher_pool_mutex{};
    std::mutex m_available_mutex{};
    std::condition_variable m_available_cv{};
};

extern thread_pool m_thr_pool;

} // namespace someip
} // namespace com
} // namespace ara

#endif