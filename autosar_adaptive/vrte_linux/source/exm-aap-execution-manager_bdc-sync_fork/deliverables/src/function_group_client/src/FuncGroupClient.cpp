//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupClient.cpp
/// @brief     Definition of FuncGroupClient
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include "fgclt/FuncGroupClient.hpp"
#include "fgchnl/FuncGroupMessages.hpp"
#include "fgclt/FuncGroupClientConfig.hpp"
#include "log/Debug.hpp"
#include "utils/EnVariables.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/Types.hpp"
#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{

FuncGroupClient::FuncGroupClient()
    : channel(), jobContainer(), timeoutServer(POLLING_TIME), requestHandler(channel, jobContainer), readThread(), responseHandler(channel, jobContainer), isInitialized(false), fdRead(-1), fdWrite(-1), isFdAvailable(false), initMutex()
{
    static_cast<void>(jobContainer);
}

FuncGroupClient::FuncGroupClient(const FileDesc fd_read, const FileDesc fd_write)
    : channel(), jobContainer(), timeoutServer(POLLING_TIME), requestHandler(channel, jobContainer), readThread(), responseHandler(channel, jobContainer), isInitialized(false), fdRead(fd_read), fdWrite(fd_write), isFdAvailable(true), initMutex()
{
    static_cast<void>(jobContainer);
}

FuncGroupClient::~FuncGroupClient()
{
    if (isInitialized)
    {
        //Try to join read thread
        responseHandler.DoShutdown();
        if (StdReturnType::OK != readThread.join())
        {
            log::Log(Severity::ERROR, "~FuncGroupClient: read thread join failed");
        }
        //Try to join timeout server
        CancelAndJoinTimeoutServer();
    }
}

::bosch::vrte::exm::StateClientResult FuncGroupClient::SetState(const char* const funcGroup, const char* const funcGroupState, ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    StdReturnType result = CheckAndDoInit();
    if (result == StdReturnType::INVALID_STATE)
    {
        log::Log(Severity::WARN, "FuncGroupClient::SetState communication error.");
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }
    else if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupClient::SetState initialization failed.");
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }
    return requestHandler.SetState(funcGroup, funcGroupState, notifier);
}

::bosch::vrte::exm::StateClientResult FuncGroupClient::GetState(const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    StdReturnType result = CheckAndDoInit();
    if (result == StdReturnType::INVALID_STATE)
    {
        log::Log(Severity::WARN, "FuncGroupClient::GetState communication error.");
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }
    else if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupClient::GetState initialization failed.");
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }
    return requestHandler.GetState(funcGroup, funcGroupState, funcGroupStateMaxSize, notifier, false);
}

::bosch::vrte::exm::StateClientResult FuncGroupClient::GetState(const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier, uint32_t timeout)
{
    StdReturnType result = CheckAndDoInit();
    if (result == StdReturnType::INVALID_STATE)
    {
        log::Log(Severity::WARN, "FuncGroupClient::GetState communication error.");
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }
    else if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupClient::GetState initialization failed.");
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }
    return requestHandler.GetState(funcGroup, funcGroupState, funcGroupStateMaxSize, notifier, true, timeout);
}

::bosch::vrte::exm::StateClientResult FuncGroupClient::GetExecutionError(const char* const funcGroup, char* const process, uint32_t processNameMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    StdReturnType result = CheckAndDoInit();
    if (result == StdReturnType::INVALID_STATE)
    {
        log::Log(Severity::WARN, "FuncGroupClient::GetExecutionError communication error.");
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }
    else if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupClient::GetExecutionError initialization failed.");
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }
    return requestHandler.GetExecutionError(funcGroup, process, processNameMaxSize, notifier);
}

StdReturnType FuncGroupClient::CheckAndDoInit()
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    LOCK(initMutex,"FuncGroupClient::CheckAndDoInit -  Failed to acquire the mutex",StdReturnType::GENERAL_ERROR);
    if (!isInitialized)
    {
        result = DoInit();
        if (StdReturnType::OK == result)
        {
            isInitialized = true;
        }
    }
    else
    {
        result = StdReturnType::OK;
    }
    return result;
}

