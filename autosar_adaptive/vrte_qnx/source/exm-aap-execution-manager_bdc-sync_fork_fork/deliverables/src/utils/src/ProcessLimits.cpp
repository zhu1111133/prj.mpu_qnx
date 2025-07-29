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
/// @file      ProcessLimits.cpp
/// @brief
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Yohan Pistor

#include "utils/ProcessLimits.hpp"
#include "log/ILog.hpp"
#include "utils/Try.hpp"

namespace exm
{
namespace utils
{

StdReturnType ProcessLimits::PushLimit(const utils::ProcessLimit& plimit)
{
    if (plimit.IsOfType(ProcessLimit::LimitType::INVALID))
    {
        log::Log(Severity::WARN, "ProcessLimits::PushLimit() - Limit type is invalid");

        return StdReturnType::GENERAL_ERROR;
    }

    if (IsLimitAlreadySet(plimit.GetLimitType()))
    {
        log::Log(Severity::WARN, "ProcessLimits::PushLimit() - Limit is already set");

        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(limits.try_push_back(plimit), "ProcessLimits::PushLimit() Failed to push new process limit");

    return StdReturnType::OK;
}

void ProcessLimits::ClearLimit()
{
    limits.clear();
}

StdReturnType ProcessLimits::GetLimitByType(ProcessLimit::LimitType type_, ProcessLimit::LimitValue& value_) const
{
    for (auto& limit : limits)
    {
        if (limit.IsOfType(type_))
        {
            value_ = limit.GetLimitValue();
            return StdReturnType::OK;
        }
    }

    return StdReturnType::INVALID_STATE;
}

bool ProcessLimits::IsLimitAlreadySet(ProcessLimit::LimitType type_) const
{
    for (auto& limit : limits)
    {
        if (limit.IsOfType(type_))
        {
            return true;
        }
    }

    return false;
}

} // namespace utils
} /* namespace exm */
