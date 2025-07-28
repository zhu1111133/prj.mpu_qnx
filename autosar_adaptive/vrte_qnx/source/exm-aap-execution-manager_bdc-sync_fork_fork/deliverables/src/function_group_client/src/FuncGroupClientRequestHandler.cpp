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

/// @file      FuncGroupClientRequestHandler.cpp
/// @brief     Definition of FuncGroupClientRequestHandler
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#include "fgclt/FuncGroupClientRequestHandler.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include "utils/MutexGuard.hpp"
#include "ara/core/string.h"

namespace exm
{

FuncGroupClientRequestHandler::FuncGroupClientRequestHandler(
        utils::PipcChannelSTM& channel_, FuncGroupJob (&container)[fgclt::config::maxNrOfParallelJobs])
        : channel(channel_), jobContainer(container), currentTransactionId(0U), transactionIdMutex()
{
}

::bosch::vrte::exm::StateClientResult FuncGroupClientRequestHandler::SetState(
        const char* const funcGroup, const char* const funcGroupState, ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    if ((nullptr == funcGroup) || (nullptr == funcGroupState))
    {
        return ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS;
    }
    ::bosch::vrte::exm::FuncGroupTransition singleTransition(funcGroup, funcGroupState);
    ::bosch::vrte::exm::StateClient::TransitionRequests singleRequest;
    bool result = singleRequest.Push_back(singleTransition);

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as singleRequest.Push_back cannot be forced to fail.Uncovered route is reviewed that it matches method design>
    #    pragma CTC SKIP
    #endif

    if (result != true)
    {
        return ::bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    return SetState(singleRequest, notifier);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
::bosch::vrte::exm::StateClientResult FuncGroupClientRequestHandler::GetState(
        const char* const funcGroup,
        char* const funcGroupState,
        uint32_t funcGroupStateMaxSize,
        ::bosch::vrte::exm::IStateClientNotificator& notifier,
        bool hasTimeout,
        uint32_t timeout)
{
    if ((nullptr == funcGroup) || (nullptr == funcGroupState) || (0U == funcGroupStateMaxSize) || (hasTimeout && (0U == timeout)))
    {
        return ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupClientRequestHandler::GetState: %s", funcGroup));

    DEBUG_INFO_F(log_message.AsStr());

    uint8_t transactionId = 0U;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    FuncGroupJob* selectedJob = nullptr;
    StdReturnType result = StdReturnType::INSUFFICIENT_RESOURCES;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs; count++)
    {
        // Find a free job, which accepts our get state request.
        StdReturnType localResult = jobContainer[count].PrepareGetState(
                static_cast<uint8_t>(count), notifier, funcGroupState, funcGroupStateMaxSize, hasTimeout, timeout);
        if (localResult != StdReturnType::INVALID_STATE)
        {
            selectedJob = &jobContainer[count];
            result = localResult;
            transactionId = static_cast<uint8_t>(count);
            break;
        }
    }

    if ((result != StdReturnType::OK) || (selectedJob == nullptr))
    {
        exm::log::MessageString logMessageGetStateError;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupClientRequestHandler::GetState: Error preparing job. Reason: %d", static_cast<Integer>(result)));

        log::Log(Severity::WARN, logMessageGetStateError.AsStr());
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }

    // Create and send message.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM request{transactionId, PipcMessageSTM::MessageType::GET_STATE, funcGroup};
    if (channel.SendMessage(request) != StdReturnType::OK)
    {
        selectedJob->Cancel();
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }

    static_cast<void>(request);
    return ::bosch::vrte::exm::StateClientResult::OK;
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
::bosch::vrte::exm::StateClientResult FuncGroupClientRequestHandler::GetExecutionError(
        const char* const funcGroup,
        char* const process,
        uint32_t processNameMaxSize,
        ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    if ((nullptr == funcGroup) || (nullptr == process) || (0U == processNameMaxSize))
    {
        return ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupClientRequestHandler::GetExecutionError: %s", funcGroup));

    DEBUG_INFO_F(log_message.AsStr());

    uint8_t transactionId = 0U;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    FuncGroupJob* selectedJob = nullptr;
    StdReturnType result = StdReturnType::INSUFFICIENT_RESOURCES;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs; count++)
    {
        // Find a free job, which accepts our get state request.
        StdReturnType localResult =
                jobContainer[count].PrepareGetExecutionError(static_cast<uint8_t>(count), notifier, process, processNameMaxSize);
        if (localResult != StdReturnType::INVALID_STATE)
        {
            selectedJob = &jobContainer[count];
            result = localResult;
            transactionId = static_cast<uint8_t>(count);
            break;
        }
    }

    if ((result != StdReturnType::OK) || (selectedJob == nullptr))
    {

        exm::log::MessageString logMessageGetExecutionErrorError;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupClientRequestHandler::GetState: Error preparing job. Reason: %d", static_cast<Integer>(result)));

        log::Log(Severity::WARN, logMessageGetExecutionErrorError.AsStr());
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }

    // Create and send message.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM request{transactionId, PipcMessageSTM::MessageType::GET_EXECUTION_ERROR, funcGroup};
    if (channel.SendMessage(request) != StdReturnType::OK)
    {
        selectedJob->Cancel();
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }

    static_cast<void>(request);
    return ::bosch::vrte::exm::StateClientResult::OK;
}

::bosch::vrte::exm::StateClientResult FuncGroupClientRequestHandler::SetState(
        const ::bosch::vrte::exm::StateClient::TransitionRequests& requests, ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    for (auto& request : requests)
    {
        if ((nullptr == request.funcGroupName) || (nullptr == request.funcGroupStateName))
        {
            return ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS;
        }
    }

    exm::log::MessageString log_message;
    static_cast<void>(
            log_message.TryPrintIntoAsFarAsPossible("FuncGroupClientRequestHandler::SetState (bulk with %lu requests.", requests.size()));

    DEBUG_INFO_F(log_message.AsStr());

    uint8_t transactionId = 0U;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    FuncGroupJob* selectedJob = nullptr;
    StdReturnType result = StdReturnType::INSUFFICIENT_RESOURCES;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs; count++)
    {
        // Find a free job, which accepts our get state request.
        StdReturnType localResult = jobContainer[count].PrepareSetState(static_cast<uint8_t>(count), notifier, requests.size());
        if (localResult != StdReturnType::INVALID_STATE)
        {
            selectedJob = &jobContainer[count];
            result = localResult;
            transactionId = static_cast<uint8_t>(count);
            break;
        }
    }

    if ((result != StdReturnType::OK) || (nullptr == selectedJob))
    {
        log::Log(Severity::WARN, "FuncGroupClientRequestHandler::SetState: Error getting job.");
        return ::bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES;
    }

    // Create and send message.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM requestMsg{
            transactionId, PipcMessageSTM::MessageType::SET_STATE, requests[0U].funcGroupName, requests[0U].funcGroupStateName};
    if (channel.SendMessage(requestMsg) != StdReturnType::OK)
    {
        selectedJob->Cancel();
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }

    static_cast<void>(requestMsg);
    return ::bosch::vrte::exm::StateClientResult::OK;
}

} // namespace exm
