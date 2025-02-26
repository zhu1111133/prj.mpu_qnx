//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        StateReporter.hpp
/// @brief       Definition of the StateReporter class
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#ifndef _STATEREPORTER_HPP_INCLUDED
#define _STATEREPORTER_HPP_INCLUDED

// interfaces
#include "rep/ICriticalError.hpp"
#include "fds/IFileDescriptor.hpp"
#include "apl/IProcess.hpp"

#include "prd_base/StateNotification.hpp"
#include "prd_base/ProcessDriverConfig.hpp"

#include "utils/Expectations.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/Mutex.hpp"
#include "utils/Thread.hpp"
#include "utils/c/limits.hpp"       //wrapper to prevent direct inclusion of libc headers
#include <poll.h>

namespace exm
{
namespace prd
{

/// @brief Tracks the state of processes and report them to the upper layer.
class StateReporter : utils::IThread
{
public:
    /// @brief Default constructor deleted.
    StateReporter() = delete;

    /// @brief prevent copy construction
    StateReporter(const StateReporter& other) = delete;

    /// @brief prevent copy assignment
    StateReporter& operator=(const StateReporter& other) = delete;

    /// @brief Constructor
    StateReporter(rep::ICriticalError& rep, fds::IFileDescriptor& fdGetter_);

    /// @brief Virtual destructor
    ~StateReporter() override;

    // rule of five
    StateReporter(StateReporter&& other) = delete;
    StateReporter& operator=(StateReporter&& other) = delete;

    /// @brief Start a thread to report process state
    /// @param iproc pointer to interface process between APL and PRD
    /// @warning The provided `iproc` needs to outlive the thread started here.
    /// Make sure `Cancel` and `Join` are called before the lifetime of the
    /// `iproc` ends.
    /// @return        OK : Thread created
    /// GENERAL_ERROR : process already started or
    ///                 error while initializing poll interruption pipe or
    ///                 could not create state notifier thread or
    ///                 could not create state reporter thread
    /// INVALID_ARGUMENTS : iproc is null pointer
    StdReturnType Start(apl::IProcess* iproc);
    /// @brief join threads at end of the functionality
    StdReturnType Join();
    /// @brief cancel thread to stop State reporter
    StdReturnType Cancel();

    /// @brief Prepares the new peocess
    /// @param  appId Id of new process
    /// @warning: This method is not thread safe
    /// @return OK : process to report status started successfully
    ///         GENERAL_ERROR : when process already started
    ///         INVALID_ARGUMENTS : id invalid
    ///         INSUFFICIENT_RESOURCES : Maximum number of processes limit reached
    StdReturnType PrepareProcess(const AppInstId appId);

    /// @brief Sends feedback response to the exec client
    /// @param  descriptor to which to send the message to
    /// @param  response the response to send
    /// @return OK : everything worked as expected
    ///         GENERAL_ERROR : message couldn't be sent
    static StdReturnType ReportClientFeedback(FileDesc descriptor, StdReturnType response);

    /// @brief routine to check validity of application identifier and if valid report state
    /// information
    /// 
    /// @traceid{SWS_EM_01401}@tracestatus{implemented}
    /// @uptrace{RS_EM_00103}
    /// @traceid{SWS_EM_01004}@tracestatus{implemented}
    /// @uptrace{RS_EM_00103}
    /// @param appId the application index for which state reporting is required
    /// @return OK : state reported successfully
    /// GENERAL_ERROR : app identifier is invalid or
    ///                 error while reading reporting pipe or
    ///                 error while sending information via state notifier
    ///
    /// This function will read the file descriptor to check any state reporting by the application.
    /// If yes, it will call the internal API to perform state change.
    StdReturnType ReportStateChangesIfPossible(const AppInstId appId);

    /// @brief Direct report to the StateNotification class
    /// @param appId Application for which we report
    /// @param type Type of the report
    /// @return StdReturnType::OK for success
    /// INSUFFICIENT_RESOURCES : insufficient resources to eport the status(ring buffer full) or
    StdReturnType DirectReportState(const AppInstId appId, StateNotification::Type type);

    /// @brief Direct report to the StateNotification class, including termination information
    /// @param appId Application for which we report
    /// @param type Type of the report
    /// @param termState_ Termination state
    /// @param info_ Termination siginfo_t
    /// @return StdReturnType::OK for success
    StdReturnType DirectReportState(
        const AppInstId appId,
        StateNotification::Type type,
        apl::IProcess::AppTermState termState_,
        siginfo_t& info_);

private:
    /// @brief Interruption index for array which holds polling status
    static constexpr uint32_t INTERRUPTION_FD_IDX = MAX_PROCESSES;

    /// @brief array to hold event based polling status
    struct pollfd pollfdArray[MAX_PROCESSES + 1U];
    
    FileDesc statusfdArray[MAX_PROCESSES];
    /// @brief array to hold application instance identifiers
    AppInstId appIdArray[MAX_PROCESSES];

