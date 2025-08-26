//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        StateReporter.cpp
/// @brief       Implemnetation of the StateReporter class
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#include "prd_base/StateReporter.hpp"
#include "exclt/ExecutionClientImpl.hpp"

#include "utils/Types.hpp"
#include "log/Debug.hpp"
#include "utils/EnVariables.hpp"
#include "utils/Try.hpp"

#include <fcntl.h>
#include <unistd.h>

#include "utils/c/errno.hpp"         //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp"        //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace prd
{
StateReporter::StateReporter(rep::ICriticalError& repRef, fds::IFileDescriptor& fdGetter_)
    : IThread()
    , pollfdArray() //PRQA S 2427 # This is of structure type which is defined outside ExM.
    , appIdArray()
    , stateNotif(repRef)
    , PollInterruptionPipe()
    , iprocess(nullptr)
    , criticalError(repRef)
    , fdGetter(fdGetter_)
    , thread()
    , expectation()
    , isStarted(false)
    , cancelStateReporter(false)
    , nOfProcesses(static_cast<uint32_t>(0))
{
    // initialize the whole pollfdArray[] array
    for (uint32_t i = 0U; i < (MAX_PROCESSES + 1U); i++)
    {
        pollfdArray[i].fd = -1;
        /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
        pollfdArray[i].events = POLLIN;
        pollfdArray[i].revents = 0;
    }

    // initialize the whole pollfdArray[] array
    for (uint32_t i = 0U; i < MAX_PROCESSES; i++)
    {
        appIdArray[i] = AppInstId::INVALID;
    }
}

StateReporter::~StateReporter()
{
    // left empty
}

StdReturnType StateReporter::Start(apl::IProcess* iproc)
{

    if (isStarted)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (nullptr == iproc)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if (InitPollInterruptionPipe() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (stateNotif.Start(*iproc) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    const char* const name = "EM_StateReporter";

    if (thread.create(*this, name) != StdReturnType::OK)
    {
        // The other thread already started, make sure we end it properly, so
        // that there is no inconsistency with one thread being started and the
        // other isn't.
        if (stateNotif.Cancel() == StdReturnType::OK) // Not covered: We can't easily cover this. The only way the thread fails to get cancelled here is if the thread failed while we tried to start the second thread, which is too non-deterministic to cover.
        {
            (void) stateNotif.Join(); // The function return value is of no relevance: The software is already in an error path, so that, independent of the function return value, an error will be returned anyway.
        }
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        isStarted = true;
        iprocess = iproc;
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::SetNonBlocking(const FileDesc fd_read)
{
    constexpr Integer fcntlError = -1;
    Integer flags = fcntl(fd_read, F_GETFL);
    if (fcntlError == flags)
    {
        log::Log(Severity::ERROR, "setNonBlocking() - Error reading flags from fd_read file descriptor.");
        return StdReturnType::GENERAL_ERROR;
    }
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    flags |= O_NONBLOCK; // PRQA S 3003 # This bitwise operation is documented and prescribed by the
                         // Posix standard
    Integer const rv = fcntl(fd_read, F_SETFL, flags);
    if (fcntlError == rv)
    {
        log::Log(Severity::ERROR, "setNonBlocking() - Error setting flags for fd_read file descriptor.");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::InitPollInterruptionPipe()
{
    if (fdGetter.GetNewPipe(PollInterruptionPipe) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else if (SetNonBlocking(PollInterruptionPipe.read_fd) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Do nothing
    }

    pollfdArray[MAX_PROCESSES].fd = PollInterruptionPipe.read_fd;

    return StdReturnType::OK;
}

StdReturnType StateReporter::Join()
{
    if (!isStarted)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else if (thread.join() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Do nothing
    }

    if (stateNotif.Join() != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    isStarted = false;

    // If the thread ever cancelled itself, cancelling it manually through the
    // StateReporter's public method will "store" the cancellation state until
    // the next time the thread gets spawned, which will immediately cancel it.
    // So to prevent this, we make sure there is no outstanding cancellation.
    cancelStateReporter = false;

    return StdReturnType::OK;
}

StdReturnType StateReporter::Cancel()
{
    if (!isStarted)
    {
        log::Log(Severity::WARN, "Not possible to cancel, StateReporter is not started");
        return StdReturnType::GENERAL_ERROR;
    }

    const StdReturnType ret = stateNotif.Cancel();

    cancelStateReporter = true;

    return ret;
}

void StateReporter::routine()
{
    while (!cancelStateReporter)
    {
        constexpr uint32_t POLLFDARRAYSIZE = (sizeof(pollfdArray)) / (sizeof(struct pollfd));

        const Integer pollRetVal = poll(pollfdArray, POLLFDARRAYSIZE, static_cast<Integer>(POLL_TIMEOUT)); //PRQA S 3840 #POLLFDARRAYSIZE (poll fd array size) is passed as a parameter to guarantee proper array operation

        if (pollRetVal < 0)
        {
            log::Log(Severity::ERROR, "Handle(): error while polling; errno='%s'", strerror(errno));

            criticalError.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
            cancelStateReporter = true;
        }
        else if (pollRetVal == 0)
        {
            // timeout of poll() syscall
            // we go directly back to the poll()
        }
        else
        {
            HandlePipes();
        }
    }

    cancelStateReporter = false;
}

void StateReporter::HandlePipes()
{
    if (HandleInterruptionPipe() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "Handle(): error in HandleInterruptionPipe()");

        criticalError.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        cancelStateReporter = true;
    }
    else if (HandleReportingPipes() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "Handle(): error in HandleReportingPipes()");

        criticalError.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        cancelStateReporter = true;
    }
    else
    {
        // Do nothing
    }
}

StdReturnType StateReporter::HandleReportingPipes()
{
    for (uint32_t i = 0U; i < MAX_PROCESSES; i++)
    {
        bool isDataAvailable = false;

        if (IsReadDataAvailable(pollfdArray[i], isDataAvailable) != StdReturnType::OK) // Not covered: We can't reliably make poll fail in a specific way.
        {
            log::Log(Severity::ERROR,
                "HandleReportingPipes(): error while checking for data on the interruption pipe");
            return StdReturnType::GENERAL_ERROR;
        }
        else if (isDataAvailable)
        {
            DEBUG_INFO_F(
                "HandleReportingPipes(): data available on read end %d with index %d",
                pollfdArray[i].fd,
                i);

            if (ReportStateChange(appIdArray[i], pollfdArray[i].fd) != StdReturnType::OK)
            {
                TRY(ReportClientFeedback(statusfdArray[i], StdReturnType::INVALID_STATE));
                return StdReturnType::GENERAL_ERROR;
            } else {
                TRY(ReportClientFeedback(statusfdArray[i], StdReturnType::OK));
            }
        }
        else
        {
            // Do nothing
        }
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::ReportClientFeedback(FileDesc descriptor, StdReturnType response){
    uint32_t wroteBytes = write(descriptor, &response, sizeof(response)); 

    if (wroteBytes != sizeof(response)) {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::ReportStateChangesIfPossible(const AppInstId appId)
{
    if (AppInstId::INVALID == appId)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    uint32_t procIndex = GetProcessIndex(appId);

    if (InvalidProcessIndex == procIndex)
    {
        // If no state change is possible, don't do anything
        return StdReturnType::OK;
    }
    else
    {
        // Report the state change
        return ReportStateChange(appId, pollfdArray[procIndex].fd);
    }
}

StdReturnType StateReporter::ReportStateChange(const AppInstId appId, const FileDesc fd)
{
    char rx_buffer[PIPE_BUF]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++
                              // STL library
    const ssize_t nCharRead = read(fd, rx_buffer, sizeof(rx_buffer)); //PRQA S 3840 #size of the rx buffer is passed as a parameter to guarantee proper array operation
    if (nCharRead < 0)
    {
        if ((EAGAIN == errno) || (EWOULDBLOCK == errno)) //PRQA S 3224 #errno is used to check for error on  read POSIX call.  // Not covered: Depending on whether EWOULDBLOCK and EAGAIN are the same, errno can either never at the same time not be both or be both.
        {
            DEBUG_INFO("ReportStateChange(): nothing to do on this pipe");
        }
        else
        {
            log::Log(Severity::ERROR,
                "ReportStateChange(): error while reading the pipe; errno='%s'", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }
    }
    // We expect the report never to exceed 2 bytes per Process
    // todo: why??? Refer to the specific SWS
    else if (nCharRead > 2)
    {
        // Ignore the received data, it may be errorneous.
        // This is no critical error, as it was generated by the application.
        // App error would be reported in the APL.
        log::Log(Severity::WARN, "ReportStateChange(): too much data reported");
    }
    else
    {
        for (ssize_t i = 0; i < nCharRead; i++)
        {
            StateNotification::Type type = StateNotification::Type::UNEXPECTED;

            switch (rx_buffer[i])
            {
                case static_cast<uint8_t>(exm::exclt::ExecutionState::kRunning):
                {
                    type = StateNotification::Type::RUNNING;    // SWS_EM_01004
                    break;
                }
                case static_cast<uint8_t>(exm::exclt::ExecutionState::kTerminating):    // SWS_EM_01005, SWS_EM_01405
                {
                    type = StateNotification::Type::TERMINATING;
                    break;
                }
                default:
                {
                    log::Log(Severity::WARN, "ReportStateChange(): wrong data reported");
                    break;
                }
            }

            if (StdReturnType::OK != stateNotif.Send(appId, type))
            {
                log::Log(Severity::ERROR,
                    "ReportStateChange(): error while sending RUNNING notification; errno='%s'",
                    strerror(errno));
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::HandleInterruptionPipe()
{
    bool isInterruptionDataAvailable = false;

    // First, check if the "interruption pipe" received data.
    if (IsReadDataAvailable(pollfdArray[INTERRUPTION_FD_IDX], isInterruptionDataAvailable)
        != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "Handle(): error while checking for data on the interruption pipe");

        return StdReturnType::GENERAL_ERROR;
    }

    if (isInterruptionDataAvailable)
    {
        DEBUG_INFO("Handle(): received data on the interruption pipe");

        InterruptionMessage message;
        const ssize_t nCharRead
            = read(pollfdArray[INTERRUPTION_FD_IDX].fd, &message, sizeof(InterruptionMessage));
        if (nCharRead < 0)
        {
            if ((EAGAIN == errno) || (EWOULDBLOCK == errno)) //PRQA S 3224 #errno is used to check for error on  read POSIX call. // Not covered: Depending on whether EWOULDBLOCK and EAGAIN are the same, errno can either never at the same time not be both or be both.
            {
                DEBUG_INFO("HandleInterruptionPipe(): nothing to do on this pipe");
            }
            else
            {
                log::Log(Severity::ERROR,
                    "HandleInterruptionPipe(): error while reading the pipe; errno='%s'",
                    strerror(errno));
                return StdReturnType::GENERAL_ERROR;
            }
        }
        else if (nCharRead != sizeof(InterruptionMessage)) // PRQA S 3143 # If the signed variable
                                                           // nCharRead is negative, this check is
                                                           // not performed
        {
            log::Log(Severity::ERROR, "HandleInterruptionPipe(): not expected amount of data passed");
            return StdReturnType::GENERAL_ERROR;
        }
        else
        {
            // Do nothing
        }

        if (InsertProcess(message.get_appid()) != StdReturnType::OK)
        {
            log::Log(Severity::ERROR,
                "HandleInterruptionPipe(): insert process failed; errno='%s'", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }

        if (StdReturnType::OK != expectation.BroadcastOneCall())
        {
            log::Log(Severity::ERROR,
                "HandleInterruptionPipe(): BroadcastOneCall() failed; errno='%s'", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::IsReadDataAvailable(struct pollfd& poll_fd, bool& isDataAvailable)
{

    isDataAvailable = false;
    /* RULECHECKER_comment(1, 1, check_bitop_type, "These are standard library macros and don't have a unsigned at the API level.", true); */
    constexpr Short errorFlags = POLLERR | POLLHUP;
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    constexpr Short readyFlags = POLLIN;

    /* RULECHECKER_comment(1, 6, check_bitop_type, "These are standard library macros and don't have a unsigned at the API level.", true); */
    if ((poll_fd.revents & errorFlags) != 0) // PRQA S 3003 # This bitwise operation is documented
                                             // and prescribed by the Posix standard
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else if ((poll_fd.revents & readyFlags) != 0) // PRQA S 3003 # This bitwise operation is
                                                  // documented and prescribed by the Posix standard
    {
        isDataAvailable = true;
    }
    else
    {
        // Do nothing
    }

    return StdReturnType::OK;
}
StdReturnType StateReporter::PrepareProcess(const AppInstId appId)
{
    if (!isStarted)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if (nOfProcesses >= MAX_PROCESSES)
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    if (!HasProcess(appId))
    {
        const InterruptionMessage message(appId);

        if (StdReturnType::OK != expectation.IncrementExpectationsBy(1))
        {
            log::Log(Severity::ERROR,
                "PrepareProcess(): IncrementExpectationsBy(1) failed; errno='%s'", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }

        // Interrupt the poll.
        // The state reporter thread will insert the new app in the pollfd array ...
        const ssize_t sizeIntMessage = static_cast<ssize_t>(sizeof(InterruptionMessage));
        if (write(PollInterruptionPipe.write_fd, &message, sizeof(InterruptionMessage))
            != sizeIntMessage)
        {
            log::Log(Severity::ERROR,
                "PrepareProcess(): not able to write on the interruption pipe; errno='%s'",
                strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }

        // ... then it will signal this thread back. In this way, the Process preparation is
        // synchron.
        if (StdReturnType::OK != expectation.StartWaiting(POLL_TIMEOUT, nullptr))
        {
            log::Log(Severity::ERROR, "PrepareProcess(): StartWaiting() failed; errno='%s'", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

StdReturnType StateReporter::DirectReportState(const AppInstId appId, StateNotification::Type type)
{
    return stateNotif.Send(appId, type);
}

StdReturnType StateReporter::DirectReportState(
    const AppInstId appId,
    StateNotification::Type type,
    apl::IProcess::AppTermState termState,
    siginfo_t& info)
{
    return stateNotif.Send(appId, type, termState, info);
}

uint32_t StateReporter::GetProcessIndex(const AppInstId appId)
{
    uint32_t found = InvalidProcessIndex;

    for (uint32_t i = 0U; i < nOfProcesses; i++)
    {
        if (appId == appIdArray[i])
        {
            found = i;
            break;
        }
    }

    return found;
}

bool StateReporter::HasProcess(const AppInstId appId)
{
    bool found = false;

    for (uint32_t i = 0U; i < nOfProcesses; i++)
    {
        if (appId == appIdArray[i])
        {
            found = true;
            break;
        }
    }

    return found;
}

StdReturnType StateReporter::InsertProcess(const AppInstId appId)
{
    StdReturnType ret = StdReturnType::OK;

    if (nOfProcesses >= MAX_PROCESSES)
    {
        ret = StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else if (!HasProcess(appId))
    {
        utils::Pipe reportingPipe;
        utils::Pipe statusPipe;

        if (fdGetter.GetNewPipe(
                reportingPipe,
                appId,
                fds::IFileDescriptor::PipeInheritance::WRITE_END,
                utils::EXE_CLIENT_ENV_VAR)
            != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "PrepareProcess(): get new pipe failed; errno='%s'", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }
        else if (SetNonBlocking(reportingPipe.read_fd) != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "PrepareProcess(): set non blocking failed; errno='%s'", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }
        else
        {
            // Nothing to do
        }

        if (fdGetter.GetNewPipe(
                statusPipe,
                appId,
                fds::IFileDescriptor::PipeInheritance::READ_END,
                utils::EXE_CLIENT_R_ENV_VAR)
            != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "PrepareProcess(): get new pipe failed; errno='%s'", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }
        else
        {
            // Nothing to do
        }

        appIdArray[nOfProcesses] = appId;
        pollfdArray[nOfProcesses].fd = reportingPipe.read_fd;
        statusfdArray[nOfProcesses] = statusPipe.write_fd;

        nOfProcesses++;

        DEBUG_INFO_F(
            "PrepareProcess(): prepared process %d with pipe={%d,%d}",
            static_cast<Integer>(appId),
            reportingPipe.read_fd,
            reportingPipe.write_fd);
    }
    else
    {
        // It is not an error, if the Process was already present.
    }

    return ret;
}
}
}
