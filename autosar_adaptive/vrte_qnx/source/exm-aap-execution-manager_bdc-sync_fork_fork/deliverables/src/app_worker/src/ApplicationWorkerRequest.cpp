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

/// @file        ApplicationWorkerRequest.cpp
/// @brief       ApplicationWorkerRequest implementation
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#include "apw/ApplicationWorkerRequest.hpp"
#include "log/Debug.hpp"
#include "apl/IProcess.hpp"

namespace exm
{
namespace apw
{

ApplicationWorkerRequest::ApplicationWorkerRequest()
        : IAppInstanceLauncherNotificator(),
          handler(nullptr),
          channel(),
          channelInitialized(false),
          expectedAppInstId(AppInstId::INVALID),
          expectedAppInstStatus(AppInstStatus::ERROR),
          mutex()
{
    // Left empty
}

void ApplicationWorkerRequest::Init(utils::IpcChannel& channel_)
{
    channel = channel_;
    channelInitialized = true;
}

StdReturnType ApplicationWorkerRequest::AppInstStatusChanged(
        const AppInstId& appInstId_, const AppInstStatus& appInstStatus_, const apl::IProcess::AppTermState termState_)
{
    if (!channelInitialized)
    {
        log::Log(Severity::ERROR, "ApplicationWorkerRequest::AppInstStatusChanged - channel is not initialized");
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        ApplicationWorkerMessage message;
        message.workerRequest = this;
        message.appInstId = appInstId_;
        message.appInstStatus = appInstStatus_;
        message.termState = termState_;

        /* RULECHECKER_comment(1, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte
         * (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true) */
        if (channel.Write(reinterpret_cast<uint8_t*>(&message), static_cast<uint32_t>(sizeof(message))) != StdReturnType::OK)
        {
            log::Log(
                    Severity::ERROR,
                    "ApplicationWorkerRequest::AppInstStatusChanged - error while writing on the "
                    "channel");
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}

StdReturnType ApplicationWorkerRequest::Start(IAppInstanceLauncher& appLauncher, const AppInstId appInstId_)
{
    StdReturnType ret = mutex.Lock();
    if (StdReturnType::OK != ret)
    {
        return ret;
    }
    expectedAppInstId = appInstId_;
    expectedAppInstStatus = AppInstStatus::RUNNING;
    static_cast<void>(mutex.Unlock());
    return appLauncher.StartAppInst(appInstId_, this);
}

StdReturnType ApplicationWorkerRequest::StartCheckingForUnexpectedTermination(IAppInstanceLauncher& appLauncher, const AppInstId appInstId_)
{
    StdReturnType ret = mutex.Lock();
    if (StdReturnType::OK != ret)
    {
        return ret;
    }
    expectedAppInstId = appInstId_;
    expectedAppInstStatus = AppInstStatus::ERROR;
    static_cast<void>(mutex.Unlock());
    return appLauncher.StartCheckingForUnexpectedTermination(appInstId_, this);
}

StdReturnType ApplicationWorkerRequest::Stop(IAppInstanceLauncher& appLauncher, const AppInstId appInstId_)
{
    StdReturnType ret = mutex.Lock();
    if (StdReturnType::OK != ret)
    {
        return ret;
    }
    expectedAppInstId = appInstId_;
    expectedAppInstStatus = AppInstStatus::TERMINATED;
    static_cast<void>(mutex.Unlock());
    return appLauncher.StopAppInst(appInstId_, this);
}

StdReturnType ApplicationWorkerRequest::Notify(
        const AppInstId appInstId_, const AppInstStatus appInstStatus_, const apl::IProcess::AppTermState termState_)
{
    StdReturnType ret = mutex.Lock();
    if (StdReturnType::OK != ret)
    {
        return ret;
    }
    if ((appInstId_ < AppInstId::FIRST_VALID_ID) || (nullptr == handler.load()))
    {
        static_cast<void>(mutex.Unlock());
        return StdReturnType::FATAL_ERROR;
    }
    else if (appInstId_ != expectedAppInstId)
    {
        static_cast<void>(mutex.Unlock());
        return StdReturnType::FATAL_ERROR;
    }
    else if ((AppInstStatus::RUNNING == expectedAppInstStatus) && (AppInstStatus::TERMINATED == appInstStatus_))
    {
        static_cast<void>(mutex.Unlock());
        return StdReturnType::FATAL_ERROR;
    }
    else if ((AppInstStatus::TERMINATED == expectedAppInstStatus) && (AppInstStatus::RUNNING == appInstStatus_))
    {
        static_cast<void>(mutex.Unlock());
        return StdReturnType::FATAL_ERROR;
    }
    static_cast<void>(mutex.Unlock());
    handler.load()->AppInstStatusChanged(appInstId_, appInstStatus_, termState_);

    return StdReturnType::OK;
}

bool ApplicationWorkerRequest::ReserveIfPossible(IAppInstanceWorkerNotificator* const handler_)
{
    if (nullptr == handler.load())
    {
        // We reserve by writing on the handler pointer
        handler.store(handler_);
        return true;
    }

    return false;
}

void ApplicationWorkerRequest::Free()
{
    // Free the request by assigning nullptr to the handler pointer.
    handler.store(nullptr);
}
} // namespace apw
} // namespace exm
