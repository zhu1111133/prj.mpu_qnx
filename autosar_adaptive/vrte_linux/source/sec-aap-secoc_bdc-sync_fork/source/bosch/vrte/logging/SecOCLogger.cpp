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

#include "SecOCLogger.hpp"

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace logging
{

SecOCLogger::SecOCLogger(const ara::core::StringView ctxId,
                         const ara::core::StringView ctxDescription,
                         ara::log::LogLevel ctxDefLogLevel):
    mLogger(ara::log::CreateLogger(ctxId, ctxDescription, ctxDefLogLevel))
{
}

/* RULECHECKER_comment(4, 1, check_static_object_dynamic_initialization, "SecOCLogger \
object is initialized with static qualifier for singleton access", true_low) */
SecOCLogger& SecOCLogger::GetLogger(ara::log::LogLevel ctxDefLogLevel)
{
    static  SecOCLogger logger(kCtxId, kCtxDesc, ctxDefLogLevel);

    // Always return a working logger
    return logger;
}

Stream SecOCLogger::LogFatal() noexcept
{
    return mLogger.LogFatal();
}

Stream SecOCLogger::LogError() noexcept
{
    return mLogger.LogError();
}

Stream SecOCLogger::LogWarn() noexcept
{
    return mLogger.LogWarn();
}

Stream SecOCLogger::LogInfo() noexcept
{
    return mLogger.LogInfo();
}

Stream SecOCLogger::LogDebug() noexcept
{
    return mLogger.LogDebug();
}

Stream SecOCLogger::LogVerbose() noexcept
{
    return mLogger.LogVerbose();
}

} // namespace logging
} // namespace sec
} // namespace vrte
} // namespace bosch
