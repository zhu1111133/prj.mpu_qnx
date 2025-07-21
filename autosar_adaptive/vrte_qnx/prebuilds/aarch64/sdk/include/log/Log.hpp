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
/// @file      Log.hpp
/// @brief     Main Log header
/// @author    Arnaud Riess
//====================================================================================
#ifndef LOG_LOG_HPP_INCLUDED
#define LOG_LOG_HPP_INCLUDED

#include "utils/c/stdio.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

#include "log/SeverityLevel.hpp"

namespace exm
{
namespace log
{

/// @brief App Logger wrapper function.
/// @param[in] severity          Severity level of  error.
/// @param[in] AppInsId          Instance ID of the application.
/// @param[in] format            Format string for the variable number of argument passed.
/// @param[in] ...               Variable number of arguments.
void AppLog(
        const Severity severity,
        const AppInstId appId,
        const char* const msg); // PRQA S 2012 #... used for additional/variable number of arguments for sending out debug info

/// @brief Function Group Logger wrapper function.
/// @param[in] severity          Severity level of  error.
/// @param[in] funcGroupId       Function group ID the application.
/// @param[in] funcGroupState    Function group state ID the application.
/// @param[in] msg               Message to be logged.
void FunGroupLog(
        const Severity severity,
        const FuncGroupId funcGroupId,
        const FuncGroupStateId funcGroupStateId,
        const char* const msg); // PRQA S 2012 #... used for additional/variable number of arguments for sending out debug info

/// @brief Generic Logger wrapper function.
/// @param[in] severity          Severity level of  error.
/// @param[in] msg               Message to be logged.
void Log(
        const Severity severity,
        const char* const msg); // PRQA S 2012 #... used for additional/variable number of arguments for sending out debug info

/// @brief Stop the ExM logging
void LogStop();

/// @brief Locks the logging internal mutex
StdReturnType LockLogger();

/// @brief Unlocks the logging internal mutex
StdReturnType UnlockLogger();

} // namespace log
} // namespace exm

#endif
