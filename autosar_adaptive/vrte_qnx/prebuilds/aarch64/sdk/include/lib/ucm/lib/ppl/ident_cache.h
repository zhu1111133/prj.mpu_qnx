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

/// @file         ucm/lib/ppl/ident_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__IDENT_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__IDENT_CACHE_H_

#include "ucm/lib/fun/vector.h"
#include <cstddef>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/ppl/ident.h"
#include "ucm/lib/ppl/load_factor.h"
#include "ucm/lib/mem/object_pool.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class IdentCache ident_cache.h ucm/lib/ppl/ident_cache.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Cache for PPL identities.
/// The cache maintains a collection of pre-constructed Ident objects. Initially
/// the Ident objects are with keys starting from 0 and monotonically growing
/// by 1. This order is important contract for the rest of the PPL system.
///
class IdentCache : public LoadFactor
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__IdentStore, ctor);
#endif

    using PoolType = mem::ObjectPool<true, Ident>;

public:
    using unique_ptr = PoolType::unique_ptr;

    /// @brief Adjust the PPL configuration as appropriate.
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static void adjust(Config& config) noexcept;

    /// @brief Return a unique_ptr which evaluates to false in boolean context.
    static unique_ptr make_nullptr() noexcept;

    /// @brief Construct an the IdentCache using the given configuration.
    /// The \ref Ident objects are constructed with keys starting from 0 and
    /// monotonically growing by 1.
    explicit IdentCache(const Config& config) noexcept;

    IdentCache(IdentCache&&)      = delete;
    IdentCache(const IdentCache&) = delete;

    IdentCache& operator=(IdentCache&&)      = delete;
    IdentCache& operator=(const IdentCache&) = delete;

    ~IdentCache() = default;

    /// @brief Return the current usage of the cache.
    std::size_t ident_cache_usage() const noexcept;

    /// @brief Try to acquire an identity without waiting.
    /// @return A valid pointer to a constructed identity.
    /// @return An invalid pointer if the underlying pool is depleted.
    unique_ptr thread_ident_acquire() noexcept;

private:
    PoolType cache_;
};

inline IdentCache::unique_ptr IdentCache::make_nullptr() noexcept
{
    return PoolType::make_nullptr();
}

inline std::size_t IdentCache::ident_cache_usage() const noexcept
{
    return cache_.usage();
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__IDENT_CACHE_H_
