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

/// @file         ucm/lib/ppl/bucket.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__BUCKET_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__BUCKET_H_

#include <mutex>
#include <memory>
#include <functional>
#include <condition_variable>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident.h"
#include "ucm/lib/ppl/token.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/mem/object_pool.h"
#include "ucm/lib/ppl/ident_cache.h"
#include "ucm/lib/ppl/load_factor.h"
#include "ucm/lib/ppl/thread_entry.h"
#include "ucm/lib/ppl/thread_cache.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class Bucket bucket.h ucm/lib/ppl/bucket.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Token bucket for the PPL
///
class Bucket final : protected ThreadCache
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, ctor);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_deleter);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_handle_deleter);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, abort);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_acquire_nolock1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_acquire_nolock2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_acquire_nolock3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_acquire1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_acquire2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_acquire3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_acquire4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_acquire5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire_nolock1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire_nolock2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire_nolock3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire_nolock4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_acquire6);
#endif

    using Mutex = std::mutex;
    using CondV = std::condition_variable;

public:
    using LoadFactor::config;
    using LoadFactor::counters;
    using LoadFactor::tokens_per_thread;
    using TokensCache  = mem::ObjectPool<false, Token>;
    using ThreadHandle = ThreadCache::ThreadHandle;

    class TokenDeleter final
    {
#if defined(UCMS_GTEST_SOURCES)
        FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, token_deleter);
#endif

    public:
        TokenDeleter(Bucket* bucket, TokensCache::Deleter& deleter) noexcept;
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        TokenDeleter(TokenDeleter&)       = default;
        TokenDeleter(TokenDeleter&&)      = default;
        TokenDeleter(const TokenDeleter&) = default;

        TokenDeleter& operator=(TokenDeleter&)       = default;
        TokenDeleter& operator=(TokenDeleter&&)      = default;
        TokenDeleter& operator=(const TokenDeleter&) = default;

        ~TokenDeleter() = default;

        void operator()(Token* ptr) noexcept;

    private:
        Bucket* bucket_;
        TokensCache::Deleter tokens_cache_deleter_;
    };

    using token_ptr = std::unique_ptr<Token, TokenDeleter>;

    class ThreadHandleDeleter final
    {
#if defined(UCMS_GTEST_SOURCES)
        FRIEND_TEST(TestUT__ucm_lib_ppl__Bucket, thread_handle_deleter);
#endif

    public:
        ThreadHandleDeleter(Bucket* bucket,
                            ThreadCache::ThreadHandleDeleter& deleter) noexcept;
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        ThreadHandleDeleter(ThreadHandleDeleter&)       = default;
        ThreadHandleDeleter(ThreadHandleDeleter&&)      = default;
        ThreadHandleDeleter(const ThreadHandleDeleter&) = default;

        ThreadHandleDeleter& operator=(ThreadHandleDeleter&)       = default;
        ThreadHandleDeleter& operator=(ThreadHandleDeleter&&)      = default;
        ThreadHandleDeleter& operator=(const ThreadHandleDeleter&) = default;

        ~ThreadHandleDeleter() = default;

        void operator()(ThreadHandle* ptr) noexcept;

    private:
        Bucket* bucket_;
        ThreadCache::ThreadHandleDeleter thread_handle_deleter_;
    };

    using thread_ptr = std::unique_ptr<ThreadHandle, ThreadHandleDeleter>;

    static token_ptr token_nullptr() noexcept;

    static token_ptr token_non_nullptr(Token* token) noexcept;

    static thread_ptr thread_nullptr() noexcept;

    static thread_ptr thread_non_nullptr(ThreadHandle* handle) noexcept;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static void adjust(Config& config) noexcept;

    explicit Bucket(const Config& config) noexcept;

    Bucket(Bucket&&)      = delete;
    Bucket(const Bucket&) = delete;

    Bucket& operator=(Bucket&&)      = delete;
    Bucket& operator=(const Bucket&) = delete;

    ~Bucket() = default;

    void abort() noexcept;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - function with different prototype is not hidden over the hierarchy", false);
    token_ptr token_acquire(key_type key) noexcept;
    thread_ptr thread_acquire() noexcept;

private:
    token_ptr token_acquire_nolock(key_type key) noexcept;

    token_ptr
    token_acquire_wait(std::unique_lock<Mutex>& lock, key_type key) noexcept;

    thread_ptr thread_acquire_wait(std::unique_lock<Mutex>& lock) noexcept;

    thread_ptr thread_acquire_nolock() noexcept;

private:
    bool aborted_{false};    ///< Abort flag for the bucket
    bool thrcondv_{false};   ///< Condition variable flag for threads
    bool tokcondv_{false};   ///< Condition variable flag for tokens
    mutable Mutex mutex_{};  ///< Mutex to protect critical sections
    mutable CondV condv_{};  ///< Condition variable to synchronise waits
    TokensCache tok_cache_;
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__BUCKET_H_
