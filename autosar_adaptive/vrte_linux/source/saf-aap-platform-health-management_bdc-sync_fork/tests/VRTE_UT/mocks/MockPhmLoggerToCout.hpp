//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKPHMLOGGERTOCOUT_HPP_INCLUDED
#define MOCKPHMLOGGERTOCOUT_HPP_INCLUDED

#include <iostream>

#include "ara/core/string_view.h"
#include "log/bosch/vrte/saf/logging/PhmLogger.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

Logger& CreateLogger(ara::core::StringView f_context, ara::core::StringView f_description) noexcept
{
    static_cast<void>(f_context);
    static_cast<void>(f_description);
    static Logger logger;
    return logger;
}

PhmLogger::PhmLogger(ara::core::StringView f_context, ara::core::StringView f_description) noexcept(true) :
    logger_r(CreateLogger(f_context, f_description))
{
}

PhmLogger& PhmLogger::getLogger(const EContext f_context) noexcept(true)
{
    static PhmLogger factoryLogger("Fcty", "Context for error/info logging from PHM Factory");
    static PhmLogger supervisionLogger("Sprv", "Context for error/info logging from PHM Supervision");
    static PhmLogger recoveryLogger("Rcvy", "Context for error/info logging from PHM Recovery");
    static PhmLogger watchdogLogger("Wdg", "Context for error/info logging from PHM Watchdog");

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

#endif
