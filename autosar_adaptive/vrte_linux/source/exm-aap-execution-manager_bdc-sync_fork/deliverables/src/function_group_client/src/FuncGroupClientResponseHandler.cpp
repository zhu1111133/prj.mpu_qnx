//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupClientResponseHandler.cpp
/// @brief     Definition of FuncGroupClientResponseHandler
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include "fgclt/FuncGroupClientResponseHandler.hpp"
#include "fgchnl/FuncGroupMessages.hpp"
#include "log/Debug.hpp"

namespace exm
{

FuncGroupClientResponseHandler::FuncGroupClientResponseHandler(
    Channel& channel_,
    FuncGroupJob (&container)[fgclt::config::maxNrOfParallelJobs])
    : utils::IThread(), channel(channel_), jobContainer(container), cancelLoop(false)
{
}

FuncGroupClientResponseHandler::~FuncGroupClientResponseHandler()
{
    // intentionally empty
}

void FuncGroupClientResponseHandler::routine()
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    while (!cancelLoop.load())
    {
        //Implementation of WaitForNewData uses poll, which returns immediately
        //if more data is in the pipe. Thus, it is fine to only handle a single
        //response in HandelResponse, as the next call to WaitForNewData will
        //return immediately if more messages are available.
        result = channel.WaitForNewData(
            fgclt::config::defaultWaitTimeReadThreadMs);
        if (StdReturnType::OK == result)
        {
            HandleResponse();
        }
        else if (StdReturnType::TIMEOUT == result)
        {
            //Go on, default behavior.
        }
        else
        {
            // some fatal error
            // logging error and stopping routine with DoShutdown()
            log::Log(Severity::ERROR,
                    "FuncGroupClientResponseHandler::DoRead: WaitForNewData failed with: %u",
                    static_cast<uint8_t>(result));

            DoShutdown();
        }
    }
    return;
}

void FuncGroupClientResponseHandler::HandleResponse()
{
    FuncGroupMessage response;
    StdReturnType result = channel.ReadNextMessage(&response);
    if (result != StdReturnType::OK)
    {

        log::Log(Severity::WARN,
                "FuncGroupClientResponseHandler::HandleResponse: Reading next message failed: %u",
                static_cast<uint8_t>(result));

        DoShutdown();
        return;
    }

    switch (response.GetMessageType())
    {
        case FuncGroupMessage::MessageType::GET_STATE_RESPONSE:
            HandleGetStateResponse(response);
        break;
        case FuncGroupMessage::MessageType::SET_STATE_RESPONSE:
            HandleSetStateResponse(response);
        break;
        case FuncGroupMessage::MessageType::GET_EXECUTION_ERROR_RESPONSE:
            HandleGetExecutionErrorResponse(response);
        break;
        case FuncGroupMessage::MessageType::GET_STATE:
        case FuncGroupMessage::MessageType::SET_STATE:
        case FuncGroupMessage::MessageType::GET_EXECUTION_ERROR:
        case FuncGroupMessage::MessageType::INVALID:
        default:
             log::Log(Severity::WARN,
                "FuncGroupClientResponseHandler::HandleResponse: Received invalid message type: %u",
                static_cast<uint8_t>(response.GetMessageType()));
            break;
    }
}

void FuncGroupClientResponseHandler::HandleSetStateResponse(
    FuncGroupMessage& baseMsg)
{
    StateResponseMsg response(baseMsg);
    StdReturnType result = response.ParsePayload();
    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN,
                "FuncGroupClientResponseHandler::HandleRequestStateResponse: ParsePayload failed with: %u",
                static_cast<uint8_t>(result));
        return;
    }
    result = StdReturnType::GENERAL_ERROR;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs;
         count++)
    {
        //Find a free job, which accepts our get state request.
        result = jobContainer[count].CheckFinishSetState(response.getTransactionId(), response.stateResult, response.funcGroup.getString(), response.funcGroupState.getString());
        if (StdReturnType::OK == result)
        {
            break;
        }
    }
    if (result != StdReturnType::OK)
    {
        //This is INFO only, because it may happen due to timeout of a job.
        DEBUG_INFO("FuncGroupClientResponseHandler::HandleSetStateResponse: No job found for response..");
    }
}

void FuncGroupClientResponseHandler::HandleGetStateResponse(
    FuncGroupMessage& baseMsg)
{
    StateResponseMsg response(baseMsg);
    StdReturnType result = response.ParsePayload();
    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN,
                "FuncGroupClientResponseHandler::HandleGetStateResponse: ParsePayload failed with: %u",
                static_cast<uint8_t>(result));
        return;
    }
    result = StdReturnType::GENERAL_ERROR;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs;
         count++)
    {
        //Find a free job, which accepts our get state request.
        result = jobContainer[count].CheckFinishGetState(response.getTransactionId(), response.stateResult, response.funcGroup.getString(), response.funcGroupState.getString());
        if (StdReturnType::OK == result)
        {
            break;
        }
    }
    if (result != StdReturnType::OK)
    {
        //This is INFO only, because it may happen due to timeout of a job.
        DEBUG_INFO("FuncGroupClientResponseHandler::HandleGetStateResponse: No job found for response..");
    }
}

void FuncGroupClientResponseHandler::HandleGetExecutionErrorResponse(
    FuncGroupMessage& baseMsg)
{
    StateResponseMsg response(baseMsg);
    StdReturnType result = response.ParsePayload();
    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN,
                "FuncGroupClientResponseHandler::HandleGetStateResponse: ParsePayload failed with: %u",
                static_cast<uint8_t>(result));
        return;
    }
    result = StdReturnType::GENERAL_ERROR;
    for (uint32_t count = 0U; count < fgclt::config::maxNrOfParallelJobs;
         count++)
    {
        //Find a free job, which accepts our get state request.
        result = jobContainer[count].CheckFinishGetExecutionError(
            response.getTransactionId(), response.stateResult,
            response.funcGroup.getString(), response.funcGroupState.getString());
        if (StdReturnType::OK == result)
        {
            break;
        }
    }
    if (result != StdReturnType::OK)
    {
        //This is INFO only, because it may happen due to timeout of a job.
        DEBUG_INFO("FuncGroupClientResponseHandler::HandleGetStateResponse: No job found for response..");
    }
}

void FuncGroupClientResponseHandler::DoShutdown()
{
    cancelLoop.store(true);
}

} // namespace exm
