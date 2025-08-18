// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/ppl/tokens_queue.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TOKENS_QUEUE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TOKENS_QUEUE_H_

#include <mutex>
#include "ucm/lib/fun/vector.h"
#include <condition_variable>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/bucket.h"
#include "ucm/lib/mem/object_pool_synced.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class TokensQueue tokens_queue.h ucm/lib/ppl/tokens_queue.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief The class provides a container for FIFO queueing discipline of
/// Bucket::token_ptr objects.
class TokensQueue final
{
#if defined(UCMS_GTEST_SOURCES)
    friend class TestUT__ucm_lib_ppl__TokensQueue;
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, ctor);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, init);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, abort);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, acquire_nolock1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, acquire_nolock2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, acquire_nolock3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, release_nolock1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, release_nolock2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, release_nolock3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, acquire1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, acquire2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, acquire3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, acquire4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, acquire5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, release1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, release2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, release3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, release4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TokensQueue, release5);
#endif

    using Mutex = std::mutex;
    using CondV = std::condition_variable;

public:
    explicit TokensQueue(const fun::string& name,
                         const Config& config) noexcept;

    TokensQueue(TokensQueue&&)      = delete;
    TokensQueue(const TokensQueue&) = delete;

    TokensQueue& operator=(TokensQueue&&)      = delete;
    TokensQueue& operator=(const TokensQueue&) = delete;

    ~TokensQueue() = default;

    void abort() noexcept;

    /// @brief Re-initialize the TokensQueue.
    void init() noexcept;

    Bucket::token_ptr acquire() noexcept;

    Bucket::token_ptr acquire_no_wait() noexcept;

    Bucket::token_ptr acquire(unsigned milli) noexcept;

    std::pair<bool, Bucket::token_ptr>
    release(Bucket::token_ptr&& token) noexcept;

    std::pair<bool, Bucket::token_ptr>
    release(Bucket::token_ptr&& token, unsigned milli) noexcept;

private:
    Bucket::token_ptr acquire_nolock() noexcept;

    std::pair<bool, Bucket::token_ptr>
    release_nolock(Bucket::token_ptr&& token) noexcept;

private:
    fun::FIFO fifo_;
    fun::string name_;
    const Config& config_;
    bool aborted_{false};
    bool acqflag_{false};
    bool relflag_{false};
    mutable Mutex mutex_{};
    mutable CondV condv_{};
    fun::vector<Bucket::token_ptr> storage_{};
};

using TokensQStore = mem::ObjectPoolSynced<false, TokensQueue>;

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TOKENS_QUEUE_H_
