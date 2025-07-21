//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         VRTE_UT/ucm/lib/ppl/pipeline/ucm/lib/ppl/pipeline.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__PIPELINE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__PIPELINE_H_

#include <memory>

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/task.h"
#include "ucm/lib/ppl/bucket.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/rte/sys/service.h"
#include "ucm/lib/ppl/tokens_queue.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class Pipeline final : virtual protected ucm::mock::Sequence
{
public:
    using SysService    = rte::sys::Service;
    using ThreadPointer = Bucket::thread_ptr;
    using TQueuePointer = TokensQStore::shared_ptr;

    constexpr static std::size_t maxtasks = 8;

    explicit Pipeline(Bucket&, SysService&, TokensQStore&) noexcept {}

    Pipeline(Pipeline&&)      = delete;
    Pipeline(Pipeline const&) = delete;

    Pipeline& operator=(Pipeline&&)      = delete;
    Pipeline& operator=(Pipeline const&) = delete;

    ~Pipeline() = default;

    Bucket& bucket() noexcept { return pop<Bucket&>(); }

    key_type key() const noexcept { return pop<key_type>(); }

    void init() noexcept {}

    bool startoff() noexcept { return pop<bool>(); }

    bool shutdown() noexcept { return pop<bool>(); }

    Bucket::token_ptr token_acquire() noexcept
    {
        return pop<Bucket::token_ptr>();
    }

    Bucket::token_ptr recv_token() noexcept { return pop<Bucket::token_ptr>(); }
    Bucket::token_ptr recv_token_no_wait() noexcept
    {
        return pop<Bucket::token_ptr>();
    }

    bool send_token(Bucket::token_ptr&&) noexcept { return pop<bool>(); }

    template <class T, class... Args>
    std::shared_ptr<T> create_task(fun::string&&, Args&&...) noexcept
    {
        return pop<std::shared_ptr<T>>();
    }

    bool is_running() const noexcept { return pop<bool>(); };
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__PIPELINE_H_
