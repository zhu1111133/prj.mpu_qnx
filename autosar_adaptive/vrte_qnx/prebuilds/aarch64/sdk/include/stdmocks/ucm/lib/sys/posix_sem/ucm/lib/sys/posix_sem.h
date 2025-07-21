//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/sys/posix_sem/ucm/lib/sys/posix_sem.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_SYS__POSIX_SEM__H_
#define UCM_AAP_LIBRARY__UCM_LIB_SYS__POSIX_SEM__H_

#include <semaphore.h>

#include "ucm/mock/sequence.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace sys {

class PosixSem final : virtual protected ucm::mock::Sequence
{
public:
    explicit PosixSem() noexcept = default;

    PosixSem(PosixSem&&) noexcept = delete;
    PosixSem(const PosixSem&)     = delete;

    PosixSem& operator=(PosixSem&&) noexcept = delete;
    PosixSem& operator=(const PosixSem&)     = delete;

    ~PosixSem()
    {
        if (real_ and initok_) {
            static_cast<void>(sem_destroy(&sem_));
        }
    }

    lib::err::Error init(unsigned value, bool pshared = false) noexcept
    {
        if (real_) {
            if (sem_init(&sem_, pshared, value) == 0) {
                initok_ = true;
                return lib::err::no_ucm_error();
            }
            else {
                initok_ = false;
                return lib::err::Error(lib::err::UCMCode::kNotInitialized);
            }
        }
        else {
            return pop<lib::err::Error>();
        }
    }

    void wait() noexcept
    {
        if (real_ and initok_) {
            fun::temp_failure_retry(::sem_wait, &sem_);
        }
    }

    void post() noexcept
    {
        if (real_ and initok_) {
            static_cast<void>(sem_post(&sem_));
        }
    }

    int peak() noexcept
    {
        if (real_) {
            int val = -1;
            if (initok_) {
                static_cast<void>(sem_getvalue(&sem_, &val));
            }
            return val;
        }
        else {
            return pop<int>();
        }
    }

    void real(bool value) { real_ = value; }

private:
    bool real_{false};
    bool initok_{false};
    sem_t sem_{};
};

}  // namespace sys
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN__POSIX_SEM__H_
