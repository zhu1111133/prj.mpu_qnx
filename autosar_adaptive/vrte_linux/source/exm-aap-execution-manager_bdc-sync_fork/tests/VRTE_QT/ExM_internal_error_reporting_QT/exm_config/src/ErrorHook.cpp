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
#include "FileSync.hpp"
#include "ExMConfig.hpp"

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
    (void)errordata; // suppress unused variable warning

    fdlock.Lock();

    printf("++++++++++++++++\n");
    printf("ERROR:\n");
    printf("TYPE: %d\n", static_cast<int>(errortype));
    printf("APPID: %d\n", static_cast<int>(appid));
    printf("++++++++++++++++\n");

    switch (errortype)
    {

    case IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR:
        if (static_cast<int>(appid) == App_ChangeToRunningError_id)
        {
            // this is an atomic "create if not exist"
            if (FileSync::LockIfPossible("App_ChangeToRunningError.txt") > 0)
                printf("App_ChangeToRunningError.txt file created\n");
        }
        break;

    case IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR:
        if (static_cast<int>(appid) == App_ChangeToTerminatingError_id)
        {
            // this is an atomic "create if not exist"
            if (FileSync::LockIfPossible("App_ChangeToTerminatingError.txt") > 0)
                printf("App_ChangeToTerminatingError.txt file created\n");
        }
        break;


    case IApplicationError::ApplicationError::ENTER_TIMEOUT:
        if (static_cast<int>(appid) == App_EnterTimeout_id)
        {
            // this is an atomic "create if not exist"
            if (FileSync::LockIfPossible("App_EnterTimeout.txt") > 0)
                printf("App_EnterTimeout.txt file created\n");
        }
        break;


    case IApplicationError::ApplicationError::EXIT_TIMEOUT:
        if (static_cast<int>(appid) == App_ExitTimeout_id)
        {
            // this is an atomic "create if not exist"
            if (FileSync::LockIfPossible("App_ExitTimeout.txt") > 0)
                printf("App_ExitTimeout.txt file created\n");
        }
        break;

    case IApplicationError::ApplicationError::UNEXPECTED_TERMINATION:
        if (static_cast<int>(appid) == App_UnexpectedTermination_id)
        {
            // this is an atomic "create if not exist"
            if (FileSync::LockIfPossible("App_UnexpectedTermination.txt") > 0)
                printf("App_UnexpectedTermination.txt file created\n");
        }
        break;
  
    default:
        if(FileSync::LockIfPossible("unexpected_termination.txt")>0)
            printf("unexpected_termination.txt file created\n");
        break;
    }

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

     printf("ErrorCritical error called for type = %d", static_cast<int>(errortype));

    /* write your project specific error handling code here */

    fdlock.Unlock();
}

}} // namespaces
