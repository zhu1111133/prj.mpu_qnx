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
#include "utils/IMutex.hpp"

namespace exm
{
namespace rep
{

/// @brief      application related error in the system
/// @param[in]  errortype = error code
/// @param[in]  appid = application instance id
/// @param[in]  errordata = data relevant to the error
///
/// <B>Description</B>
///   - Inside this API, it is expected that integrator decides the necessary error reaction to be triggered.

void ErrorApp(IApplicationError::ApplicationError errortype, AppInstId appid, void const* errordata, utils::IMutex& mutex)
{
    (void)errortype; // suppress unused variable warning
    (void)appid;     // suppress unused variable warning
    (void)errordata; // suppress unused variable warning
    (void)mutex; // suppress unused variable warning
    /* write your project specific error handling code here */
}

/// @brief      critical error in the system
/// @param[in]  errortype = error code
///
/// <B>Description</B>
///   - Inside this API, it is expected that integrator decides the necessary error reaction to be triggered.

void ErrorCritical(ICriticalError::CriticalError errortype, utils::IMutex& mutex)
{
    (void)errortype; // suppress unused variable warning
    (void)mutex; // suppress unused variable warning

    /* write your project specific error handling code here */
}

} // namespace rep
} // namespace exm
