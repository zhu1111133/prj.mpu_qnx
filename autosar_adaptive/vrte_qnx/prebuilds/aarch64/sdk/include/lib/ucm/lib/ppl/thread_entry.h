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

/// @file         ucm/lib/ppl/thread_entry.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__THREAD_ENTRY_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__THREAD_ENTRY_H_

#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/oslog.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident_cache.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class ThreadEntry thread_entry.h ucm/lib/ppl/thread_entry.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Holds information about a PPL thread.
/// The class represents the PPL relevant information about a thread
/// participating in the PPL chain. Note that the thread holds a smart pointer
/// to IndentCache::unique_ptr. When the pointer is valid we consider the
/// ThreadEntry valid, and the key hold in the Ident object, or the object
/// itself can serve as a lookup key in associative containers.
///
class ThreadEntry final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__ThreadEntry, ctor);
#endif

public:
    struct Info
    {
        cnt_type acq_{invalid_cnt()};
        cnt_type rel_{invalid_cnt()};
        key_type key_{invalid_key()};
    };

    explicit ThreadEntry() noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    ThreadEntry(ThreadEntry&&)      = default;
    ThreadEntry(const ThreadEntry&) = delete;

    ThreadEntry& operator=(ThreadEntry&&)      = delete;
    ThreadEntry& operator=(const ThreadEntry&) = delete;

    ~ThreadEntry() = default;

    /// @brief Evaluate a ThreadEntry in boolean context.
    /// @returns true if the Ident is valid, false otherwise.
    explicit operator bool() const noexcept;

    /// @brief Get information about a ThreadEntry
    Info info() const noexcept;

    /// @brief Initialise the ThreadEntry.
    /// The method sets all the member variables to invalid values.
    void init() noexcept;

    /// @brief Initialise the ThreadEntry.
    /// The method sets a new identity for the entry, resetting the counters
    // to zero.
    void init(IdentCache::unique_ptr&& ident) noexcept;

    /// @brief Return pointer to the thread identity.
    /// @return Valid pointer if the entry is valid, nullptr otherwise.
    const Ident* ident() const noexcept;

    /// @brief Return pointer to the thread identity.
    /// @return Valid key if the entry is valid, invalid_key() otherwise.
    key_type ident_key() const noexcept;

    /// @brief Increase the \ref Token acquire counter.
    void token_acquire() noexcept;

    /// @brief Decrease the \ref Token acquire counter and increase the \ref
    /// Token release counter.
    void token_release() noexcept;

    /// @brief Return the \ref Token acquire counter.
    /// @return Valid counter if the entry is valid, invalid_cnt() otherwise.
    cnt_type tokens_acquired() const noexcept;

    /// @brief Return the \ref Token release counter.
    /// @return Valid counter if the entry is valid, invalid_cnt() otherwise.
    cnt_type tokens_released() const noexcept;

private:
    cnt_type acq_{invalid_cnt()};  ///< Tokens acquired
    cnt_type rel_{invalid_cnt()};  ///< Tokens released
    IdentCache::unique_ptr ident_;
};

inline ThreadEntry::Info ThreadEntry::info() const noexcept
{
    return *this ? Info{acq_, rel_, ident_->key()}
                 : Info{invalid_cnt(), invalid_cnt(), invalid_key()};
}

inline const Ident* ThreadEntry::ident() const noexcept
{
    return *this ? ident_.get() : nullptr;
}

inline key_type ThreadEntry::ident_key() const noexcept
{
    return *this ? ident_->key() : invalid_key();
}

inline void ThreadEntry::token_acquire() noexcept
{
    static_cast<void>(lib::fun::add_overflow(acq_, 1U, &acq_));
}

inline void ThreadEntry::token_release() noexcept
{
    oslog_abort("ThreadEntry::token_release",
                [&]() -> bool { return acq_ == 0U; });

    static_cast<void>(lib::fun::sub_overflow(acq_, 1U, &acq_));
    static_cast<void>(lib::fun::add_overflow(rel_, 1U, &rel_));
}

inline cnt_type ThreadEntry::tokens_acquired() const noexcept
{
    return *this ? acq_ : invalid_cnt();
}

inline cnt_type ThreadEntry::tokens_released() const noexcept
{
    return *this ? rel_ : invalid_cnt();
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__THREAD_ENTRY_H_
