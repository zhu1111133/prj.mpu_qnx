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

/// @file      Operation.cpp
/// @brief     Implementation of the Operation class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#include "apl/Operation.hpp"
#include "Notifiers.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "log/Debug.hpp"

#include "rep/ICriticalError.hpp"
#include "utils/ITimeout.hpp"
#include "utils/ITimeoutServer.hpp"

namespace exm
{
namespace apl
{

Operation::Operation()
        : IOperation(),
          utils::AppContainerElement(),
          currentNotificator(nullptr),
          timeout(),
          currentOpType(Type::NO_OPERATION),
          appId(AppInstId::INVALID),
          operationStartTime(0U)
{
    // left empty
}

IOperation::Type Operation::Get() const
{
    return currentOpType;
}

void Operation::TimeoutExpired()
{
    timeout.TimeoutExpired();
}

StdReturnType Operation::Initialize(utils::ITimeoutServer& timeoutServer)
{
    return timeout.Initialize(timeoutServer);
}

StdReturnType Operation::Initiate(const IOperation::Type op_type, IAppInstanceLauncherNotificator* const notificator)
{
    currentOpType = op_type;
    currentNotificator = notificator;

    return StdReturnType::OK;
}

StdReturnType Operation::ReInitiate(const IOperation::Type op_type)
{
    StdReturnType ret = StdReturnType::OK;

    if (currentOpType == Type::NO_OPERATION)
    {
        // It is not possible to re-initiate an operation that is not currently ongoing.
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        currentOpType = op_type;

        TRY_MSG(timeout.Cancel(), "Operation::ReInitiate() - timeout cancellation failed");
    }

    return ret;
}

StdReturnType Operation::StartTimeout(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, ApplicationInstance* app_inst)
{
    StdReturnType retVal = StdReturnType::OK;

    // get start time stamp
    utils::Time appStartTime;
    TRY_MSG(appStartTime.Now(), "Unable to get the operation's start time");
    operationStartTime = appStartTime.getMs();

    switch (currentOpType)
    {
        case Type::STARTING:
        {
            TRY_MSG(timeout.Start_StartingTimeout(time_ms, timeout_notificator, app_inst),
                    "Operation::StartTimeout() - timeout start failed");
            break;
        }

        case Type::STOPPING:
        {
            TRY_MSG(timeout.Start_StoppingTimeout(time_ms, timeout_notificator, app_inst),
                    "Operation::StartTimeout() - timeout start failed");
            break;
        }

        case Type::NO_OPERATION:
        default:
        {
            retVal = StdReturnType::FATAL_ERROR;
            break;
        }
    }

    return retVal;
}

StdReturnType Operation::Complete(Notifiers& notifiers, AppInstStatus status)
{
    const Type CompletedOp = currentOpType;

    // get end time stamp
    utils::Time appEndTime;
    TRY_MSG(appEndTime.Now(), "Unable to get the operation's completion time");

    if (appEndTime.getMs() < operationStartTime)
    {
        log::Log(exm::Severity::ERROR, "Operation::Complete() : An overflow has occurred.");
        return StdReturnType::GENERAL_ERROR;
    }
    
    // calculate the delta
    notifiers.SetOperationCompletionTime(appEndTime.getMs() - operationStartTime);
    // save it into the notifiers

    notifiers.SetCompleteNotifier(currentNotificator, status);
    currentOpType = Type::NO_OPERATION;
    currentNotificator = nullptr;

    if (Type::NO_OPERATION != CompletedOp)
    {
        TRY_MSG(timeout.Cancel(), "Operation::Complete() - timeout cancellation failed");
    }

    return StdReturnType::OK;
}

StdReturnType Operation::Cancel(Notifiers& notifiers, bool skipCancelTimeout)
{
    const Type CancelledOp = currentOpType;

    notifiers.SetCancelNotifier(currentNotificator);
    currentOpType = Type::NO_OPERATION;
    currentNotificator = nullptr;

    if (Type::NO_OPERATION != CancelledOp)
    {
        if (!skipCancelTimeout)
        {
            TRY_MSG(timeout.Cancel(), "Operation::Complete() - timeout cancellation failed");
        }
    }

    return StdReturnType::OK;
}

bool Operation::isMatching(const AppInstId app_id_)
{
    return (appId == app_id_);
}

void Operation::setAppId(const AppInstId app_id_)
{
    appId = app_id_;
}

} /* namespace apl */
} /* namespace exm */
