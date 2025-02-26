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
/// @brief     Timeout class Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author

#include "utils/Timeout.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace utils
{

Timeout::Timeout()
    : ITimeout(), ITimeoutController(), services(nullptr), notification(nullptr), userData(nullptr), target_time(), inUse(false)
{
    // left empty
}

Timeout::~Timeout()
{
    // left empty
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

void Timeout::init(ITimeoutServices& services_)
{
    services = &services_; // PRQA S 2516 # 'Timeout' objects are instantiated in 'TimeoutServer' only which passes a reference to itself. Owner lifetime is always greater.
}

StdReturnType Timeout::Start(uint32_t const timeoutMs, ITimeoutNotificator& notification_, void* const userData_)
{
    if (nullptr == services)
    {
        log::Log(Severity::ERROR, "Start() - not initialized");
        return StdReturnType::FATAL_ERROR;
    }

    if (StdReturnType::OK != services->Lock())
    {
        log::Log(Severity::ERROR, "Start() - mutex error");
        return StdReturnType::FATAL_ERROR;
    }

    StdReturnType ret = StdReturnType::OK;

    if (inUse)
    {
        log::Log(Severity::WARN, "Start() - already in use");
        ret = StdReturnType::GENERAL_ERROR;
    }
    else
    {
        if (StdReturnType::OK != target_time.Now())
        {
            // todo report error??
            log::Log(Severity::ERROR, "Start() - target_time.Now() failed");
            ret = StdReturnType::FATAL_ERROR;
        }
        else
        {
            ret = target_time.Accumulate(timeoutMs);
            if (StdReturnType::OK == ret)
            {
                inUse = true;
                notification = &notification_; // PRQA S 2516 # The 'TimeoutServer' thread is joined (which is the last time the 'Timeout' objects are used). Thus the pointer lifetime is not an issue
                userData = userData_;
            }
        }
    }

    if (StdReturnType::OK != services->Unlock())
    {
        log::Log(Severity::ERROR, "Start() - mutex error");
        ret = StdReturnType::FATAL_ERROR;
    }

    if (StdReturnType::OK == ret)
    {
        if (StdReturnType::OK != services->InterruptServer())
        {
            log::Log(Severity::ERROR, "Start() - server interruption error");
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

StdReturnType Timeout::Cancel()
{
    StdReturnType ret = StdReturnType::OK;

    if (nullptr == services)
    {
        log::Log(Severity::ERROR, "Cancel() - not initialized");
        ret = StdReturnType::FATAL_ERROR;
    }
    else if (StdReturnType::OK != services->Lock())
    {
        log::Log(Severity::ERROR, "Cancel() - mutex error");
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        if (!inUse)
        {
            log::Log(Severity::WARN, "Cancel() - not in use");
            ret = StdReturnType::GENERAL_ERROR;
        }
        else
        {
            inUse = false;
        }

        if (StdReturnType::OK != services->Unlock())
        {
            log::Log(Severity::ERROR, "Cancel() - mutex error");
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

StdReturnType Timeout::Check(const Time& now, Time& min_abs_time)
{
    StdReturnType ret = StdReturnType::OK;

    if (nullptr == services)
    {
        log::Log(Severity::ERROR, "Cancel() - not initialized");
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        if (StdReturnType::OK != services->Lock())
        {
            log::Log(Severity::ERROR, "Cancel() - mutex error");
            ret = StdReturnType::FATAL_ERROR;
        }
        else
        {
            bool fire = false;

            if (inUse)
            {
                if (now.GreaterOrEqualThan(target_time))
                {
                    fire = true;
                    inUse = false;
                }
                else
                {
                    Time::Min(min_abs_time, target_time);
                }
            }
            else
            {
                // nothing to do
            }

            if (StdReturnType::OK != services->Unlock())
            {
                log::Log(Severity::ERROR, "Cancel() - mutex error");
                ret = StdReturnType::FATAL_ERROR;
            }

            if (fire)
            {
                notification->TimeoutNotification(userData);
            }
        }
    }

    return ret;
}

} /* namespace utils */
} /* namespace exm */
