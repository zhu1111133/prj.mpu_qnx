//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   ErrorMonitor.cpp
/// @brief  This file holds implementation of API that collects information published from error
/// hooks and translates this
///         to mock calls. This way we can set expectation on mock calls that are invoked in
///         different process.
//=============================================================================

#include "ErrorMonitor.hpp"
#include "ErrorReporter.hpp"
#include <fcntl.h>
#include <poll.h>

namespace exm
{
namespace testing
{

ErrorMonitor::ErrorMonitor(
    Mock_IApplicationError& appErrorMock, Mock_ICriticalError& criticalErrorMock)
    : threadData(appErrorMock, criticalErrorMock)
{
    int ret;

    // lets be pessimistic by default...
    working_object = false;

    ret = pthread_create(&monitoringThread, NULL, MonitoringThread, &threadData);
    if (0 == ret)
    {
        // we need to give the monitoring thread some CPU time (so it can create fifo)
        threadData.expectation.IncrementExpectationsBy(1);
        threadData.expectation.StartWaiting(50, nullptr);

        // even if timeout happened we still need to mark this object as working
        // this is need so destructor will destroy the thread
        working_object = true;
    } // else --> nothing to do, working_object is already false
}

ErrorMonitor::~ErrorMonitor()
{
    if (working_object)
    {
        // let monitoring tread know that we want to finish
        threadData.terminateFlag = true;

        pthread_join(monitoringThread, nullptr);
    }
}

StdReturnType ErrorMonitor::IncrementExpectationsBy(const uint32_t amount)
{
    return threadData.expectation.IncrementExpectationsBy(amount);
}

StdReturnType ErrorMonitor::StartWaiting(const uint32_t ms_relative_timeout)
{
    return threadData.expectation.StartWaiting(ms_relative_timeout, nullptr);
}

void* ErrorMonitor::MonitoringThread(void* data)
{
    if (nullptr == data)
    {
        ADD_FAILURE()
            << "MonitoringThread didn't receive a valid pointer. Aborting monitoring now.";
        return nullptr;
    }

    ThreadData* threadData = static_cast<ThreadData*>(data);
    ErrorReporter_DataPackage dataPackage;
    struct pollfd files[1];
    int ret;
    ssize_t dataPackageSize;

    if (access(ErrorReporter::ComChannelName(), F_OK) != 0)
    {
        // fifo doesn't exist this mean we can become the working instance

        dataPackageSize = sizeof(dataPackage);
        // no error checking here, if this fail then open will fail too
        mkfifo(ErrorReporter::ComChannelName(), 0666);

        files[0].fd = open(ErrorReporter::ComChannelName(), O_RDONLY | O_NONBLOCK);
        files[0].events = POLLIN;

        // communication channel should be ready now, let's signal this to the constructor
        threadData->expectation.SignalOneCall();

        if (files[0].fd >= 0)
        {
            while (!threadData->terminateFlag)
            {
                // check if data available with 10 milliseconds timeout
                ret = poll(files, 1, 10);

                // only attempt read if poll said that there is something ready for us (ret > 0)
                // and returned events (revents) had some overlap with requested events (events)
                if ((ret > 0) && ((files[0].events & files[0].revents) != 0))
                {
                    ret = read(files[0].fd, &dataPackage, dataPackageSize);
                    if (ret == dataPackageSize)
                    {
                        // got full data package, let process it
                        switch (dataPackage.type)
                        {
                            case ErrorReporter_DataType::APP_ERROR:
                                ErrorMonitor::ProcessAppErrorPackage(dataPackage, *threadData);
                                break;
                            case ErrorReporter_DataType::CRITICAL_ERROR:
                                ErrorMonitor::ProcessCriticalErrorPackage(dataPackage, *threadData);
                                break;
                            default:
                                ADD_FAILURE() << "Unrecognized ErrorReporter_DataPackage arrived.";
                                break;
                        }
                    }
                    else
                    {
                        // poll on QNX always insist that there is something ready to be read from
                        // FIFO even if this is not the case... this often causes read to return 0
                        // (there was nothing in FIFO), or even -1 (an error occurred) please note
                        // that this was newer observed on Linux
                        if (ret > 0)
                        {
                            // ret bigger than 0 and smaller than dataPackageSize (i.e. we actually
                            // have a partial package)
                            ADD_FAILURE() << "Partial ErrorReporter_DataPackage arrived.";
                        }
                    }
                } // else --> timeout or some error, so let's wrap around
            }

            close(files[0].fd);
        }

        unlink(ErrorReporter::ComChannelName());
    }

    threadData->terminateFlag = false;

    return nullptr;
}

void ErrorMonitor::ProcessAppErrorPackage(
    ErrorReporter_DataPackage& dataPackage, ThreadData& threadData)
{
    if (ErrorReporter_DataType::APP_ERROR == dataPackage.type)
    {
        switch (dataPackage.appErrorPayload.error)
        {
            case ErrorReporter_AppError::GENERAL_ERROR:
                threadData.appErrorMock.report(
                    IApplicationError::ApplicationError::GENERAL_ERROR,
                    dataPackage.appErrorPayload.appid,
                    nullptr);
                // let the others know that we got a error call
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_AppError::ENTER_TIMEOUT:
                threadData.appErrorMock.report(
                    IApplicationError::ApplicationError::ENTER_TIMEOUT,
                    dataPackage.appErrorPayload.appid,

                    nullptr);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_AppError::EXIT_TIMEOUT:
                threadData.appErrorMock.report(
                   IApplicationError::ApplicationError::EXIT_TIMEOUT,
                   dataPackage.appErrorPayload.appid,
                   nullptr);
                threadData.expectation.SignalOneCall();
                  break;
            case ErrorReporter_AppError::UNEXPECTED_TERMINATION:
                threadData.appErrorMock.report(
                    IApplicationError::ApplicationError::UNEXPECTED_TERMINATION,
                    dataPackage.appErrorPayload.appid,
                    nullptr);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_AppError::CHANGE_TO_RUNNING_ERROR:
                threadData.appErrorMock.report(
                    IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR,
                    dataPackage.appErrorPayload.appid,

                    nullptr);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_AppError::CHANGE_TO_TERMINATING_ERROR:
                 threadData.appErrorMock.report(
                    IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR,
                    dataPackage.appErrorPayload.appid,
                    nullptr);
                 threadData.expectation.SignalOneCall();
                 break;
            case ErrorReporter_AppError::TERMINATE_TIMEOUT_ERROR:
                 threadData.appErrorMock.report(
                     IApplicationError::ApplicationError::TERMINATE_TIMEOUT_ERROR,
                     dataPackage.appErrorPayload.appid,
                     nullptr);
                 threadData.expectation.SignalOneCall();
                 break;
            case ErrorReporter_AppError::TERMINATE_ERROR:
                 threadData.appErrorMock.report(
                     IApplicationError::ApplicationError::TERMINATE_TIMEOUT_ERROR,
                     dataPackage.appErrorPayload.appid,
                     nullptr);
                 threadData.expectation.SignalOneCall();
                 break;
            case ErrorReporter_AppError::FATAL_ERROR:
                threadData.appErrorMock.report(
                    IApplicationError::ApplicationError::FATAL_ERROR,
                    dataPackage.appErrorPayload.appid,
                    nullptr);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_AppError::ERROR_REPORTER_RESERVED:
                ADD_FAILURE() << "Unrecognized application error had been reported.";
                break;
            default:
                ADD_FAILURE() << "Corrupted data package for application error arrived.";
                break;
        }
    }
    else
    {
        ADD_FAILURE() << "Error during processing ErrorReporter_DataPackage.";
    }
}

void ErrorMonitor::ProcessCriticalErrorPackage(
    ErrorReporter_DataPackage& dataPackage, ThreadData& threadData)
{
    if (ErrorReporter_DataType::CRITICAL_ERROR == dataPackage.type)
    {
        switch (dataPackage.criticalErrorPayload.error)
        {
            case ErrorReporter_CriticalError::GENERAL_ERROR:
                threadData.criticalErrorMock.report(ICriticalError::CriticalError::GENERAL_ERROR);
                // let the others know that we got a error call
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_CriticalError::SERVICE_ERROR:
                threadData.criticalErrorMock.report(ICriticalError::CriticalError::SERVICE_ERROR);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_CriticalError::OUT_OF_RESOURCE:
                threadData.criticalErrorMock.report(ICriticalError::CriticalError::OUT_OF_RESOURCE);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_CriticalError::TIMEOUT:
                threadData.criticalErrorMock.report(ICriticalError::CriticalError::TIMEOUT);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_CriticalError::INVALID_ARGUMENT:
                threadData.criticalErrorMock.report(
                    ICriticalError::CriticalError::INVALID_ARGUMENT);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_CriticalError::POSIX_ERROR:
                threadData.criticalErrorMock.report(ICriticalError::CriticalError::POSIX_ERROR);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_CriticalError::INVALID_STATE:
                threadData.criticalErrorMock.report(ICriticalError::CriticalError::INVALID_STATE);
                threadData.expectation.SignalOneCall();
                break;
            case ErrorReporter_CriticalError::ERROR_REPORTER_RESERVED:
                ADD_FAILURE() << "Unrecognized critical error had been reported.";
                break;
            default:
                ADD_FAILURE() << "Corrupted data package for critical error arrived.";
                break;
        }
    }
    else
    {
        ADD_FAILURE() << "Error during processing ErrorReporter_DataPackage.";
    }
}

} /* namespace exm */
} /* namespace testing */
