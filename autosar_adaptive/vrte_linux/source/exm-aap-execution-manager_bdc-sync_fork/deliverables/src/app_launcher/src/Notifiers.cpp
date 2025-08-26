//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Notifiers.cpp
/// @brief     Type Definition: Notifiers
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#include "Notifiers.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace apl
{

Notifiers::Notifiers(const AppInstId appInstId)
    : cancelNotificator(nullptr)
    , finishNotificator(nullptr)
    , appId(appInstId)
    , finishStatus(AppInstStatus::ERROR)
    , operationCompletionTime(0U)
    , termState(apl::IProcess::AppTermState::TERM_SUCCESS)
{
    // left empty
}

Notifiers::Notifiers(const AppInstId appInstId, const apl::IProcess::AppTermState termState)
    : cancelNotificator(nullptr)
    , finishNotificator(nullptr)
    , appId(appInstId)
    , finishStatus(AppInstStatus::ERROR)
    , operationCompletionTime(0U)
    , termState(termState)
{
    // left empty
}

Notifiers::~Notifiers()
{
    // left empty
}

void Notifiers::Call(AplAccessor& accessor)
{
    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.
    // First call the old notificated instance to cancel ...
    if (nullptr != cancelNotificator)
    {
        DEBUG_INFO_F(
            "Call() - Call cancel notifier for application with id=%d",
            static_cast<int32_t>(appId));
        ret = cancelNotificator->AppInstStatusChanged(appId, AppInstStatus::CANCELLED, termState);
        if (ret != StdReturnType::OK)
        {
            log::AppLog(Severity::ERROR, appId, "Notifiers::Call() - cancel notifier failed");
            accessor.criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        }
    }

    // ... then call the new notificated instance
    if (nullptr != finishNotificator)
    {
        DEBUG_INFO_F(
            "Call() - Call finish notifier for application with id=%d, status=%d",
            static_cast<int32_t>(appId),
            static_cast<int32_t>(finishStatus));
        ret = finishNotificator->AppInstStatusChanged(appId, finishStatus, termState);
        if (ret != StdReturnType::OK)
        {
            log::AppLog(Severity::ERROR, appId, "Notifiers::Call() - finish notificator failed");
            accessor.criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        }
    }
}

void Notifiers::SetCancelNotifier(IAppInstanceLauncherNotificator* const notificator)
{
    cancelNotificator = notificator;
}

void Notifiers::SetCompleteNotifier(
    IAppInstanceLauncherNotificator* const notificator, const AppInstStatus status)
{
    finishNotificator = notificator;
    finishStatus = status;
}

void Notifiers::SetOperationCompletionTime(uint64_t timeInMs)
{
    operationCompletionTime = timeInMs;
}

uint64_t Notifiers::GetOperationCompletionTime()
{
    return operationCompletionTime;
}

} /* namespace apl */
} /* namespace exm */