    /// @brief index variable with invalid process number assigned
    static constexpr uint32_t InvalidProcessIndex = MAX_PROCESSES;

    /// @brief state notifier object
    StateNotification stateNotif;

    /// @brief pipe to poll for interruption from higher layers
    utils::Pipe PollInterruptionPipe;

    /// @brief interface between APL and PRD
    apl::IProcess* iprocess;

    /// @brief critical error handling interface
    rep::ICriticalError& criticalError;

    /// @brief file decriptor interface object to create new pipes
    fds::IFileDescriptor& fdGetter;

    /// @brief thread object
    utils::Thread thread;

    /// @brief expectations object
    utils::Expectations expectation;

    /// @brief whether state reporter has started
    bool isStarted;

    /// @brief stop state reporter thread
    bool cancelStateReporter;

    /// @brief number of processes created to report process states
    uint32_t nOfProcesses;

    /// @brief fetch the process index for an application
    /// @param appId application id of application for which process index need to be checked
    /// @return process index if process found
    ///         invalid process index otherwise
    uint32_t GetProcessIndex(const AppInstId appId);

    /// @brief Routine to check if the state reporting process already created for application
    /// @param appId application id of app for which state reporting process is required
    /// @return TRUE : process found for corresponding app id
    ///         FALSE : state reporting process not found
    bool HasProcess(const AppInstId appId);

    /// @brief Routine to create a state reporting process
    /// @param appId application for which state reporting need to be done
    /// @return OK : process created successfully
    /// INSUFFICIENT_RESOURCES : maximum processes created, limit reached
    /// GENERAL_ERROR : error while creating new state reporting pipe or
    ///                 error while setting pipe non-blocking property or
    ///                 Not expected amount of data in pipe
    StdReturnType InsertProcess(const AppInstId appId);

    /// @brief routine to handle interruption to create new processes
    ///
    /// This routine checks for data in interruption pipe, if valid length of
    /// data is available then new process is inserted in the array to report the state.
    /// @return OK: Process created successfully if data was in interrution pipe
    /// GENERAL_ERROR : error while checking data on pipe or
    ///                 error while reading the pipe or
    ///                 Not expected amount of data in pipe or
    ///                 error while inserting new process failed
    ///                 error while making BroadcastOneCall()
    StdReturnType HandleInterruptionPipe();

    /// @brief The routine to report state change of a process
    /// @param appId application id of the process whose state is checked
    /// @param fd file descriptor of pipe
    /// @return OK : state change notified without any error
    /// GENERAL_ERROR : error while reading pipe or
    ///                 error while sending status notification to higher layers
    StdReturnType ReportStateChange(const AppInstId appId, const FileDesc fd);

    /// @brief routine to send status report to higher layers
    ///
    /// This routine checks for data in reporting pipe, if valid length of
    /// data is available then state reporting reoutine is done.
    /// @return OK: State reported successfully if data was in reporting pipe
    /// GENERAL_ERROR : error while checking data on pipe or
    ///                 error while reporting state change
    StdReturnType HandleReportingPipes();
    /// @brief Check if data is available in the pipe to read
    /// @param poll_fd file descriptor to be read
    /// @param isDataAvailable data availability status in pipe
    /// @return OK : Data is available
    /// GENERAL_ERROR : error during polling for event
    static StdReturnType IsReadDataAvailable(struct pollfd& poll_fd, bool& isDataAvailable);

    /// @brief Initialize poll-interruption resources
    /// @return OK : poll interruption pipe intitialized
    /// GENERAL_ERROR : error in creating and setting up the pipe to non-blocking state
    StdReturnType InitPollInterruptionPipe();

    /// @brief Set the pipe to non-blocking state
    /// @param fd_read file descriptor of pipe
    /// @return OK : successful
    /// GENERAL_ERROR : error in reading file descriptor
    static StdReturnType SetNonBlocking(const FileDesc fd_read);

    void HandlePipes();

    /// @brief State reporter routine
    ///
    /// This routine polls for data and handles the need for interruption
    /// and status reporting of already running processes
    void routine() override;
};
class InterruptionMessage
{
public:
    InterruptionMessage()
        : appid(AppInstId::INVALID)
    {
        static_assert(
            sizeof(InterruptionMessage) < PIPE_BUF,
            "sizeof(InterruptionMessage) is greater than PIPE_BUF");
    }

    explicit InterruptionMessage(const AppInstId appid_)
        : appid(appid_) { }

    ~InterruptionMessage() { }

    /// @brief No copy constructor needed.
    InterruptionMessage(const InterruptionMessage&) = delete;

    /// @brief No copy assignment operator needed.
    InterruptionMessage& operator=(const InterruptionMessage&) = delete;

    // rule of five
    InterruptionMessage(InterruptionMessage&&) = delete;
    InterruptionMessage& operator=(InterruptionMessage&&) = delete;

    AppInstId get_appid(void) const { return appid; };

private:
    AppInstId appid;
};
}
}

#endif
