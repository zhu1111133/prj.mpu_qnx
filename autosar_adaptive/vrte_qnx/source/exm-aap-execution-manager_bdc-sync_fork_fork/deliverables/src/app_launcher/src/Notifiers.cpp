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

/// @file      Notifiers.cpp
/// @brief     Type Definition: Notifiers
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#include "Notifiers.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include "ara/core/string.h"

namespace exm
{
namespace apl
{

Notifiers::Notifiers(const AppInstId appInstId)
        : cancelNotificator(nullptr),
          finishNotificator(nullptr),
          appId(appInstId),
          finishStatus(AppInstStatus::ERROR),
          operationCompletionTime(0U),
          termState(apl::IProcess::AppTermState::TERM_SUCCESS)
{
    // left empty
}

Notifiers::Notifiers(const AppInstId appInstId, const apl::IProcess::AppTermState termState)
        : cancelNotificator(nullptr),
          finishNotificator(nullptr),
          appId(appInstId),
          finishStatus(AppInstStatus::ERROR),
          operationCompletionTime(0U),
          termState(termState)
{
    // left empty
}

void Notifiers::Call(AplAccessor& accessor)
{
    // First call the old notificated instance to cancel ...
    if (nullptr != cancelNotificator)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "Call() - Call cancel notifier for application with id=%d", static_cast<int32_t>(appId)));

        DEBUG_INFO_F(log_message.AsStr());
        if (cancelNotificator->AppInstStatusChanged(appId, AppInstStatus::CANCELLED, termState) != StdReturnType::OK)
        {
            log::AppLog(Severity::ERROR, appId, "Notifiers::Call() - cancel notifier failed");
            accessor.criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        }
    }

    // ... then call the new notificated instance
    if (nullptr != finishNotificator)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "Call() - Call finish notifier for application with id=%d, status=%d",
                static_cast<int32_t>(appId),
                finishStatus));

        DEBUG_INFO_F(log_message.c_str());
        if (finishNotificator->AppInstStatusChanged(appId, finishStatus, termState) != StdReturnType::OK)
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

void Notifiers::SetCompleteNotifier(IAppInstanceLauncherNotificator* const notificator, const AppInstStatus status)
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
