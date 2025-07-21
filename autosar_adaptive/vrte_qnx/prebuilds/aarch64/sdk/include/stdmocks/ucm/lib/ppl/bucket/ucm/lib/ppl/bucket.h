//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/bucket/ucm/lib/ppl/bucket.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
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

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident.h"
#include "ucm/lib/ppl/token.h"
#include "ucm/lib/mem/object_pool.h"
#include "ucm/lib/ppl/load_factor.h"
#include "ucm/lib/ppl/thread_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class Bucket final : protected ThreadCache,
                     virtual protected ucm::mock::Sequence
{
public:
    using LoadFactor::config;
    using LoadFactor::counters;
    using LoadFactor::tokens_per_thread;
    using TokensCache  = mem::ObjectPool<false, Token>;
    using ThreadHandle = ThreadCache::ThreadHandle;

    class TokenDeleter final
    {
    public:
        TokenDeleter(Bucket*, TokensCache::Deleter&) noexcept {}

        TokenDeleter(TokenDeleter&)       = default;
        TokenDeleter(TokenDeleter&&)      = default;
        TokenDeleter(const TokenDeleter&) = default;

        TokenDeleter& operator=(TokenDeleter&)       = default;
        TokenDeleter& operator=(TokenDeleter&&)      = default;
        TokenDeleter& operator=(const TokenDeleter&) = default;

        ~TokenDeleter() = default;

        void operator()(Token*) noexcept {}
    };

    using token_ptr = std::unique_ptr<Token, TokenDeleter>;

    class ThreadHandleDeleter final
    {
    public:
        ThreadHandleDeleter(Bucket*, ThreadCache::ThreadHandleDeleter&) noexcept
        {}

        ThreadHandleDeleter(ThreadHandleDeleter&)       = default;
        ThreadHandleDeleter(ThreadHandleDeleter&&)      = default;
        ThreadHandleDeleter(const ThreadHandleDeleter&) = default;

        ThreadHandleDeleter& operator=(ThreadHandleDeleter&)       = default;
        ThreadHandleDeleter& operator=(ThreadHandleDeleter&&)      = default;
        ThreadHandleDeleter& operator=(const ThreadHandleDeleter&) = default;

        ~ThreadHandleDeleter() = default;

        void operator()(ThreadHandle*) noexcept {}
    };

    using thread_ptr = std::unique_ptr<ThreadHandle, ThreadHandleDeleter>;

    static token_ptr token_nullptr() noexcept
    {
        auto token = TokensCache::make_nullptr();
        return token_ptr(token.release(),
                         TokenDeleter{nullptr, token.get_deleter()});
    }

    static token_ptr token_non_nullptr(Token* token) noexcept
    {
        auto unused = TokensCache::make_nullptr();
        return token_ptr(token, TokenDeleter{nullptr, unused.get_deleter()});
    }

    static thread_ptr thread_nullptr() noexcept
    {
        auto thrnull = ThreadCache::make_nullptr();
        return thread_ptr(thrnull.release(),
                          ThreadHandleDeleter{nullptr, thrnull.get_deleter()});
    }

    static thread_ptr thread_non_nullptr(ThreadHandle* handle) noexcept
    {
        auto unused = ThreadCache::make_nullptr();
        return thread_ptr(handle,
                          ThreadHandleDeleter{nullptr, unused.get_deleter()});
    }

    static void adjust(Config&) noexcept {}

    explicit Bucket(const Config& config) noexcept : ThreadCache{config} {}

    Bucket(Bucket&&)      = delete;
    Bucket(const Bucket&) = delete;

    Bucket& operator=(Bucket&&)      = delete;
    Bucket& operator=(const Bucket&) = delete;

    ~Bucket() = default;

    void abort() noexcept;

    token_ptr token_acquire(key_type) noexcept { return pop<token_ptr>(); }

    thread_ptr thread_acquire() noexcept { return pop<thread_ptr>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__BUCKET_H_
