//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      FuncGroupClient.hpp
///  @brief     Implementation of the StateClient functionality
///  @copyright Robert Bosch GmbH  2018
///  @author    baetz

#ifndef EXM_FUNCGROUPCLIENT_HPP_INCLUDED
#define EXM_FUNCGROUPCLIENT_HPP_INCLUDED

#include "bosch/vrte/exm/StateClient.hpp"
#include "fgclt/FuncGroupClientRequestHandler.hpp"
#include "fgclt/FuncGroupClientResponseHandler.hpp"
#include "utils/Channel.hpp"
#include "utils/Thread.hpp"
#include "utils/TimeoutServer.hpp"

namespace exm
{

/// @brief Implementation of the StateClient functionality.
/// Forwards all requests via pipe IPC to Execution Management and
/// handles a list of active jobs to correlate request and response calls.
/// The responses are collected in a separate read thread and a TimeoutServer
/// monitors execution timeouts.
/// The class does lazy initialization when the first request arrives.
/// The actual work is done in two associated classes, FuncGroupClientRequestHandler and
/// FuncGroupClientResponseHandler. This setup supports testing and makes the two
/// threads of execution explicit.
class FuncGroupClient
{
public:
    /// @brief Default constructor.
    FuncGroupClient();

    /// @brief Constructor to initialize file descriptor.
    /// @param[in] fd_read       File descriptor of the read end of a pipe.
    /// @param[in] fd_write      File descriptor of the write end of a pipe.
    FuncGroupClient(const FileDesc fd_read, const FileDesc fd_write);

    /// @brief Empty destructor.
    virtual ~FuncGroupClient();

    /// @brief copy constructor
    FuncGroupClient(const FuncGroupClient&) = delete;

    /// @brief copy assignment operator
    FuncGroupClient& operator=(const FuncGroupClient&) = delete;

    // rule of five
    FuncGroupClient(FuncGroupClient&&) = delete;
    FuncGroupClient& operator=(FuncGroupClient&&) = delete;

    /// @brief Implementation of the SetState call.
    /// Allocates and prepares a job, which includes starting a timeout.
    /// On success, it creates and forwards an IPC message to Execution Management.
    /// @param[in] funcGroup         The Function Group to command. NULL-terminated string.
    /// @param[in] funcGroupState    The FG State to command the Function Group to. NULL-terminated string.
    /// @param[in] notifier          Reference to an object which wants to be notified upon completion. The notification call shall not block.
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult SetState(const char* const funcGroup, const char* const funcGroupState, ::bosch::vrte::exm::IStateClientNotificator& notifier);

    /// @brief Implementation of a bulk SetState call.
    /// Allocates and prepares a job, which includes starting a timeout.
    /// On success, it creates and forwards an IPC message to Execution Management.
    /// @param[in] request         Bulk of Messages
    /// @param[in] notifier        Reference to an object which wants to be notified upon completion. The notification call shall not block.
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult SetState(const ::bosch::vrte::exm::StateClient::TransitionRequests& request, ::bosch::vrte::exm::IStateClientNotificator& notifier);

    /// @brief Implementation of the GetState call.
    /// Allocates and prepares a job, which includes starting a timeout.
    /// On success, it issues a request to Execution Management to retrieve the state of the
    /// given function group.
    /// @param[in]  funcGroup                The Function Group to command. NULL-terminated string.
    /// @param[out] funcGroupState           Pointer to a buffer to store the returning FG State.
    /// @param[in]  funcGroupStateMaxSize    Maximum allowed size for the FG State string, i.e. size of the buffer.
    /// @param[in]  notifier                 Reference to an object which wants to be notified upon completion. The notification call shall not block.
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult GetState(const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier);

    /// @brief Implementation of the GetState call with timeout.
    /// Allocates and prepares a job, which includes starting two timeouts (for each IPC message and for the overall request).
    /// On success, it issues a request to Execution Management to retrieve the state of the given function group.
    /// @param[in]  funcGroup                The Function Group to command. NULL-terminated string.
    /// @param[out] funcGroupState           Pointer to a buffer to store the returning FG State.
    /// @param[in]  funcGroupStateMaxSize    Maximum allowed size for the FG State string, i.e. size of the buffer.
    /// @param[in]  notifier                 Reference to an object which wants to be notified upon completion. The notification call shall not block.
    /// @param[in]  timeout Time after which the GetState fails
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult GetState(const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier, uint32_t timeout);

    /// @brief Implementation of the GetExecutionError call.
    /// Allocates and prepares a job, which includes starting a timeout.
    /// On success, it issues a request to Execution Management to retrieve the process which caused the failure
    /// for given function group.
    /// @param[in]  funcGroup                The Function Group to command. NULL-terminated string.
    /// @param[out] process                  Pointer to a buffer to store the returning process name.
    /// @param[in]  processNameMaxSize       Maximum allowed size for the process string, i.e. size of the buffer.
    /// @param[in]  notifier                 Reference to an object which wants to be notified upon completion. The notification call shall not block.
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult GetExecutionError(const char* const funcGroup, char* const process, uint32_t processNameMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier);


private:
    /// Initializes the FuncGroupClient class.
    /// Fetches read ad write file descriptor from environment variables,
    /// initializes all jobs and starts the TimeoutServer and the
    /// read thread.
    /// Capable of lazy initialization.
    /// @return OK on success or if init already succeeded, else another error code.
    StdReturnType CheckAndDoInit();

    /// Inner method for initialization.
    /// Called within CheckAndDoInit().
    /// @return OK on success, an error code if some part of init fails.
    StdReturnType DoInit();

    /// @brief Allows canceling the timeout server if something fails during init.
    /// If cancellation fails, a debug message is reported.
    void CancelAndJoinTimeoutServer();

    /// Helper method to read environment variables.
    /// Expects the envVar to hold a string in the form "%d"
    /// @param[in] envVarName    Name of the environment variable.
    /// @param[out] fd           The resulting file descriptor
    /// @return OK on success, GENERAL_ERROR if env var is not found or format does not fit.
    static StdReturnType GetFileDescriptorFromEnvVar(const char* envVarName, FileDesc* fd);

    /// @brief Initializes all job objects of the class
    /// @return OK on success, an error code if any of the jobs could not be initialized.
    StdReturnType InitializeJobs();

    static constexpr uint32_t POLLING_TIME = 200U; ///< Polling time for cancellation

    Channel channel;                                                        ///< The communication channel to use.
    FuncGroupJob jobContainer[fgclt::config::maxNrOfParallelJobs];          ///< The container for all jobs (i.e. pending requests).
    utils::TimeoutServer<fgclt::config::maxNrOfParallelJobs> timeoutServer; ///< An instance of TimeoutServer for request timeout monitoring.
    FuncGroupClientRequestHandler requestHandler;                           ///< Class to handle request messages.

    utils::Thread readThread;                       ///< Instance of Thread class to spawn extra thread for reception of responses.
    FuncGroupClientResponseHandler responseHandler; ///< Class to handle incoming responses.

    bool isInitialized; ///< Guard for lazy initialization.
    FileDesc fdRead;    ///< File descriptor of the read end of a pipe.
    FileDesc fdWrite;   ///< File descriptor of the write end of a pipe.
    bool isFdAvailable; ///< Check File descriptor already available.

    utils::Mutex initMutex; ///< Mutex class which ensures CheckAndDoInit is executed only once.
};

} // namespace exm

#endif // EXM_FUNCGROUPCLIENT_HPP_INCLUDED
