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

/// @file         ucm/lib/sys/posix_sem.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_SYS__POSIX_SEM__H_
#define UCM_AAP_LIBRARY__UCM_LIB_SYS__POSIX_SEM__H_

#include <semaphore.h>
#include "ucm/lib/err/error.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_lib_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace sys {

/// @class PosixSem posix_sem.h ucm/lib/sys/posix_sem.h
/// @ingroup bosch_vrte_ucm_lib_sys
/// @brief C++ Wrapper around the POSIX semaphores mechanism
///
/// This is a software module designed to handle POSIX semaphore operations in a
/// multi-threaded or multi-process environment. It facilitates synchronization
/// between different threads or processes, ensuring that shared resources are
/// accessed in an orderly and safe manner
///
/// No one should directly use the POSIX semaphores through-out UCMS sources.
/// The class provides convenient mechanism for initializing and using POSIX
/// semaphores, and in the same time - convenience for mocking when it comes to
/// UTs.
///
class PosixSem final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_sys__PosixSem, CTor);
    FRIEND_TEST(Test__ucm_lib_sys__PosixSem, initok);
#endif

public:
    explicit PosixSem() noexcept = default;

    PosixSem(PosixSem&&) noexcept = delete;
    PosixSem(const PosixSem&)     = delete;

    PosixSem& operator=(PosixSem&&) noexcept = delete;
    PosixSem& operator=(const PosixSem&)     = delete;

    ~PosixSem();

    /// @brief Init method
    /// This method is used to initialize the semaphore. It sets up the semaphore
    /// with a specified initial value. Initialization must be done before the
    /// semaphore can be used for any operations
    lib::err::Error init(unsigned count, bool pshared = false) noexcept;

    /// @brief wait method
    /// This method checks if the semaphore is initialized (initok_).
    /// If true, it calls sem_wait to acquire or wait for the semaphore.
    void wait() noexcept;

    /// @brief post method
    /// This method checks if the semaphore is initialized (initok_).
    /// If true, it calls sem_post to release or signal the semaphore.
    void post() noexcept;

    /// @brief peak method
    /// This method checks if the semaphore is initialized (initok_).
    /// If true,  it calls sem_getvalue to check the current value of
    /// the semaphore, otherwise, it returns -1.
    int peak() noexcept;

private:
    bool initok_{false};
    // RULECHECKER_comment(1, 1, check_union_object, "AZB-66714 - The object type is provided by the external library", false);
    sem_t sem_{};
};

}  // namespace sys
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_SYS__POSIX_SEM__H_
