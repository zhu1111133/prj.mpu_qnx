//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file        ErrorHook.cpp
/// @brief       Error reporting hooks for ExM
///

#include <stdio.h>

#include "rep/IApplicationError.hpp"
#include "rep/ICriticalError.hpp"
#include "ara/core/string.h"

#include "log/Debug.hpp"

int criticalErrorCounter = 0;

namespace exm
{
namespace rep
{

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
    (void)errortype; // suppress unused variable warning
    (void)appid;     // suppress unused variable warning
    (void)errordata; // suppress unused variable warning

    fdlock.Lock();

    DEBUG_INFO("++++++++++++++++");
    DEBUG_INFO("ERROR:");
    const ara::core::String log_message = "TYPE: " + ara::core::to_string(static_cast<int>(errortype));
    DEBUG_INFO_F(log_message.c_str());
    const ara::core::String log_message1 = "APPID: " + ara::core::to_string(static_cast<int>(appid));
    DEBUG_INFO_F(log_message1.c_str());
    DEBUG_INFO("++++++++++++++++");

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
    (void)errortype; // suppress unused variable warning
    (void)fdlock;    // suppress unused variable warning

    // Because we cannot mock the critical error callout (to use an EXPECT_CALL when we receive a TimeoutNotification)
    // we define a global variable which gets incremented when receive a critical error of type "TIMEOUT"
    if (ICriticalError::CriticalError::TIMEOUT == errortype)
    {
        ++criticalErrorCounter;
    }
}

} // namespace rep
} // namespace exm
