//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/ident_cache/ucm/lib/ppl/ident_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__IDENT_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__IDENT_CACHE_H_

#include "ucm/lib/fun/vector.h"
#include <cstddef>
#include <cstdint>

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/ident.h"
#include "ucm/lib/ppl/load_factor.h"
#include "ucm/lib/mem/object_pool.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class IdentCache : public LoadFactor, virtual protected ucm::mock::Sequence
{
    using PoolType = mem::ObjectPool<true, Ident>;

public:
    using unique_ptr = PoolType::unique_ptr;

    static void adjust(Config&) noexcept {}

    static unique_ptr make_nullptr() noexcept
    {
        return PoolType::make_nullptr();
    }

    static unique_ptr make_non_nullptr(Ident* ident) noexcept
    {
        return unique_ptr(ident, PoolType::Deleter{nullptr, nullptr});
    }

    explicit IdentCache(const Config& config) noexcept : LoadFactor{config} {}

    IdentCache(IdentCache&&)      = delete;
    IdentCache(const IdentCache&) = delete;

    IdentCache& operator=(IdentCache&&)      = delete;
    IdentCache& operator=(const IdentCache&) = delete;

    ~IdentCache() = default;

    std::size_t ident_cache_usage() const noexcept
    {
        return pop<std::size_t>();
    }

    unique_ptr thread_ident_acquire() noexcept { return pop<unique_ptr>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__IDENT_CACHE_H_
