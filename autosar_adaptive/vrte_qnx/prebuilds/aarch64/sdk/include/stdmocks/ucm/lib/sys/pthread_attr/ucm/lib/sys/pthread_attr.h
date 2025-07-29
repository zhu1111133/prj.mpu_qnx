//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/sys/pthread_attr/ucm/lib/sys/pthread_attr.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_SYS__PTHREAD_ATTR__H_
#define UCM_AAP_LIBRARY__UCM_LIB_SYS__PTHREAD_ATTR__H_

#include <pthread.h>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace sys {

class PThreadAttr
{
public:
    explicit PThreadAttr() { pthread_attr_init(&attr_); }

    PThreadAttr(const pthread_attr_t* attr)
    {
        pthread_attr_init(&attr_);
        copy(&attr_, attr);
    }

    PThreadAttr(PThreadAttr&& other)
    {
        pthread_attr_init(&attr_);
        copy(&attr_, &(other.attr_));
    }

    PThreadAttr(const PThreadAttr&)            = delete;

    PThreadAttr& operator=(PThreadAttr&&)      = delete;
    PThreadAttr& operator=(const PThreadAttr&) = delete;

    virtual ~PThreadAttr() { pthread_attr_destroy(&attr_); }

    pthread_attr_t& posix_attr() & noexcept { return attr_; }

    const pthread_attr_t& posix_attr() const& noexcept { return attr_; }

private:
    pthread_attr_t attr_{};

    void copy(pthread_attr_t* dst, const pthread_attr_t* src) noexcept
    {
        int detachstate = 0;
        pthread_attr_getdetachstate(src, &detachstate);
        pthread_attr_setdetachstate(dst, detachstate);

        size_t guardsize;
        pthread_attr_getguardsize(src, &guardsize);
        pthread_attr_setguardsize(dst, guardsize);

        int inheritsched;
        pthread_attr_getinheritsched(src, &inheritsched);
        pthread_attr_setinheritsched(dst, inheritsched);

        struct sched_param param;
        pthread_attr_getschedparam(src, &param);
        pthread_attr_setschedparam(dst, &param);

        int policy;
        pthread_attr_getschedpolicy(src, &policy);
        pthread_attr_setschedpolicy(dst, policy);

        int contentionscope;
        pthread_attr_getscope(src, &contentionscope);
        pthread_attr_setscope(dst, contentionscope);

        // int pthread_attr_getstackaddr(const pthread_attr_t*, void**)' is deprecated
#if 0
        void *stackaddr = nullptr;
        pthread_attr_getstackaddr(src, &stackaddr);
        pthread_attr_setstackaddr(dst, stackaddr);

        size_t stacksize;
        pthread_attr_getstacksize(src, &stacksize);
        pthread_attr_setstacksize(dst, stacksize);
#endif
    }
};

}  // namespace sys
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_SYS__PTHREAD_ATTR__H_
