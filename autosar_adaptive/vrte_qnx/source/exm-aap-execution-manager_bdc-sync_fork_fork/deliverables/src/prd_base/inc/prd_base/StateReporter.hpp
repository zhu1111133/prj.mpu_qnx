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

/// @file        StateReporter.hpp
/// @brief       Definition of the StateReporter class
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#ifndef _STATEREPORTER_HPP_INCLUDED
#define _STATEREPORTER_HPP_INCLUDED

// interfaces
#include "apl/IProcess.hpp"
#include "fds/IFileDescriptor.hpp"
#include "rep/ICriticalError.hpp"

#include "prd_base/ProcessDriverConfig.hpp"
#include "prd_base/StateNotification.hpp"

#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Thread.hpp"
#include "utils/c/limits.hpp" //wrapper to prevent direct inclusion of libc headers

#include "ara/core/map.h"
#include "pipc_sa/pimp/Socket.hpp"
#include "utils/PipcChannel.hpp"
#include "utils/Mutex.hpp"
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"

#include <atomic>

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
    StateReporter(rep::ICriticalError& repRef, fds::IFileDescriptor& fdGetter_);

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
    /// @return OK : process to report status started successfully
    ///         GENERAL_ERROR : when process already started
    ///         INVALID_ARGUMENTS : id invalid
    ///         INSUFFICIENT_RESOURCES : Maximum number of processes limit reached
    StdReturnType PrepareProcess(const AppInstId appId);

    /// @brief Sends feedback response to the exec client
    /// @param  appId of the process to which we send the response
    /// @param  response the response to send
    /// @return OK : everything worked as expected
    ///         GENERAL_ERROR : message couldn't be sent
    StdReturnType ReportClientFeedback(const AppInstId appId, StdReturnType response);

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
    StdReturnType
    DirectReportState(const AppInstId appId, StateNotification::Type type, apl::IProcess::AppTermState termState, siginfo_t& info);

private:
    /// @brief a map in which we store the app ids of the processes and their coresponding struct with sockets
    utils::PmrMap<AppInstId, pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE>*> m_processes;

    /// @brief an array of sockets
    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> sockets[MAX_PROCESSES];

    /// @brief guard for map insertion
    utils::Mutex guard;

    /// @brief state notifier object
    StateNotification stateNotif;

    /// @brief interface between APL and PRD
    apl::IProcess* iprocess;

    /// @brief critical error handling interface
    rep::ICriticalError& criticalError;

    /// @brief file decriptor interface object to create new pipes
    fds::IFileDescriptor& fdGetter;

    /// @brief thread object
    utils::Thread thread;

    /// @brief whether state reporter has started
    bool isStarted;

    /// @brief stop state reporter thread
    std::atomic<bool> cancelStateReporter;

    /// @brief number of processes created to report process states
    uint32_t nOfProcesses;

    /// @brief Read data from the socket queue.
    /// @param[out]   message    Message to be read
    /// @param[in]    appId      Application id of app for which socket is required
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  NOT_APPLICABLE  The queue is empty, no new message
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ReadNextMessage(PipcMessage& message, const AppInstId appId);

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

    /// @brief The routine to report state change of a process
    /// @param appId application id of the process whose state is checked
    /// @return OK : state change notified without any error
    /// GENERAL_ERROR : error while reading pipe or
    ///                 error while sending status notification to higher layers
    StdReturnType ReportStateChange(const AppInstId appId);

    /// @brief routine to send status report to higher layers
    ///
    /// This routine checks for data in reporting pipe, if valid length of
    /// data is available then state reporting reoutine is done.
    /// @return OK: State reported successfully if data was in reporting pipe
    /// GENERAL_ERROR : error while checking data on pipe or
    ///                 error while reporting state change
    StdReturnType HandleReportingPipes();

    /// @brief Call the HandlerReportingPipe routine
    /// stops the routine() if some errors occurred in HandlerReportingPipe
    void HandleRepPipes();

    /// @brief State reporter routine
    ///
    /// This routine polls for data and handles the need for interruption
    /// and status reporting of already running processes
    void routine() override;
};

} // namespace prd
} // namespace exm

#endif
