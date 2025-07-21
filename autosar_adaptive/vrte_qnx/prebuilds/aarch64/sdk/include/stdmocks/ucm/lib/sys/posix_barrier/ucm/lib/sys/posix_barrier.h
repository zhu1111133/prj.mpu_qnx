//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/sys/posix_barrier/ucm/lib/sys/posix_barrier.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_SYS__POSIX_BARRIER__H_
#define UCM_AAP_LIBRARY__UCM_LIB_SYS__POSIX_BARRIER__H_

#include <pthread.h>

#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace sys {

class PosixBarrier final
{
public:
    explicit PosixBarrier() = default;

    ucm::lib::err::Error init(unsigned count)
    {   
        if (count == 0U) {
            return lib::err::Error(lib::err::UCMCode::kNotInitialized);
        }

        int rv{pthread_barrier_init(&barrier_, NULL, count)};
        if (rv != 0) {
            return lib::err::Error(lib::err::UCMCode::kNotInitialized);
        }
        else {
            // pthread_barrier initialization successful
            initok_ = true;
            return lib::err::no_ucm_error();
        }
    }

    PosixBarrier(PosixBarrier&&)                 = delete;
    PosixBarrier(const PosixBarrier&)            = delete;

    PosixBarrier& operator=(PosixBarrier&&)      = delete;
    PosixBarrier& operator=(const PosixBarrier&) = delete;

    ~PosixBarrier()
    {
        if (initok_) {
            pthread_barrier_destroy(&barrier_);
        }
    }

    void wait() noexcept
    {
        if (enable_) {
            pthread_barrier_wait(&barrier_);
        }
    }

    void enable(bool flag) noexcept { enable_ = flag; }

private:
    bool enable_{true};
    bool initok_{false};
    pthread_barrier_t barrier_{};
};

}  // namespace sys
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_SYS__POSIX_BARRIER__H_
