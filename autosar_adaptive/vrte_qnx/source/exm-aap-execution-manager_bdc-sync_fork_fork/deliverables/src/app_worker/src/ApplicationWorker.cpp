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

/// @file        ApplicationWorker.cpp
/// @brief       Implementation of the ApplicationController class
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#include "apw/ApplicationWorker.hpp"
#include "ara/core/string.h"
#include "log/Debug.hpp"
#include "log/ILog.hpp"

namespace exm
{
namespace apw
{

ApplicationWorker::ApplicationWorker(IAppInstanceLauncher& appLauncher_, rep::ICriticalError& criticalError_)
        : IAppInstanceWorker(),
          utils::IThread(),
          requestArray(),
          appLauncher(appLauncher_),
          criticalError(criticalError_),
          NotificationThread(),
          NotificationChannel(),
          RequestGuard(),
          isStarted(false),
          cancelFlag(0U)
{
}

// clang-format off
// This heap allocation occurs in the startup phase of exm-daemon therefore is accepted because it happens before MachineFG startup.
// clang-format on
StdReturnType ApplicationWorker::StartAppInst(const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler)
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

StdReturnType
ApplicationWorker::StartCheckingForUnexpectedTermination(const AppInstId appInstId, IAppInstanceWorkerNotificator* const handler)
{
    if ((appInstId < AppInstId::FIRST_VALID_ID) || (handler == nullptr))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ApplicationWorkerRequest* const request = GetFreeRequest(handler);

    if (request == nullptr)
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else if (request->StartCheckingForUnexpectedTermination(appLauncher, appInstId) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        // Nothing to do
    }

    return StdReturnType::OK;
}

StdReturnType ApplicationWorker::StopAppInst(const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler)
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

    cancelFlag.store(1U);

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
        cancelFlag.store(0U);
    }

    return StdReturnType::OK;
}

void ApplicationWorker::routine()
{
    while (cancelFlag.load() < 1U)
    {
        StdReturnType const ret = NotificationChannel.WaitForNewData(WAIT_FOR_NEW_DATA_TIMEOUT);

        switch (ret)
        {
            case StdReturnType::OK:
            {
                ApplicationWorkerMessage message;
                uint32_t bytesRead = 0U;

// clang-format off
                /* RULECHECKER_comment(6, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true) */
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.
                #    pragma CTC SKIP
                #endif
                if (NotificationChannel.Read(reinterpret_cast<uint8_t*>(&message), &bytesRead, static_cast<uint32_t>(sizeof(message)))
                    != StdReturnType::OK)
                {
                    criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                    log::Log(Severity::ERROR, "ApplicationWorker::HandleRequests() - error while reading data");
                    cancelFlag.fetch_add(static_cast<unsigned char>(1));
                    continue;
                }
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang format on
                
                if (bytesRead != sizeof(message))
                {
                    criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                    exm::log::MessageString log_message;
                    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                            "ApplicationWorker::HandleRequests() - wrong data size read: bytesRead=%d instead of %lu", bytesRead, sizeof(message)));

                    log::Log(Severity::ERROR, log_message.AsStr());
                    cancelFlag.fetch_add(static_cast<unsigned char>(1));
                    continue;
                }
                if (message.workerRequest == nullptr)
                {
                    criticalError.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                    log::Log(Severity::ERROR, "ApplicationWorker::HandleRequests() - workerRequest is a nullptr!");
                    cancelFlag.fetch_add(static_cast<unsigned char>(1));
                    continue;
                }
                if (message.workerRequest->Notify(message.appInstId, message.appInstStatus, message.termState) != StdReturnType::OK)
                {
                    criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
                    log::Log(Severity::ERROR, "ApplicationWorker::HandleRequests() - Not able to Notify");
                    cancelFlag.fetch_add(static_cast<unsigned char>(1));
                    continue;
                }
                // clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UT can not cover true state as this is running in a separate thread.Uncovered route is reviewed that it matches method design>
                #    pragma CTC SKIP
                #endif
                
                if (FreeRequest(message.workerRequest)
                    != StdReturnType::OK) // Not covered: This is running in a separate thread and the only way to cover it is to break the
                                          // mutex, but due to the polling nature of this, this is too non-deterministic.
                {
                    criticalError.report(
                            rep::ICriticalError::CriticalError::SERVICE_ERROR); // Not covered: This is running in a separate thread and the
                                                                                // only way to cover it is to break the mutex, but due to
                                                                                // the polling nature of this, this is too
                                                                                // non-deterministic.
                    log::Log(Severity::ERROR, "ApplicationWorker::HandleRequests() - Not able to free the request");
                    cancelFlag.fetch_add(static_cast<unsigned char>(1)); // Not covered: This is running in a separate thread and the only way to cover it is to break the mutex,
                                             // but due to the polling nature of this, this is too non-deterministic.
                    continue; // Not covered: This is running in a separate thread and the only way to cover it is to break the mutex, but
                              // due to the polling nature of this, this is too non-deterministic.
                }
                
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on

                DEBUG_INFO("ApplicationWorker::HandleRequests() - successfully notified new message");
            }
            break;

            case StdReturnType::TIMEOUT:
            {
                // do nothing and continue
            }
            break;

            default:
            {
                criticalError.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                log::Log(
                        Severity::ERROR,
                        "ApplicationWorker::HandleRequests() - unexpected error while waiting for new "
                        "data!");
                cancelFlag.fetch_add(static_cast<unsigned char>(1));
            }
            break;
        }
    }
}

ApplicationWorkerRequest* ApplicationWorker::GetFreeRequest(IAppInstanceWorkerNotificator* const handler)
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
