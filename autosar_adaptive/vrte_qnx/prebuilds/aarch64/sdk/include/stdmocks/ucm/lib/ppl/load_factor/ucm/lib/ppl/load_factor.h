//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/load_factor/ucm/lib/ppl/load_factor.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__LOAD_FACTOR_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__LOAD_FACTOR_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/ppl/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class LoadFactor : virtual protected ucm::mock::Sequence
{
    using counter_type = utl::SafeValue<cnt_type>;

public:
    static void adjust(Config&) noexcept {}

    class Revert final
    {
    public:
        Revert(LoadFactor*) noexcept {}

        Revert(Revert&)       = default;
        Revert(Revert&&)      = default;
        Revert(const Revert&) = default;

        Revert& operator=(Revert&)       = default;
        Revert& operator=(Revert&&)      = default;
        Revert& operator=(const Revert&) = default;

        ~Revert() = default;

        void commit() noexcept {}
    };

    struct Counters
    {
        cnt_type free_tokens_{};
        cnt_type busy_tokens_{};
        cnt_type free_threads_{};
        cnt_type busy_threads_{};
    };

    explicit LoadFactor(const Config&) noexcept {}

    LoadFactor(LoadFactor&&)      = delete;
    LoadFactor(const LoadFactor&) = delete;

    LoadFactor& operator=(LoadFactor&&)      = delete;
    LoadFactor& operator=(const LoadFactor&) = delete;

    virtual ~LoadFactor() = default;

    Counters counters() const noexcept { return pop<Counters>(); }

    const Config& config() const noexcept { return pop<const Config&>(); }

    bool acquire_thread() noexcept { return pop<bool>(); }

    void release_thread() noexcept {}

    bool acquire_token() noexcept { return pop<bool>(); }

    void release_token() noexcept {}

    cnt_type tokens_per_thread() const noexcept { return pop<cnt_type>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__LOAD_FACTOR_H_
