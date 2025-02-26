//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ProcessLimitDriver.cpp
/// @brief       Driver for posix rlimits on QNX
/// @copyright   Robert Bosch GmbH 2020
/// @author      Yohan Pistor

#include "prd/ProcessLimitDriver.hpp"
#include "log/Debug.hpp"
#include "utils/Try.hpp"

#include "utils/c/errno.hpp"
#include <sys/resource.h>

namespace exm
{
namespace prd
{

StdReturnType ProcessLimitDriver::SetProcessLimits(const utils::ProcessLimits& plimits)
{
    TRY_MSG(SetRLimit(plimits, utils::ProcessLimit::LimitType::STACK), "SetProcessLimits() - Failed to set process limit STACK");

    TRY_MSG(SetRLimit(plimits, utils::ProcessLimit::LimitType::CPU), "SetProcessLimits() - Failed to set process limit CPU");

    TRY_MSG(SetRLimit(plimits, utils::ProcessLimit::LimitType::ADDRESSSPACE), "SetProcessLimits() - Failed to set process limit ADDRESSSPACE");

    TRY_MSG(SetRLimit(plimits, utils::ProcessLimit::LimitType::HEAP), "SetProcessLimits() - Failed to set process limit HEAP");

    return StdReturnType::OK;
}

StdReturnType ProcessLimitDriver::SetRLimit(const utils::ProcessLimits& plimits, utils::ProcessLimit::LimitType plimit_type)
{
    utils::ProcessLimit::LimitValue limitValue = 0U;

    StdReturnType const rv = plimits.GetLimitByType(plimit_type, limitValue);

    if (rv == StdReturnType::OK)
    {
        if (limitValue > 0)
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
                    log::Log(Severity::ERROR, "SetRLimit() - Failed to set rlimit errno: %s", strerror(errno));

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

    TRY_MSG(GetRLimit(plimits, utils::ProcessLimit::LimitType::ADDRESSSPACE), "GetProcessLimits() - Failed to get process limit ADDRESSSPACE");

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
        log::Log(Severity::ERROR, "GetRLimit() - Failed to get rlimit errno: %s", strerror(errno));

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
