//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef LOG_TYPE
#    define LOG_TYPE 2
#endif

#include "Logging_ISafetyLogger.hpp"
#if (LOG_TYPE == 0)
#    include "Logging_LogDisabled.hpp"
#elif (LOG_TYPE == 1)
#    include "Logging_LogToConsole.hpp"
#elif (LOG_TYPE == 2)
#    include "Logging_LogToDlt.hpp"
#endif

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

/* RULECHECKER_comment(0, 20, check_static_object_dynamic_initialization, "loggerErrorManagement is const-initialized\
 as the object created with static qualifier", true_low) */
ISafetyLogger& ISafetyLogger::getInstance(const ELoggerName f_loggerName)
{
    ISafetyLogger* logger_p;

#if (LOG_TYPE == 0)
    static LogDisabled loggerErrorManagement;
    static LogDisabled loggerSoftwareWachtdog;
#elif (LOG_TYPE == 1)
    static LogToConsole loggerErrorManagement("ErrorManagement ");
    static LogToConsole loggerSoftwareWachtdog("SoftwareWatchdog");
#elif (LOG_TYPE == 2)
    static LogToDlt loggerErrorManagement("ERM1", "Context for error/info logging from Error Management");
    static LogToDlt loggerSoftwareWachtdog("SWD1", "Context for error/info logging from Software Watchdog");
#endif

    switch (f_loggerName)
    {
        case ELoggerName::errorManagement:
        {
            logger_p = &loggerErrorManagement;
            break;
        }
        case ELoggerName::softwareWatchdog:
        {
            logger_p = &loggerSoftwareWachtdog;
            break;
        }
        default:
        {
            // Always return a working logger invalid enum f_loggerName should never occur in nominal case.
            logger_p = &loggerErrorManagement;
            break;
        }
    }

    return *logger_p;
}

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
