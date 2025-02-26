//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ErrorHook.cpp
/// @brief       Error reporting hooks for ExM
///

#include <stdio.h>

#include "rep/IApplicationError.hpp"
#include "rep/ICriticalError.hpp"

#include "Semaphore.hpp"

Semaphore ErrorSemaphore("/ExmErrorSem");

namespace exm {
namespace rep {

/// @brief      application related error in the system
/// @param[in]  errortype = error code
/// @param[in]  appid = application instance id
/// @param[in]  errordata = data relevant to the error
/// @param[in]  fdlock = reference to file descriptor lock variable
///                 This can be used to perform operations on file descriptors in a safe manner.
///
/// <B>Description</B>
///   - Inside this API, it is expected that integrator decides the necessary error reaction to be triggered.
void ErrorApp(IApplicationError::ApplicationError errortype, AppInstId appid, const void* const errordata, utils::IMutex& fdlock)
{
    (void)errortype;   // suppress unused variable warning
    (void)appid;       // suppress unused variable warning
    (void)errordata;   // suppress unused variable warning

    fdlock.Lock();

    printf("ErrorApp: called with error code = %u, instance id = %d\n", static_cast<uint8_t>(errortype), static_cast<int32_t>(appid));

    /* write your project specific error handling code here */
    ErrorSemaphore.post();

    fdlock.Unlock();
}

/// @brief      critical error in the system
/// @param[in]  errortype = error code
/// @param[in]  fdlock = reference to file descriptor lock variable
///                 This can be used to perform operations on file descriptors in a safe manner.
///
/// <B>Description</B>
///   - Inside this API, it is expected that integrator decides the necessary error reaction to be triggered.
void ErrorCritical(ICriticalError::CriticalError errortype, utils::IMutex& fdlock)
{
    (void)errortype;   // suppress unused variable warning

    fdlock.Lock();

    printf("ErrorCritical: called with error code = %u\n", static_cast<uint8_t>(errortype));

    /* write your project specific error handling code here */
    ErrorSemaphore.post();

    fdlock.Unlock();
}

}
} // namespaces
