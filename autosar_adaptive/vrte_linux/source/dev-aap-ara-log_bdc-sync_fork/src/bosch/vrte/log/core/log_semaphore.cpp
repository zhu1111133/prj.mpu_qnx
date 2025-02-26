//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     log_semaphore.cpp
/// @brief    LogSemaphore
//=============================================================================

#include "core/log_semaphore.h"

#include <assert.h>

#include <iostream>

#include "ara/core/abort.h"

namespace bosch {
namespace vrte {
namespace log {

LogSemaphore::LogSemaphore() {
    int result;
// For UT
#ifdef NDEBUG
    (void)result;
#endif

    result = sem_init(&sem_, 0, 0U);
    if (result != 0) {
        ara::core::Abort("LogSemaphore instantiation failed, sem_init() fails!");
    }
}

LogSemaphore::~LogSemaphore() {
    (void)sem_destroy(&sem_);
}

void LogSemaphore::lock() noexcept {
    int result;
// For UT
#ifdef NDEBUG
    (void)result;
#endif

    result = sem_wait(&sem_);
    if (result != 0) {
        ara::core::Abort("LogSemaphore lock failed, lock() fails!");
    }
}

void LogSemaphore::unlock() noexcept {
    int result;
// For UT
#ifdef NDEBUG
    (void)result;
#endif

    result = sem_post(&sem_);
    if (result != 0) {
        ara::core::Abort("LogSemaphore unlock failed, unlock() fails!");
    }
}

int LogSemaphore::get_value() noexcept {
    int val;
    int result = sem_getvalue(&sem_, &val);
    // Return value depends on OS when semaphore is locked.
    // In case of Linux and QNX, zero is returned.
    if (result != 0) {
        val = -1;
    }

    return val;
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
