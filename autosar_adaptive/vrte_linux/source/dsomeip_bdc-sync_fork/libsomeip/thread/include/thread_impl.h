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

#ifndef SOMEIP_THREAD_IMPL_H
#define SOMEIP_THREAD_IMPL_H
#include "enumeration_types.h"
#include "log_manager.h"

#include <atomic>
#include <condition_variable>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>
#include <unistd.h>

#ifdef _POSIX_THREADS
#    include <pthread.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
class thread_impl : public std::enable_shared_from_this<thread_impl>
{
public:
    thread_impl(thread_state init_state);
    ~thread_impl();
    // rule of five
    thread_impl()                              = delete;
    thread_impl(const thread_impl&)            = delete;
    thread_impl(thread_impl&&)                 = delete;
    thread_impl& operator=(const thread_impl&) = delete;
    thread_impl& operator=(thread_impl&&)      = delete;

    void init();
    void init(std::condition_variable& available_cv);
    void stop();
    void run(const std::function<void(void)>& cbk);

    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    bool m_is_success;
    std::atomic<thread_state> m_state;
    static int thread_counter;

private:
    void set_callback(const std::function<void(void)>& cbk);
    std::function<void(void)> get_callback();

    std::shared_ptr<std::thread> m_instance{};
    std::function<void(void)> m_cbk;
    std::mutex m_run_mutex{};
    std::mutex m_cbk_mutex{};
    std::condition_variable m_run_cv{};

    std::atomic_bool m_running;
    std::atomic_bool m_stopped;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
