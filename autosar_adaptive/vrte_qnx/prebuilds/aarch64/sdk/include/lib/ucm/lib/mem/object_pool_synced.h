//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH 2023. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/mem/object_pool_synced.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL_SYNCED__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL_SYNCED__H_

#include <mutex>
#include <utility>
#include <condition_variable>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/mem/object_pool.h"

/// @addtogroup bosch_vrte_ucm_lib_mem
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

/// @class ObjectPoolSynced object_pool_synced.h ucm/lib/mem/object_pool_synced.h
/// @ingroup bosch_vrte_ucm_lib_fun
/// @brief An object pool with constant complexity based on \ref ObjectPool.
///
template <bool C, class T, std::size_t A = alignof(T)>
class ObjectPoolSynced : public ObjectPool<C, T, A>
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_mem__ObjectPoolSynced, abort);
    FRIEND_TEST(Test__ucm_lib_mem__ObjectPoolSynced, acquire1);
    FRIEND_TEST(Test__ucm_lib_mem__ObjectPoolSynced, acquire2);
#endif

    using Mutex = std::mutex;
    using CondV = std::condition_variable;
    using Base  = ObjectPool<C, T, A>;

public:
    using unique_ptr      = typename Base::unique_ptr;
    using shared_ptr      = typename Base::shared_ptr;
    using object_type     = typename Base::object_type;
    using pointer_type    = typename Base::pointer_type;
    using create_callback = typename Base::create_callback;

    explicit ObjectPoolSynced(const char* name, std::size_t size) noexcept
        : Base{name, size}
    {}

    explicit ObjectPoolSynced(const char* name, std::size_t size,
                              create_callback&& f_objcreate) noexcept
        : Base{name, size, std::move(f_objcreate)}
    {}

    ObjectPoolSynced(ObjectPoolSynced&&)      = delete;
    ObjectPoolSynced(const ObjectPoolSynced&) = delete;

    ObjectPoolSynced& operator=(ObjectPoolSynced&&)      = delete;
    ObjectPoolSynced& operator=(const ObjectPoolSynced&) = delete;

    ~ObjectPoolSynced() = default;

    /// @brief Return the current usage of the pool.
    std::size_t usage() const noexcept override
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<Mutex> lock{mutex_};
        return Base::usage();
    }

    void abort() noexcept
    {
        std::unique_lock<std::mutex> lock{mutex_};
        aborted_ = true;
        condv_.notify_all();
    }

    template <class... Args>
    unique_ptr make_unique_wait(unsigned milli, Args&&... args) noexcept
    {
        auto ptr{acquire(milli)};
        if (ptr == nullptr) {
            return Base::make_nullptr();
        }
        if (Base::call_ctor) {
            ptr->ctor(std::forward<Args>(args)...);
        }
        return unique_ptr(ptr->get(), typename Base::Deleter{this, ptr});
    }

    template <class... Args>
    shared_ptr make_shared_wait(unsigned milli, Args&&... args) noexcept
    {
        return make_unique_wait(milli, std::forward<Args>(args)...);
    }

    pointer_type acquire(
        Tracer::sloc_type sloc = Tracer::sloc_type::current()) noexcept override
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};
        condflag_ = false;
        if (aborted_) {
            return nullptr;
        }
        return Base::acquire(sloc);
    }

    void release(
        pointer_type ptr,
        Tracer::sloc_type sloc = Tracer::sloc_type::current()) noexcept override
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};
        if (ptr != nullptr) {
            Base::release(ptr, sloc);
            if (not aborted_) {
                condflag_ = true;
                condv_.notify_one();
            }
        }
    }

    pointer_type acquire(unsigned milli) noexcept
    {
        std::unique_lock<std::mutex> lock{mutex_};

        if (aborted_) {
            return nullptr;
        }

        condflag_ = false;
        auto ptr{Base::acquire()};
        if (ptr) {
            return ptr;
        }

        auto status{condv_.wait_for(lock, std::chrono::milliseconds(milli),
                                    [&] { return condflag_ or aborted_; })};

        if (not status or aborted_) {
            return nullptr;
        }

        condflag_ = false;
        return Base::acquire();
    }

private:
    bool aborted_{false};
    bool condflag_{false};
    mutable Mutex mutex_{};
    mutable CondV condv_{};
};

/// @}

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL_SYNCED__H_
