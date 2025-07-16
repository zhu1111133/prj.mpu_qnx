//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/thread_cache/ucm/lib/ppl/thread_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__THREAD_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__THREAD_CACHE_H_

#include <cstddef>
#include <cstdint>
#include <unordered_map>

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident.h"
#include "ucm/lib/ppl/ident_cache.h"
#include "ucm/lib/ppl/thread_entry.h"
#include "ucm/lib/mem/object_pool.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class ThreadCache : public IdentCache, virtual protected ucm::mock::Sequence
{
public:
    using ThreadEntryStore = mem::ObjectPool<false, Ident>;
    using ThreadEntryCache = std::unordered_map<key_type, ThreadEntry>;
    using ThreadHandle = Ident;

    class ThreadHandleDeleter final
    {
    public:
        ThreadHandleDeleter(ThreadCache*,
                            ThreadEntryStore::pointer_type) noexcept
        {}

        ThreadHandleDeleter(ThreadHandleDeleter&)       = default;
        ThreadHandleDeleter(ThreadHandleDeleter&&)      = default;
        ThreadHandleDeleter(const ThreadHandleDeleter&) = default;

        ThreadHandleDeleter& operator=(ThreadHandleDeleter&)       = default;
        ThreadHandleDeleter& operator=(ThreadHandleDeleter&&)      = default;
        ThreadHandleDeleter& operator=(const ThreadHandleDeleter&) = default;

        ~ThreadHandleDeleter() = default;

        explicit operator bool() const noexcept { return pop<bool>(); }

        void operator()(ThreadHandle*) noexcept {}
    };

    using unique_ptr = std::unique_ptr<Ident, ThreadHandleDeleter>;

    static void adjust(Config&) noexcept {}

    static unique_ptr make_nullptr() noexcept
    {
        return unique_ptr(nullptr, ThreadHandleDeleter{nullptr, nullptr});
    };

    static unique_ptr make_non_nullptr(Ident* ident) noexcept
    {
        return unique_ptr(ident, ThreadHandleDeleter{nullptr, nullptr});
    };

    explicit ThreadCache(const Config& config) noexcept : IdentCache(config) {}

    ThreadCache(ThreadCache&&)      = delete;
    ThreadCache(const ThreadCache&) = delete;

    ThreadCache& operator=(ThreadCache&&)      = delete;
    ThreadCache& operator=(const ThreadCache&) = delete;

    ~ThreadCache() = default;

    unique_ptr thread_acquire() noexcept { return pop<unique_ptr>(); }

    bool token_acquire(key_type, cnt_type) noexcept { return pop<bool>(); }

    void token_release(key_type) noexcept {}

    std::size_t ids_cache_usage() const noexcept { return pop<std::size_t>(); }

    std::size_t thr_store_usage() const noexcept { return pop<std::size_t>(); }

    std::size_t thr_cache_usage() const noexcept { return pop<std::size_t>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__THREAD_CACHE_H_
