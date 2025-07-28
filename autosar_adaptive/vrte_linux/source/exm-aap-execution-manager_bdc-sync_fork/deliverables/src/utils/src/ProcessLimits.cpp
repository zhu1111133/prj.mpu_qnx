//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ProcessLimits.cpp
/// @brief
/// @copyright Robert Bosch GmbH  2020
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
    if(plimit.IsOfType(ProcessLimit::LimitType::INVALID))
    {
        log::Log(Severity::WARN, "ProcessLimits::PushLimit() - Limit type is invalid");

        return StdReturnType::GENERAL_ERROR;
    }

    if(IsLimitAlreadySet(plimit.GetLimitType()))
    {
        log::Log(Severity::WARN, "ProcessLimits::PushLimit() - Limit is already set");

        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(limits.try_push_back(plimit),"ProcessLimits::PushLimit() Failed to push new process limit");

    return StdReturnType::OK;
}

StdReturnType ProcessLimits::GetLimitByType(ProcessLimit::LimitType type_, ProcessLimit::LimitValue &value_) const
{
    for(auto& limit: limits)
    {
        if(limit.IsOfType(type_))
        {
            value_ = limit.GetLimitValue();
            return StdReturnType::OK;
        }
    }

    return StdReturnType::INVALID_STATE;
}

bool ProcessLimits::IsLimitAlreadySet(ProcessLimit::LimitType type_) const
{
    for(auto& limit: limits)
    {
        if(limit.IsOfType(type_))
        {
            return true;
        }
    }

    return false;
}

} /* namespace fgm */
} /* namespace exm */