StdReturnType FuncGroupClient::DoInit()
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    // First start the timeout server, so that we can get new Timeout objects in jobContainer.Initialize()
    if (timeoutServer.Start() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "timeout server start failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (!isFdAvailable)
    {
        // Fetch pipes through environment variables and initialize channel.  
        result = GetFileDescriptorFromEnvVar(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, &fdRead);  
        if (result != StdReturnType::OK)
        {
            CancelAndJoinTimeoutServer();
            return result;
        }
        result = GetFileDescriptorFromEnvVar(utils::CLIENT_SEND_PIPE_ENV_VAR, &fdWrite);
        if (result != StdReturnType::OK)
        {
            CancelAndJoinTimeoutServer();
            return result;
        }
    }

    //check fds for valid descriptors
    if ((-1 == fdRead) || (-1 == fdWrite))
    {
        CancelAndJoinTimeoutServer();
        return StdReturnType::GENERAL_ERROR;
    }

    DEBUG_INFO("Identified file descriptors are valid");

    result = channel.Init(fdRead, fdWrite);
    if (result != StdReturnType::OK)
    {
        CancelAndJoinTimeoutServer();
        return result;
    }

    result = InitializeJobs();
    if (result != StdReturnType::OK)
    {
        CancelAndJoinTimeoutServer();
        return result;
    }

    //Start readThread
    const char* name = "EM_FgClient";

    result = readThread.create(responseHandler, name);
    if (result != StdReturnType::OK)
    {
        CancelAndJoinTimeoutServer();
    }
    return result;
}

void FuncGroupClient::CancelAndJoinTimeoutServer()
{
    if (timeoutServer.cancel() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FuncGroupClient::DoInit: timeout server cancel failed");
        return;
    }
    if (timeoutServer.Join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FuncGroupClient::DoInit: timeout server join failed");
    }
}

StdReturnType FuncGroupClient::GetFileDescriptorFromEnvVar(
    const char* envVarName, FileDesc* fd)
{
    if (nullptr == fd) 
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    *fd = -1;
    const char* rxBufEnv = getenv(envVarName);
    if (nullptr == rxBufEnv)
    {
        // utils::CLIENT_RECEIVE_PIPE_ENV_VAR and utils::CLIENT_SEND_PIPE_ENV_VAR are env variables that belong to the pipe with
        // utils::AppRole::SM role. Therefore, if these env var do not exist, it follows that the role of the process that called
        // this function is not SM (i.e. the Process.functionClusterAffiliation is anything else than STATE_MANAGEMENT)
        // SWS_EM_02297
        return StdReturnType::INVALID_STATE;
    }

    const char* format = "%d";
    Integer scanResult = sscanf(rxBufEnv, format, fd);
    //Check if exactly one argument was assigned
    if (scanResult != 1)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    return StdReturnType::OK;
}

::bosch::vrte::exm::StateClientResult FuncGroupClient::SetState(
    const ::bosch::vrte::exm::StateClient::TransitionRequests& request,
    ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    StdReturnType result = CheckAndDoInit();
    if (result == StdReturnType::INVALID_STATE)
    {
        log::Log(Severity::WARN, "FuncGroupClient::SetState communication error.");
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }
    else if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupClient::SetState initialization failed.");
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }
    return requestHandler.SetState(request, notifier);
}

StdReturnType FuncGroupClient::InitializeJobs()
{
    StdReturnType result = StdReturnType::OK;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs; count++)
    {
        result = jobContainer[count].InitJob(timeoutServer, channel);
        if (result != StdReturnType::OK)
        {
            break;
        }
    }
    static_cast<void>(timeoutServer);
    static_cast<void>(channel);
    return result;
}

} // namespace exm
