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

/// @file         ucm/lib/sys/posix_barrier.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PRI__POSIX_BARRIER__H_
#define UCM_AAP_LIBRARY__UCM_LIB_PRI__POSIX_BARRIER__H_

#include <pthread.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_lib_fun
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace sys {

/// @class PosixBarrier posix_barrier.h ucm/lib/sys/posix_barrier.h
/// @ingroup bosch_vrte_ucm_lib_sys
/// @brief C++ Wrapper around the POSIX barriers mechanism
///
/// The posix_barrier component is a software module designed to handle POSIX barrier operations
/// in a multi-threaded environment. It facilitates synchronization between different threads,
/// ensuring that a specified number of threads can block until they have all reached a certain
/// point in their execution.
///
/// No one should directly use the POSIX barriers through-out UCMS sources.
/// The class provides convenient mechanism for initializing and using POSIX
/// barriers, and in the same time - convenience for mocking when it comes to
/// UTs.
///
class PosixBarrier final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_sys__PosixBarrier, Ctor);
    FRIEND_TEST(Test__ucm_lib_sys__PosixBarrier, wait);
    FRIEND_TEST(Test__ucm_lib_sys__PosixBarrier, Dtor);
#endif

public:
    explicit PosixBarrier() noexcept = default;

    /// @brief Init method
    /// This method initializes the barrier for use. It takes an integer count as an input,
    /// which represents the number of threads that must reach the barrier before
    /// any of them can proceed. count value should be greater than 0 for successful init
    lib::err::Error init(unsigned count) noexcept;

    PosixBarrier(PosixBarrier&&) noexcept = delete;
    PosixBarrier(const PosixBarrier&)     = delete;

    PosixBarrier& operator=(PosixBarrier&&) noexcept = delete;
    PosixBarrier& operator=(const PosixBarrier&)     = delete;

    ~PosixBarrier();

    /// @brief wait method
    /// If the barrier is successfully initialized (initok_), this method calls
    /// pthread_barrier_wait to block the calling thread until the specified number
    /// of threads (count) have reached this barrier.
    void wait() noexcept;

private:
    bool initok_{false};
    // RULECHECKER_comment(1, 1, check_union_object, "AZB-66714 - The object type is provided by the external library", false);
    pthread_barrier_t barrier_{};
};

}  // namespace sys
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PRI__POSIX_BARRIER__H_
