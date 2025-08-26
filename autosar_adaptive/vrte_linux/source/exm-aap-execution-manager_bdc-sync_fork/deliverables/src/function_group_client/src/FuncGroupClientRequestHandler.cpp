//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupClientRequestHandler.cpp
/// @brief     Definition of FuncGroupClientRequestHandler
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include "fgclt/FuncGroupClientRequestHandler.hpp"
#include "fgchnl/FuncGroupMessages.hpp"
#include "log/Debug.hpp"
#include "utils/MutexGuard.hpp"

namespace exm
{

FuncGroupClientRequestHandler::FuncGroupClientRequestHandler(
    Channel& channel_,
    FuncGroupJob (&container)[fgclt::config::maxNrOfParallelJobs])
    : channel(channel_), jobContainer(container), currentTransactionId(0U), transactionIdMutex()
{
}

FuncGroupClientRequestHandler::~FuncGroupClientRequestHandler()
{
    // intentionally empty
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
    if (result != true)
    {
        return ::bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES;
    }
    return SetState(singleRequest, notifier);
}

::bosch::vrte::exm::StateClientResult FuncGroupClientRequestHandler::GetState(
    const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier, bool hasTimeout, uint32_t timeout)
{
    if ((nullptr == funcGroup) || (nullptr == funcGroupState)
        || (0U == funcGroupStateMaxSize) || (hasTimeout && (0U == timeout)))
    {
        return ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS;
    }

    DEBUG_INFO_F("FuncGroupClientRequestHandler::GetState: %s", funcGroup);

    uint8_t transactionId = 0U;
    if (GetNewTransactionId(&transactionId) != StdReturnType::OK)
    {
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }
    FuncGroupJob* selectedJob = nullptr;
    StdReturnType result = StdReturnType::INSUFFICIENT_RESOURCES;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs;
         count++)
    {
        //Find a free job, which accepts our get state request.
        StdReturnType localResult = jobContainer[count].PrepareGetState(
            transactionId, notifier, funcGroupState, funcGroupStateMaxSize, hasTimeout, timeout);
        if (localResult != StdReturnType::INVALID_STATE)
        {
            selectedJob = &jobContainer[count];
            result = localResult;
            break;
        }
    }

    if ((result != StdReturnType::OK) || (selectedJob == nullptr))
    {
        log::Log(Severity::WARN, "FuncGroupClientRequestHandler::GetState: Error preparing job. Reason: %d", static_cast <Integer> (result));
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }

    GetStateRequestMsg request(transactionId, funcGroup);
    result = channel.SendMessage(&request);
    if (result != StdReturnType::OK)
    {
        selectedJob->Cancel();
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }
    static_cast<void>(request);
    return ::bosch::vrte::exm::StateClientResult::OK;
}

::bosch::vrte::exm::StateClientResult FuncGroupClientRequestHandler::GetExecutionError(const char* const funcGroup, char* const process, uint32_t processNameMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    if ((nullptr == funcGroup) || (nullptr == process) || (0U == processNameMaxSize))
    {
        return ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS;
    }

    DEBUG_INFO_F("FuncGroupClientRequestHandler::GetExecutionError: %s", funcGroup);

    uint8_t transactionId = 0U;
    if (GetNewTransactionId(&transactionId) != StdReturnType::OK)
    {
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }
    FuncGroupJob* selectedJob = nullptr;
    StdReturnType result = StdReturnType::INSUFFICIENT_RESOURCES;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs;
         count++)
    {
        //Find a free job, which accepts our get state request.
        StdReturnType localResult = jobContainer[count].PrepareGetExecutionError(
            transactionId, notifier, process, processNameMaxSize);
        if (localResult != StdReturnType::INVALID_STATE)
        {
            selectedJob = &jobContainer[count];
            result = localResult;
            break;
        }
    }

    if ((result != StdReturnType::OK) || (selectedJob == nullptr))
    {
        log::Log(Severity::WARN, "FuncGroupClientRequestHandler::GetExecutionError: Error preparing job. Reason: %d", static_cast <Integer> (result));
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }

    GetExecutionErrorRequestMsg request(transactionId, funcGroup);
    result = channel.SendMessage(&request);
    if (result != StdReturnType::OK)
    {
        selectedJob->Cancel();
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }
    static_cast<void>(request);
    return ::bosch::vrte::exm::StateClientResult::OK;
}

StdReturnType FuncGroupClientRequestHandler::GetNewTransactionId(uint8_t* newId)
{
    LOCK(transactionIdMutex,"FuncGroupClientRequestHandler::GetNewTransactionId -  Failed to acquire the mutex",StdReturnType::GENERAL_ERROR);
    *newId = currentTransactionId++;
    return StdReturnType::OK;
}

::bosch::vrte::exm::StateClientResult FuncGroupClientRequestHandler::SetState(
    const ::bosch::vrte::exm::StateClient::TransitionRequests& requests, ::bosch::vrte::exm::IStateClientNotificator& notifier)
{
    for (auto& request: requests)
    {
        if ((nullptr == request.funcGroupName)
            || (nullptr == request.funcGroupStateName))
        {
            return ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS;
        }
    }

    DEBUG_INFO_F("FuncGroupClientRequestHandler::SetState (bulk with %d requests.", requests.size());

    uint8_t transactionId = 0U;
    if (GetNewTransactionId(&transactionId) != StdReturnType::OK)
    {
        return ::bosch::vrte::exm::StateClientResult::FAILED;
    }
    FuncGroupJob* selectedJob = nullptr;
    StdReturnType result = StdReturnType::INSUFFICIENT_RESOURCES;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs;
         count++)
    {
        //Find a free job, which accepts our get state request.
        StdReturnType localResult = jobContainer[count].PrepareSetState(
            transactionId, notifier, requests.size());
        if (localResult != StdReturnType::INVALID_STATE)
        {
            selectedJob = &jobContainer[count];
            result = localResult;
            break;
        }
    }

    if ((result != StdReturnType::OK) || (nullptr == selectedJob))
    {
        log::Log(Severity::WARN, "FuncGroupClientRequestHandler::SetState: Error getting job.");
        return ::bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES;
    }

    //Create and send message.
    SetStateRequestMsg requestMsg(transactionId, requests);
    result = channel.SendMessage(&requestMsg);
    if (result != StdReturnType::OK)
    {
        selectedJob->Cancel();
        return ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR;
    }
    static_cast<void>(requestMsg);
    return ::bosch::vrte::exm::StateClientResult::OK;
}

} // namespace exm
