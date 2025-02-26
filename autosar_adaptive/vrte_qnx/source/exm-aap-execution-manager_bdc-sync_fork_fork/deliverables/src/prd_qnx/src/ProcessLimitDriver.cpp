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

/// @file        ProcessLimitDriver.cpp
/// @brief       Driver for posix rlimits on QNX
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Yohan Pistor

#include "prd/ProcessLimitDriver.hpp"
#include "log/Debug.hpp"
#include "utils/Try.hpp"
#include "log/ILog.hpp"

#include "utils/c/errno.hpp"
#include <sys/resource.h>
#include "ara/core/string.h"

namespace exm
{
namespace prd
{

StdReturnType ProcessLimitDriver::SetProcessLimits(const utils::ProcessLimits& plimits)
{
// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as SetRLimit always returns OK for LimitType::STACK and cannot be forced to fail>
    #    pragma CTC SKIP
    #endif 

    TRY_MSG(SetRLimit(plimits, utils::ProcessLimit::LimitType::STACK), "SetProcessLimits() - Failed to set process limit STACK");

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    TRY_MSG(SetRLimit(plimits, utils::ProcessLimit::LimitType::CPU), "SetProcessLimits() - Failed to set process limit CPU");

    TRY_MSG(SetRLimit(plimits, utils::ProcessLimit::LimitType::ADDRESSSPACE),
            "SetProcessLimits() - Failed to set process limit ADDRESSSPACE");

    TRY_MSG(SetRLimit(plimits, utils::ProcessLimit::LimitType::HEAP), "SetProcessLimits() - Failed to set process limit HEAP");

    return StdReturnType::OK;
}

StdReturnType ProcessLimitDriver::SetRLimit(const utils::ProcessLimits& plimits, utils::ProcessLimit::LimitType plimit_type)
{
    utils::ProcessLimit::LimitValue limitValue = 0U;

    StdReturnType const rv = plimits.GetLimitByType(plimit_type, limitValue);

    if (rv == StdReturnType::OK)
    {
        if (limitValue > 0U)
        {
            rlimit limits;
            limits.rlim_max = limitValue;
            int32_t rlimit_type = 0;

            limits.rlim_cur = limits.rlim_max; // The soft limit defines the current resource limit for the process.
                                               // It can be changed by the process to any value, which is less or equal than the hard limit.

            if (MapProcessLimitTypeToRlimitType(plimit_type, rlimit_type) == StdReturnType::OK)
            {
                if (setrlimit(rlimit_type, &limits) != 0)
                {
                    exm::log::MessageString log_message;
                    static_cast<void>(
                            log_message.TryPrintIntoAsFarAsPossible("SetRLimit() - Failed to set rlimit errno: %s", strerror(errno)));

                    log::Log(Severity::ERROR, log_message.AsStr());

                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
        else
        {
            log::Log(Severity::ERROR, "SetRLimit() - Unsupported process limit type");
            return StdReturnType::OK;
        }
    }

    return StdReturnType::OK;
}

StdReturnType ProcessLimitDriver::GetProcessLimits(utils::ProcessLimits& plimits)
{
    TRY_MSG(GetRLimit(plimits, utils::ProcessLimit::LimitType::CPU), "GetProcessLimits() - Failed to get process limit CPU");

    TRY_MSG(GetRLimit(plimits, utils::ProcessLimit::LimitType::ADDRESSSPACE),
            "GetProcessLimits() - Failed to get process limit ADDRESSSPACE");

    TRY_MSG(GetRLimit(plimits, utils::ProcessLimit::LimitType::HEAP), "GetProcessLimits() - Failed to get process limit HEAP");

    return StdReturnType::OK;
}

StdReturnType ProcessLimitDriver::GetRLimit(utils::ProcessLimits& plimits, utils::ProcessLimit::LimitType plimit_type)
{
    rlimit limits;

    int32_t rlimit_type = 0;

    TRY_MSG(MapProcessLimitTypeToRlimitType(plimit_type, rlimit_type), "GetRLimit() - Unsupported rlimit type");

    if (getrlimit(rlimit_type, &limits) != 0)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("GetRLimit() - Failed to get rlimit errno: %s", strerror(errno)));

        log::Log(Severity::ERROR, log_message.AsStr());

        return StdReturnType::GENERAL_ERROR;
    }

    const utils::ProcessLimit limit(plimit_type, limits.rlim_max);

    TRY_MSG(plimits.PushLimit(limit), "GetRLimit() - Failed to push limit");

    return StdReturnType::OK;
}

StdReturnType ProcessLimitDriver::MapProcessLimitTypeToRlimitType(utils::ProcessLimit::LimitType plimit_type, int32_t& rlimit_type)
{
    StdReturnType retVal = StdReturnType::OK;

    switch (plimit_type)
    {
        case utils::ProcessLimit::LimitType::ADDRESSSPACE:
        {
            rlimit_type = RLIMIT_AS;
            break;
        }
        case utils::ProcessLimit::LimitType::CPU:
        {
            rlimit_type = RLIMIT_CPU;
            break;
        }
        case utils::ProcessLimit::LimitType::STACK:
        {
            log::Log(Severity::ERROR, "ProcessLimitDriver: Stack process limits not supported for QNX");
            retVal = StdReturnType::GENERAL_ERROR; // Due to QNX limitations the stack rlimit is currently not supported
            break;
        }
        case utils::ProcessLimit::LimitType::HEAP:
        {
            rlimit_type = RLIMIT_DATA;
            break;
        }
        default:
        {
            retVal = StdReturnType::GENERAL_ERROR;
            break;
        }
    }

    return retVal;
}

} // namespace prd
} // namespace exm
