//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/thread_entry.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__THREAD_ENTRY_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__THREAD_ENTRY_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class ThreadEntry final : virtual protected ucm::mock::Sequence
{
public:
    struct Info
    {
        cnt_type acq_{invalid_cnt()};
        cnt_type rel_{invalid_cnt()};
        key_type key_{invalid_key()};
    };

    explicit ThreadEntry() noexcept {}

    ThreadEntry(ThreadEntry&&)      = default;
    ThreadEntry(const ThreadEntry&) = delete;

    ThreadEntry& operator=(ThreadEntry&&)      = delete;
    ThreadEntry& operator=(const ThreadEntry&) = delete;

    ~ThreadEntry() = default;

    explicit operator bool() const noexcept { return pop<bool>(); }

    Info info() const noexcept { return pop<Info>(); }

    void init() noexcept {}

    void init(IdentCache::unique_ptr&&) noexcept {}

    const Ident* ident() const noexcept { return pop<const Ident*>(); }

    key_type ident_key() const noexcept { return pop<key_type>(); }

    void token_acquire() noexcept {}

    void token_release() noexcept {}

    cnt_type tokens_acquired() const noexcept { return pop<cnt_type>(); }

    cnt_type tokens_released() const noexcept { return pop<cnt_type>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__THREAD_ENTRY_H_
