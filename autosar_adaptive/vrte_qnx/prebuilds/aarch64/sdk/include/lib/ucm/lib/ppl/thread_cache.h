//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/ppl/thread_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__THREAD_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__THREAD_CACHE_H_

#include <cstddef>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/unordered_map.h"
#include "ucm/lib/mem/object_pool.h"

#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident.h"
#include "ucm/lib/ppl/ident_cache.h"
#include "ucm/lib/ppl/thread_entry.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class ThreadCache thread_cache.h ucm/lib/ppl/thread_cache.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Cache for the load factors of the threads.
/// The cache maintains two containers - a vector with pregenerated keys, and
/// an unordered_map with pregenerated key/value pairs - Ident/Counters.
/// Note that the access is not synchronized, as the cache is not meant to be
/// used directly.
class ThreadCache : public IdentCache
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, ctor);
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, handle_register);
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, handle_unregister);
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, thread_acquire);
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, token_acquire);
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, token_release);
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, thread_release);
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, deleter);

    FRIEND_TEST(TestCT__ucm_lib_ppl__Thread, thread_acquire_st);
#endif

    using ThreadEntryStore = mem::ObjectPool<false, Ident>;
    using ThreadEntryCache = fun::unordered_map<key_type, ThreadEntry>;

public:
    using ThreadHandle = Ident;

    class ThreadHandleDeleter final
    {
#if defined(UCMS_GTEST_SOURCES)
        FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadCache, deleter);
#endif

    public:
        ThreadHandleDeleter(ThreadCache* cache,
                            ThreadEntryStore::pointer_type pobj) noexcept;
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        ThreadHandleDeleter(ThreadHandleDeleter&)       = default;
        ThreadHandleDeleter(ThreadHandleDeleter&&)      = default;
        ThreadHandleDeleter(const ThreadHandleDeleter&) = default;

        ThreadHandleDeleter& operator=(ThreadHandleDeleter&)       = default;
        ThreadHandleDeleter& operator=(ThreadHandleDeleter&&)      = default;
        ThreadHandleDeleter& operator=(const ThreadHandleDeleter&) = default;

        ~ThreadHandleDeleter() = default;

        /// @brief Evaluate the Deleter in boolean context.
        /// @returns true if the entries are valid, false otherwise.
        explicit operator bool() const noexcept;

        void operator()(ThreadHandle* ptr) noexcept;

    private:
        ThreadCache* cache_;
        ThreadEntryStore::pointer_type pobj_;
    };

    using unique_ptr = std::unique_ptr<Ident, ThreadHandleDeleter>;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static void adjust(Config& config) noexcept;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static unique_ptr make_nullptr() noexcept;

    /// @brief Construct an object with the parameters given in Config.
    explicit ThreadCache(const Config& config) noexcept;

    ThreadCache(ThreadCache&&)      = delete;
    ThreadCache(const ThreadCache&) = delete;

    ThreadCache& operator=(ThreadCache&&)      = delete;
    ThreadCache& operator=(const ThreadCache&) = delete;

    ~ThreadCache() = default;

    /// @brief Acquire a thread handle.
    unique_ptr thread_acquire() noexcept;

    /// @brief Acquire a Token for a ThreadEntry if possible.
    bool token_acquire(key_type key, cnt_type maxtok) noexcept;

    /// @brief Acquire a Token for a ThreadEntry if possible.
    void token_release(key_type key) noexcept;

    /// @brief Return the current usage of the ThreadIdentCache pool.
    std::size_t ids_cache_usage() const noexcept;

    /// @brief Return the current usage of the ThreadEntryStore pool.
    std::size_t thr_store_usage() const noexcept;

    /// @brief Return the current usage of the ThreadEntryCache pool.
    std::size_t thr_cache_usage() const noexcept;

private:
    /// @brief Release a ThreadHandle and invalidate its ThreadEntry.
    void
    thread_release(Ident* ptr, ThreadEntryStore::pointer_type pobj) noexcept;

    /// @brief Try to acquire a thread handle from the ThreadEntryStore.
    unique_ptr handle_acquire(key_type key) noexcept;

    /// @brief Try to register the Ident with the ThreadEntryCache.
    void handle_register(IdentCache::unique_ptr&& ident) noexcept;

    /// @brief Try to unregister the Ident with the ThreadEntryCache.
    void handle_unregister(key_type key) noexcept;

private:
    std::size_t inuse_{0U};
    ThreadEntryStore thr_store_;
    ThreadEntryCache thr_cache_{};
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__THREAD_CACHE_H_
