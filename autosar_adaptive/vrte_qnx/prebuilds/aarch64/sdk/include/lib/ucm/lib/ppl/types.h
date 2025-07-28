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

/// @file         ucm/lib/ppl/types.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TYPES_H_

#include <limits>
#include <thread>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

using key_type = std::size_t;
using idx_type = std::size_t;
using cnt_type = std::size_t;
using tid_type = std::thread::id;

inline constexpr key_type invalid_key() noexcept
{
    return std::numeric_limits<key_type>::max();
}

inline constexpr idx_type invalid_idx() noexcept
{
    return std::numeric_limits<idx_type>::max();
}

inline constexpr cnt_type invalid_cnt() noexcept
{
    return std::numeric_limits<cnt_type>::max();
}

inline tid_type invalid_tid() noexcept
{
    return std::thread::id();
}

inline tid_type current_tid() noexcept
{
    return std::this_thread::get_id();
}

/// @brief Configuration for the processing pipeline
struct Config
{
    /// @brief Total number of tokens.
    cnt_type ntokens_{64U};
    /// @brief Total number of threads.
    cnt_type nthreads_{20U};
    /// @brief Size of the Tokens Queue.
    cnt_type tq_nelems_{4U};
    /// @brief Total number of PPL instances.
    cnt_type ppl_nelems_{4U};
    /// @brief Maximum time in milliseconds to wait for free token
    unsigned to_token_{10000U};
    /// @brief Maximum time in milliseconds to wait for free thread
    unsigned to_thread_{60000U};
    /// @brief Maximum time in milliseconds to wait for production
    unsigned to_produce_{10000U};
    /// @brief Maximum time in milliseconds to wait for production
    unsigned to_consume_{10000U};
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TYPES_H_
