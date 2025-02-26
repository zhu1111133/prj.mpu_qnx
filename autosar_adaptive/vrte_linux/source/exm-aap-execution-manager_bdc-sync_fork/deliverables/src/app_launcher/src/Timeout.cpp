//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Timeout.cpp
/// @brief     Implementation of the Timeout class
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#include "apl/Timeout.hpp"
#include "utils/Try.hpp"

namespace exm
{
namespace apl
{

Timeout::Timeout()
    : timeout(nullptr), timeout_active(false), is_reporting(false), skip_next_cancel(false)
{
}

Timeout::~Timeout() {}

StdReturnType Timeout::Initialize(utils::ITimeoutServer& timeoutServer)
{
    // Now allocate a timeout object, if not already done.
    if (nullptr == timeout)
    {
        TRY_MSG(timeoutServer.GetNew(&timeout), "Not possible to get a new timeout object");
    }

    return StdReturnType::OK;
}

StdReturnType Timeout::Start_StartingTimeout(
    uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data)
{
    timeout_active = true;

    if (is_reporting)
    {
        TRY_MSG(
            timeout->Start(time_ms, timeout_notificator, data),
            "Not possible to start the starting timeout");
    }
    else
    {
        skip_next_cancel = true;
    }

    return StdReturnType::OK;
}

StdReturnType Timeout::Start_StoppingTimeout(
    uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data)
{
    skip_next_cancel = false;
    timeout_active = true;

    TRY_MSG(
        timeout->Start(time_ms, timeout_notificator, data),
        "Not possible to start the stopping timeout");

    return StdReturnType::OK;
}

StdReturnType Timeout::Cancel()
{
    if ((!skip_next_cancel) && (timeout_active))
    {
        TRY_MSG(timeout->Cancel(), "Not possible to cancel timeout");
    }

    skip_next_cancel = false;
    timeout_active = false;

    return StdReturnType::OK;
}

void Timeout::TimeoutExpired() { timeout_active = false; }

} /* namespace apl */
} /* namespace exm */
