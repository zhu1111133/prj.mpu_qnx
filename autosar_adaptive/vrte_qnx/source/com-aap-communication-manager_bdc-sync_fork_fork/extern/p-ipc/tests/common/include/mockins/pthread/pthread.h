//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCKINS_PTHREAD_HPP
#define MOCKINS_PTHREAD_HPP

#include "mocks/pthread/Mock_pthread.hpp"

#include <pthread.h>

static pthread::mock::Mock_pthread* global_mockPthread;

int pthread_join(pthread_t thread, void** value_ptr)
{
    static_cast<void>(thread);
    static_cast<void>(value_ptr);
    return global_mockPthread->pthread_join_();
}

int pthread_create(pthread_t*, const pthread_attr_t*, void*(void*), void*)
{
    return global_mockPthread->pthread_create_();
}

int pthread_attr_init(pthread_attr_t* attr)
{
    return global_mockPthread->pthread_attr_init(attr);
}

int pthread_attr_setstacksize(pthread_attr_t* attr, size_t stacksize)
{
    return global_mockPthread->pthread_attr_setstacksize(attr, stacksize);
}

int pthread_setname_np(pthread_t, const char* name)
{
    return global_mockPthread->pthread_setname_np_(name);
}

#endif // MOCKINS_PTHREAD_HPP