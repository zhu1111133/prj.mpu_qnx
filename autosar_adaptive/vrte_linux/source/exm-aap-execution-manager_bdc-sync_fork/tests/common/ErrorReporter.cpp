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
/// @file   ErrorReporter.cpp
/// @brief  This file holds implementation of API, that can be used to publish error information
/// from error hooks.
///         This information can be later collected by monitoring software.
//=============================================================================

#include "ErrorReporter.hpp"
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

namespace exm
{
namespace testing
{

const char* ErrorReporter::fifo = "/var/exmErrorReporter";

ErrorReporter::ErrorReporter()
{
    // nothing to be done
}

ErrorReporter::~ErrorReporter()
{
    // nothing to be done
}

const char* ErrorReporter::ComChannelName() { return fifo; }

void ErrorReporter::PrintTestFailedMessage(const char* errmsg)
{
    printf(
        "\n-----------------------------\nTEST_RESULT=FAIL --> %s\n-----------------------------\n",
        errmsg);
}

void ErrorReporter::ReportAppError(
    IApplicationError::ApplicationError errortype, AppInstId appid, const void* const errordata)
{
    int fd;
    ErrorReporter_DataPackage dataPackage;

    if (access(fifo, F_OK) == 0)
    {
        // OK client exist, we can report;
        fd = open(fifo, O_WRONLY | O_NONBLOCK);

        // open only success if there is already a read end opened (see POSIX)
        if (fd >= 0)
        {
            dataPackage.type = ErrorReporter_DataType::APP_ERROR;

            switch (errortype)
            {
                case IApplicationError::ApplicationError::GENERAL_ERROR:
                    dataPackage.appErrorPayload.error = ErrorReporter_AppError::GENERAL_ERROR;
                    break;
                case IApplicationError::ApplicationError::ENTER_TIMEOUT:
                    dataPackage.appErrorPayload.error = ErrorReporter_AppError::ENTER_TIMEOUT;
                    break;
                case IApplicationError::ApplicationError::EXIT_TIMEOUT:
                    dataPackage.appErrorPayload.error = ErrorReporter_AppError::EXIT_TIMEOUT;
                    break;
                case IApplicationError::ApplicationError::UNEXPECTED_TERMINATION:
                    dataPackage.appErrorPayload.error
                        = ErrorReporter_AppError::UNEXPECTED_TERMINATION;
                    break;
                case IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR:
                    dataPackage.appErrorPayload.error = ErrorReporter_AppError::CHANGE_TO_RUNNING_ERROR;
                    break;
                case IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR:
                    dataPackage.appErrorPayload.error = ErrorReporter_AppError::CHANGE_TO_TERMINATING_ERROR;
                    break;
                case IApplicationError::ApplicationError::FATAL_ERROR:
                    dataPackage.appErrorPayload.error = ErrorReporter_AppError::FATAL_ERROR;
                    break;
                default:
                    dataPackage.appErrorPayload.error
                        = ErrorReporter_AppError::ERROR_REPORTER_RESERVED;
                    break;
            }

            dataPackage.appErrorPayload.appid = appid;
            (void)errordata; // we only support nullptr here

            // please note that following write can still cause some troubles
            // for example client can die thus closing the reading end, or won't read messages and
            // we overfill pipe if this happen I would assume we have more serious problems (thus
            // error reporting / recovery is limited)
            ssize_t ret;
            ret = write(fd, &dataPackage, sizeof(dataPackage));
            if (ret < static_cast<ssize_t>(sizeof(dataPackage)))
            {
                PrintTestFailedMessage(
                    "ReportAppError(): could not write all the data to the communication channel");
            }

            close(fd);
        }
        else
        {
            PrintTestFailedMessage("ReportAppError(): could not open communication channel");
        }
    }
    else
    {
        PrintTestFailedMessage("ReportAppError(): communication channel doesn't exist");
    }
}

void ErrorReporter::ReportCriticalError(ICriticalError::CriticalError errortype)
{
    int fd;
    ErrorReporter_DataPackage dataPackage;

    if (access(fifo, F_OK) == 0)
    {
        // OK client exist, we can report;
        fd = open(fifo, O_WRONLY | O_NONBLOCK);

        // open only success if there is already a read end opened (see POSIX)
        if (fd >= 0)
        {
            dataPackage.type = ErrorReporter_DataType::CRITICAL_ERROR;

            switch (errortype)
            {
                case ICriticalError::CriticalError::GENERAL_ERROR:
                    dataPackage.criticalErrorPayload.error
                        = ErrorReporter_CriticalError::GENERAL_ERROR;
                    break;
                case ICriticalError::CriticalError::SERVICE_ERROR:
                    dataPackage.criticalErrorPayload.error
                        = ErrorReporter_CriticalError::SERVICE_ERROR;
                    break;
                case ICriticalError::CriticalError::OUT_OF_RESOURCE:
                    dataPackage.criticalErrorPayload.error
                        = ErrorReporter_CriticalError::OUT_OF_RESOURCE;
                    break;
                case ICriticalError::CriticalError::TIMEOUT:
                    dataPackage.criticalErrorPayload.error = ErrorReporter_CriticalError::TIMEOUT;
                    break;
                case ICriticalError::CriticalError::INVALID_ARGUMENT:
                    dataPackage.criticalErrorPayload.error
                        = ErrorReporter_CriticalError::INVALID_ARGUMENT;
                    break;
                case ICriticalError::CriticalError::POSIX_ERROR:
                    dataPackage.criticalErrorPayload.error
                        = ErrorReporter_CriticalError::POSIX_ERROR;
                    break;
                case ICriticalError::CriticalError::INVALID_STATE:
                    dataPackage.criticalErrorPayload.error
                        = ErrorReporter_CriticalError::INVALID_STATE;
                    break;
                default:
                    dataPackage.criticalErrorPayload.error
                        = ErrorReporter_CriticalError::ERROR_REPORTER_RESERVED;
                    break;
            }

            // see ReportAppError() for info about what can go wrong here
            ssize_t ret;
            ret = write(fd, &dataPackage, sizeof(dataPackage));
            if (ret < static_cast<ssize_t>(sizeof(dataPackage)))
            {
                PrintTestFailedMessage(
                    "ReportCriticalError(): could not write all the data to the communication "
                    "channel");
            }

            close(fd);
        }
        else
        {
            PrintTestFailedMessage("ReportCriticalError(): could not open communication channel");
        }
    }
    else
    {
        PrintTestFailedMessage("ReportCriticalError(): communication channel doesn't exist");
    }
}

} /* namespace exm */
} /* namespace testing */
