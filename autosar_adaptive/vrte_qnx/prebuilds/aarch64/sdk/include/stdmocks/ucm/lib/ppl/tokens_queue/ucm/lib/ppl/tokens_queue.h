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

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/tokens_queue/ucm/lib/ppl/tokens_queue.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TOKENS_QUEUE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TOKENS_QUEUE_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/bucket.h"
#include "ucm/lib/mem/object_pool_synced.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class TokensQueue final : virtual protected ucm::mock::Sequence
{
public:
    explicit TokensQueue(const fun::string&, const Config) noexcept {}

    TokensQueue(TokensQueue&&)      = delete;
    TokensQueue(const TokensQueue&) = delete;

    TokensQueue& operator=(TokensQueue&&)      = delete;
    TokensQueue& operator=(const TokensQueue&) = delete;

    ~TokensQueue() = default;

    void abort() noexcept {}

    void init() noexcept {}

    Bucket::token_ptr acquire() noexcept { return pop<Bucket::token_ptr>(); }

    Bucket::token_ptr acquire_no_wait() noexcept
    {
        return pop<Bucket::token_ptr>();
    }

    Bucket::token_ptr acquire(unsigned) noexcept
    {
        return pop<Bucket::token_ptr>();
    }

    std::pair<bool, Bucket::token_ptr> release(Bucket::token_ptr&&) noexcept
    {
        return std::make_pair(pop<bool>(), Bucket::token_nullptr());
    }

    std::pair<bool, Bucket::token_ptr>
    release(Bucket::token_ptr&&, unsigned) noexcept
    {
        return std::make_pair(pop<bool>(), Bucket::token_nullptr());
    }
};

using TokensQStore = mem::ObjectPoolSynced<false, TokensQueue>;

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TOKENS_QUEUE_H_
