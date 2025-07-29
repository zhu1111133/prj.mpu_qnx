//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationWorkerRequest.cpp
/// @brief       ApplicationWorkerRequest implementation
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#include "apw/ApplicationWorkerRequest.hpp"
#include "log/Debug.hpp"
#include "apl/IProcess.hpp"


namespace exm
{
namespace apw
{

ApplicationWorkerRequest::ApplicationWorkerRequest()
    : IAppInstanceLauncherNotificator()
    , handler(nullptr)
    , channel()
    , channelInitialized(false)
    , expectedAppInstId(AppInstId::INVALID)
    , expectedAppInstStatus(AppInstStatus::ERROR)
{
    // Left empty
}

ApplicationWorkerRequest::~ApplicationWorkerRequest()
{
    // Left empty
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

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

        if (channel.Write(reinterpret_cast<uint8_t*>(&message), sizeof(message))
            != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, 
                "ApplicationWorkerRequest::AppInstStatusChanged - error while writing on the "
                "channel");
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}

StdReturnType
ApplicationWorkerRequest::Start(IAppInstanceLauncher& appLauncher, const AppInstId appInstId_)
{
    expectedAppInstId = appInstId_;
    expectedAppInstStatus = AppInstStatus::RUNNING;
    return appLauncher.StartAppInst(appInstId_, this);
}

StdReturnType
ApplicationWorkerRequest::Stop(IAppInstanceLauncher& appLauncher, const AppInstId appInstId_)
{
    expectedAppInstId = appInstId_;
    expectedAppInstStatus = AppInstStatus::TERMINATED;
    return appLauncher.StopAppInst(appInstId_, this);
}

StdReturnType
ApplicationWorkerRequest::Notify(const AppInstId appInstId_, const AppInstStatus appInstStatus_, const apl::IProcess::AppTermState termState_)
{
    if ((appInstId_ < AppInstId::FIRST_VALID_ID) || (nullptr == handler))
    {
        return StdReturnType::FATAL_ERROR;
    }
    else if (appInstId_ != expectedAppInstId)
    {
        return StdReturnType::FATAL_ERROR;
    }
    else if (
        (AppInstStatus::RUNNING == expectedAppInstStatus)
        && (AppInstStatus::TERMINATED == appInstStatus_))
    {
        return StdReturnType::FATAL_ERROR;
    }
    else if (
        (AppInstStatus::TERMINATED == expectedAppInstStatus)
        && (AppInstStatus::RUNNING == appInstStatus_))
    {
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        handler->AppInstStatusChanged(appInstId_, appInstStatus_, termState_);
    }

    return StdReturnType::OK;
}

bool ApplicationWorkerRequest::ReserveIfPossible(IAppInstanceWorkerNotificator* const handler_)
{
    if (nullptr == handler)
    {
        // We reserve by writing on the handler pointer
        handler = handler_;
        return true;
    }

    return false;
}

void ApplicationWorkerRequest::Free()
{
    // Free the request by assigning nullptr to the handler pointer.
    handler = nullptr;
}
}
}
