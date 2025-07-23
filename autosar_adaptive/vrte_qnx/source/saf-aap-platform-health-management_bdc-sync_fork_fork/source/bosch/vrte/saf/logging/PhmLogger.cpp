//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/logging/PhmLogger.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

PhmLogger::PhmLogger(ara::core::StringView f_context, ara::core::StringView f_description) noexcept(true) :
    logger_r(ara::log::CreateLogger(f_context, f_description))
{
}

/* RULECHECKER_comment(0, 10, check_static_object_dynamic_initialization, "PhmLogger object is initialized\
 with static qualifier for singleton access", true_low) */
/* RULECHECKER_comment(0, 30, check_switch_clause_break_return, "Singleton object is returned as part of \
the switch case evaluation", true_low) */
PhmLogger& PhmLogger::getLogger(const EContext f_context) noexcept(true)
{
    static PhmLogger factoryLogger{"Fcty", "Context for error/info logging from PHM Factory"};
    static PhmLogger supervisionLogger{"Sprv", "Context for error/info logging from PHM Supervision"};
    static PhmLogger recoveryLogger{"Rcvy", "Context for error/info logging from PHM Recovery"};
    static PhmLogger watchdogLogger{"Wdg", "Context for error/info logging from PHM Watchdog"};

    switch (f_context)
    {
        case EContext::factory:
        {
            return factoryLogger;
        }
        case EContext::supervision:
        {
            return supervisionLogger;
        }
        case EContext::recovery:
        {
            return recoveryLogger;
        }
        case EContext::watchdog:
        {
            return watchdogLogger;
        }
        default:
        {
            // Always return a working logger
            return supervisionLogger;
        }
    }
}

Stream PhmLogger::LogFatal() noexcept
{
    return logger_r.LogFatal();
}

Stream PhmLogger::LogError() noexcept
{
    return logger_r.LogError();
}

Stream PhmLogger::LogWarn() noexcept
{
    return logger_r.LogWarn();
}

Stream PhmLogger::LogInfo() noexcept
{
    return logger_r.LogInfo();
}

Stream PhmLogger::LogDebug() noexcept
{
    return logger_r.LogDebug();
}

Stream PhmLogger::LogVerbose() noexcept
{
    return logger_r.LogVerbose();
}

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
