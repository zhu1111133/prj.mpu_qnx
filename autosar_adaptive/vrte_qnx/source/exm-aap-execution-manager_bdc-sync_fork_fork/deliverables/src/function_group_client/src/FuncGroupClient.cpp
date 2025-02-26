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

/// @file      FuncGroupClient.cpp
/// @brief     Definition of FuncGroupClient
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#include "fgclt/FuncGroupClient.hpp"
#include "fgclt/FuncGroupClientConfig.hpp"
#include "log/Debug.hpp"
#include "utils/EnVariables.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/Types.hpp"
#include "utils/String.hpp"
#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{
FuncGroupClient::FuncGroupClient() noexcept
        : pipcChannel(),
          jobContainer(),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          timeoutServer(POLLING_TIME),
          requestHandler(pipcChannel, jobContainer),
          readThread(),
          responseHandler(pipcChannel, jobContainer),
          isInitialized(false),
          initMutex()
{
    static_cast<void>(jobContainer);
}

FuncGroupClient::~FuncGroupClient()
{
    if (isInitialized)
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        responseHandler.DoShutdown();
        if (StdReturnType::OK != readThread.join())
        {
            log::Log(Severity::ERROR, "~FuncGroupClient: read thread join failed");
        }
        pipcChannel.Close();
        // Try to join timeout server
        CancelAndJoinTimeoutServer();
    }
}

::bosch::vrte::exm::StateClientResult FuncGroupClient::SetState(
        const char* const funcGroup, const char* const funcGroupState, ::bosch::vrte::exm::IStateClientNotificator& notifier)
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
    else
    {
    }

    return requestHandler.SetState(funcGroup, funcGroupState, notifier);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
::bosch::vrte::exm::StateClientResult FuncGroupClient::GetState(
        const char* const funcGroup,
        char* const funcGroupState,
        uint32_t funcGroupStateMaxSize,
        ::bosch::vrte::exm::IStateClientNotificator& notifier)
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
    else
    {
    }

    return requestHandler.GetState(funcGroup, funcGroupState, funcGroupStateMaxSize, notifier, false);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
::bosch::vrte::exm::StateClientResult FuncGroupClient::GetState(
        const char* const funcGroup,
        char* const funcGroupState,
        uint32_t funcGroupStateMaxSize,
        ::bosch::vrte::exm::IStateClientNotificator& notifier,
        uint32_t timeout)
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
    else
    {
    }

    return requestHandler.GetState(funcGroup, funcGroupState, funcGroupStateMaxSize, notifier, true, timeout);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
::bosch::vrte::exm::StateClientResult FuncGroupClient::GetExecutionError(
        const char* const funcGroup,
        char* const process,
        uint32_t processNameMaxSize,
        ::bosch::vrte::exm::IStateClientNotificator& notifier)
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
    else
    {
    }

    return requestHandler.GetExecutionError(funcGroup, process, processNameMaxSize, notifier);
}

StdReturnType FuncGroupClient::CheckAndDoInit()
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    LOCK(initMutex, "FuncGroupClient::CheckAndDoInit -  Failed to acquire the mutex", StdReturnType::GENERAL_ERROR);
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
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    // First start the timeout server, so that we can get new Timeout objects in jobContainer.Initialize()
    if (timeoutServer.Start() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "timeout server start failed");
        return StdReturnType::FATAL_ERROR;
    }

    // when the exm-daemon is started, env variables are available, so checking any env var will work in this case
    result = CheckReportingProcess(utils::EXE_CLIENT_ENV_VAR);
    if (result != StdReturnType::OK)
    {
        CancelAndJoinTimeoutServer();
        return result;
    }
    // connect to the socket
    result = pipcChannel.Connect("EXM_STM");

    if (result != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FuncGroupClient::DoInit: Failed to create the pipc channel!");
        CancelAndJoinTimeoutServer();
        return StdReturnType::INVALID_STATE;
    }

    result = InitializeJobs();
    if (result != StdReturnType::OK)
    {
        CancelAndJoinTimeoutServer();
        return result;
    }

    // Start readThread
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

::bosch::vrte::exm::StateClientResult FuncGroupClient::SetState(
        const ::bosch::vrte::exm::StateClient::TransitionRequests& request, ::bosch::vrte::exm::IStateClientNotificator& notifier)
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
    else
    {
    }

    return requestHandler.SetState(request, notifier);
}

StdReturnType FuncGroupClient::InitializeJobs()
{
    StdReturnType result = StdReturnType::OK;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs; count++)
    {
        result = jobContainer[count].InitJob(timeoutServer, pipcChannel);
        if (result != StdReturnType::OK)
        {
            break;
        }
    }
    static_cast<void>(timeoutServer);
    static_cast<void>(pipcChannel);
    return result;
}

StdReturnType FuncGroupClient::CheckReportingProcess(const char* envVarName)
{
    auto result = getenv(envVarName);
    if (result == nullptr)
    {
        return StdReturnType::INVALID_STATE;
    }
    else
    {
        // do nothing
    }

    return StdReturnType::OK;
}

} // namespace exm
