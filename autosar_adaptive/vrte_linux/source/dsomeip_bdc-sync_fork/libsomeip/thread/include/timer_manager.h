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

#ifndef TIMER_CLASS_H
#define TIMER_CLASS_H

#include "log_manager.h"

#include <ara/core/array.h>
#include <ara/core/map.h>
#include <ara/core/string.h>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <map>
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
const uint16_t TIMER_ID_ARRAY_SIZE = 1024U;

struct timer_info_s
{
    /* RULECHECKER_comment(1, 5, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String name = "";
    uint32_t duration      = 0;
    std::function<void(void)> callback;
    bool is_periodic = false;
    bool is_stopped  = false;
};

class timer_manager
{
public:
    timer_manager() noexcept;
    ~timer_manager();
    // rule of five
    timer_manager(const timer_manager&)            = delete;
    timer_manager(timer_manager&&)                 = delete;
    timer_manager& operator=(const timer_manager&) = delete;
    timer_manager& operator=(timer_manager&&)      = delete;

    void init();
    void stop();
    uint16_t start(const std::chrono::milliseconds duration,
                   const std::function<void(void)>& cbk,
                   const bool is_periodic        = false,
                   const ara::core::String& name = "") noexcept;
    uint16_t start(const std::chrono::microseconds duration,
                   const std::function<void(void)>& cbk,
                   const bool is_periodic        = false,
                   const ara::core::String& name = "") noexcept;
    uint16_t start(const std::chrono::seconds duration,
                   const std::function<void(void)>& cbk,
                   const bool is_periodic        = false,
                   const ara::core::String& name = "") noexcept;
    bool stop(const uint16_t timer_id);
    bool restart(const uint16_t timer_id);

private:
    void run_thread();
    uint16_t start(const uint64_t micro_duration,
                   const std::function<void(void)>& cbk,
                   const bool is_periodic,
                   const ara::core::String& name);
    void delete_info(const uint64_t timeout_key, const uint16_t timer_id, const bool is_stopped = true);
    static uint64_t get_current_time() noexcept;
    uint16_t get_id();
    void release_id(const uint16_t timer_id);
    uint16_t validate_timer(const uint64_t micro_duration,
                            const ara::core::String& name,
                            const std::function<void(void)>& cbk);

    std::atomic<bool> m_stopped;
    std::atomic<bool> m_initialized;
    std::thread m_thread{};

    std::mutex m_timer_map_mutex{};
    std::condition_variable m_timer_map_cv{};
    ara::core::Map<uint64_t, ara::core::Map<uint16_t, std::shared_ptr<timer_info_s>>> m_timer_map{};

    std::mutex m_id_mutex{};
    ara::core::Array<std::uint64_t, TIMER_ID_ARRAY_SIZE> m_timer_ids;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
