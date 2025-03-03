//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationWorker.cpp
/// @brief       Implementation of the ApplicationController class
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#include "apw/ApplicationWorker.hpp"

#include "log/Debug.hpp"

namespace exm
{
namespace apw
{

ApplicationWorker::ApplicationWorker(
    IAppInstanceLauncher& appLauncher_, rep::ICriticalError& criticalError_)
    : IAppInstanceWorker()
    , utils::IThread()
    , requestArray()
    , appLauncher(appLauncher_)
    , criticalError(criticalError_)
    , NotificationThread()
    , NotificationChannel()
    , RequestGuard()
    , isStarted(false)
    , cancelFlag(0U)
{
}

ApplicationWorker::~ApplicationWorker() // Not covered: Only the deleting destructor is not covered. We don't use the heap.
{
    // left empty
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType ApplicationWorker::StartAppInst(
    const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler)
{
    if ((appInstId < AppInstId::FIRST_VALID_ID) || (handler == nullptr))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    else if (!isStarted)
    {
        return StdReturnType::INVALID_STATE;
    }
    else
    {
        // Nothing to do
    }

    ApplicationWorkerRequest* const request = GetFreeRequest(handler);

    if (request == nullptr)
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else if (request->Start(appLauncher, appInstId) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        // Nothing to do
    }

    return StdReturnType::OK;
}

StdReturnType ApplicationWorker::StopAppInst(
    const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler)
{
    if ((appInstId < AppInstId::FIRST_VALID_ID) || (handler == nullptr))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    else if (!isStarted)
    {
        return StdReturnType::INVALID_STATE;
    }
    else
    {
        // Nothing to do
    }

    ApplicationWorkerRequest* const request = GetFreeRequest(handler);

    if (request == nullptr)
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else if (request->Stop(appLauncher, appInstId) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        // Nothing to do
    }

    return StdReturnType::OK;
}

StdReturnType ApplicationWorker::Start(const utils::Pipe& pipe_)
{
    if ((pipe_.read_fd < 0) || (pipe_.write_fd < 0))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (isStarted)
    {
        // here we return "invalid state" to recognize if the pipe server is already up or not.
        return StdReturnType::INVALID_STATE;
    }
    // Initialize the channel, the read fd is non-blocking
    if (NotificationChannel.Init(pipe_.read_fd, pipe_.write_fd, true) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }
    for (uint32_t i = 0U; i < MAX_APP_WORKER_REQUESTS; i++)
    {
        requestArray[i].Init(NotificationChannel);
    }

    const char* const name = "EM_AppWorker";

    if (NotificationThread.create(*this, name) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }

    isStarted = true;

    return StdReturnType::OK;
}

StdReturnType ApplicationWorker::Cancel()
{
    if ((!isStarted))
    {
        return StdReturnType::INVALID_STATE;
    }

    cancelFlag = 1U;

    return StdReturnType::OK;
}

StdReturnType ApplicationWorker::Join()
{
    if (!isStarted)
    {
        return StdReturnType::INVALID_STATE;
    }
    else if (NotificationThread.join() != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        isStarted = false;
        cancelFlag = 0U;
    }

    return StdReturnType::OK;
}

void ApplicationWorker::routine()
{
    while (cancelFlag < 1U)
    {
        StdReturnType const ret = NotificationChannel.WaitForNewData(WAIT_FOR_NEW_DATA_TIMEOUT);

        switch (ret)
        {
            case StdReturnType::OK:
            {
                ApplicationWorkerMessage message;
                uint32_t bytesRead = 0U;

                if (NotificationChannel.Read(
                        reinterpret_cast<uint8_t*>(&message), &bytesRead, sizeof(message))
                    != StdReturnType::OK)
                {
                    criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                    log::Log(Severity::ERROR, "ApplicationWorker::HandleRequests() - error while reading data");
                    cancelFlag++;
                    continue;
                }
                if (bytesRead != sizeof(message))
                {
                    criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                    log::Log(Severity::ERROR, 
                        "ApplicationWorker::HandleRequests() - wrong data size read: bytesRead=%d "
                        "instead of %lu",
                        bytesRead,
                        sizeof(message));
                    cancelFlag++;
                    continue;
                }
                if (message.workerRequest == nullptr)
                {
                    criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                    log::Log(Severity::ERROR, 
                        "ApplicationWorker::HandleRequests() - workerRequest is a nullptr!");
                    cancelFlag++;
                    continue;
                }
                if (message.workerRequest->Notify(message.appInstId, message.appInstStatus, message.termState)
                    != StdReturnType::OK)
                {
                    criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
                    log::Log(Severity::ERROR, "ApplicationWorker::HandleRequests() - Not able to Notify");
                    cancelFlag++;
                    continue;
                }
                if (FreeRequest(message.workerRequest) != StdReturnType::OK) // Not covered: This is running in a separate thread and the only way to cover it is to break the mutex, but due to the polling nature of this, this is too non-deterministic.
                {
                    criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR); // Not covered: This is running in a separate thread and the only way to cover it is to break the mutex, but due to the polling nature of this, this is too non-deterministic.
                    log::Log(Severity::ERROR, 
                        "ApplicationWorker::HandleRequests() - Not able to free the request");
                    cancelFlag++; // Not covered: This is running in a separate thread and the only way to cover it is to break the mutex, but due to the polling nature of this, this is too non-deterministic.
                    continue;     // Not covered: This is running in a separate thread and the only way to cover it is to break the mutex, but due to the polling nature of this, this is too non-deterministic.
                }

                DEBUG_INFO(
                    "ApplicationWorker::HandleRequests() - successfully notified new message");
            }
            break;

            case StdReturnType::TIMEOUT:
            {
                // do nothing and continue
            }
            break;

            case StdReturnType::GENERAL_ERROR:
            default:
            {
                criticalError.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                log::Log(Severity::ERROR, 
                    "ApplicationWorker::HandleRequests() - unexpected error while waiting for new "
                    "data!");
                cancelFlag++;
            }
            break;
        }
    }
}

ApplicationWorkerRequest*
ApplicationWorker::GetFreeRequest(IAppInstanceWorkerNotificator* const handler)
{
    ApplicationWorkerRequest* ret = nullptr;

    if (StdReturnType::OK != RequestGuard.Lock())
    {
        criticalError.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
    }
    else
    {
        for (uint32_t i = 0U; i < MAX_APP_WORKER_REQUESTS; i++)
        {
            if (requestArray[i].ReserveIfPossible(handler))
            {
                ret = &requestArray[i];
                break;
            }
        }

        if (StdReturnType::OK != RequestGuard.Unlock())
        {
            criticalError.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        }
    }

    return ret;
}

StdReturnType ApplicationWorker::FreeRequest(ApplicationWorkerRequest* const workerRequest)
{
    StdReturnType ret = StdReturnType::OK;

    if (nullptr == workerRequest)
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else if (StdReturnType::OK != RequestGuard.Lock())
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        workerRequest->Free();

        if (StdReturnType::OK != RequestGuard.Unlock())
        {
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

} // namespace apw
} // namespace exm
