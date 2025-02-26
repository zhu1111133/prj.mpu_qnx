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

/// @file      FuncGroupClientResponseHandler.cpp
/// @brief     Definition of FuncGroupClientResponseHandler
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#include "fgclt/FuncGroupClientResponseHandler.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include "ara/core/string.h"
namespace exm
{

FuncGroupClientResponseHandler::FuncGroupClientResponseHandler(
        utils::PipcChannelSTM& channel_, FuncGroupJob (&container)[fgclt::config::maxNrOfParallelJobs])
        : utils::IThread(), channel(channel_), jobContainer(container), cancelLoop(false)
{
}

void FuncGroupClientResponseHandler::routine()
{
    while (!cancelLoop.load())
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        channel.WaitForNewData();
        if (cancelLoop.load()) // check the status upon waking up
        {
            break;
        }
        // we verify if an overflow occured on the socket
        if (channel.QueuedMessagesOverflow())
        {
            cancelLoop = true;
            break;
        }
        while (channel.AnyMessageChanged())
        {
            HandleResponse();
        }
    }
}

void FuncGroupClientResponseHandler::HandleResponse()
{
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM response;
    StdReturnType result = channel.ReadNextMessage(response);
    if (result != StdReturnType::OK)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupClientResponseHandler::HandleResponse: Reading next message failed: %d", static_cast<uint32_t>(result)));

        log::Log(Severity::WARN, log_message.AsStr());

        DoShutdown();
        return;
    }

    switch (response.msgType)
    {
        case PipcMessageSTM::MessageType::GET_STATE_RESPONSE:
            HandleGetStateResponse(response);
            break;
        case PipcMessageSTM::MessageType::SET_STATE_RESPONSE:
            HandleSetStateResponse(response);
            break;
        case PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE:
            HandleGetExecutionErrorResponse(response);
            break;
        default: // GET_STATE, SET_STATE, GET_EXECUTION_ERROR, INVALID are included
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FuncGroupClientResponseHandler::HandleResponse: Received invalid message type: %d",
                    static_cast<uint32_t>(response.msgType)));

            log::Log(Severity::WARN, log_message.AsStr());
            break;
    }
}

void FuncGroupClientResponseHandler::HandleSetStateResponse(PipcMessageSTM& response)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    const char* funcGroupNameptr = &response.funcGroupName[0];
    const char* funcGroupStateNameptr = &response.funcGroupStateName[0];

    // Find a free job, which accepts our get state request.
    result = jobContainer[static_cast<uint32_t>(response.transactionId)].CheckFinishSetState(
            // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that data loss do not occur.
            static_cast<uint8_t>(response.transactionId),
            response.setResult,
            funcGroupNameptr,
            funcGroupStateNameptr);

    if (result != StdReturnType::OK)
    {
        // This is INFO only, because it may happen due to timeout of a job.
        DEBUG_INFO("FuncGroupClientResponseHandler::HandleSetStateResponse: No job found for response..");
    }
}

void FuncGroupClientResponseHandler::HandleGetStateResponse(PipcMessageSTM& response)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    const char* funcGroupNameptr = &response.funcGroupName[0];
    const char* funcGroupStateNameptr = &response.funcGroupStateName[0];

    // Find a free job, which accepts our get state request.
    result = jobContainer[static_cast<uint32_t>(response.transactionId)].CheckFinishGetState(
            // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that data loss do not occur.
            static_cast<uint8_t>(response.transactionId),
            response.setResult,
            funcGroupNameptr,
            funcGroupStateNameptr);

    if (result != StdReturnType::OK)
    {
        // This is INFO only, because it may happen due to timeout of a job.
        DEBUG_INFO("FuncGroupClientResponseHandler::HandleGetStateResponse: No job found for response..");
    }
}

void FuncGroupClientResponseHandler::HandleGetExecutionErrorResponse(PipcMessageSTM& response)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    const char* funcGroupNameptr = &response.funcGroupName[0];
    const char* funcGroupStateNameptr = &response.funcGroupStateName[0];

    // Find a free job, which accepts our get state request.
    result = jobContainer[static_cast<uint32_t>(response.transactionId)].CheckFinishGetExecutionError(
            // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that data loss do not occur.
            static_cast<uint8_t>(response.transactionId),
            response.setResult,
            funcGroupNameptr,
            funcGroupStateNameptr);

    if (result != StdReturnType::OK)
    {
        // This is INFO only, because it may happen due to timeout of a job.
        DEBUG_INFO("FuncGroupClientResponseHandler::HandleGetStateResponse: No job found for response..");
    }
}

void FuncGroupClientResponseHandler::DoShutdown()
{
    cancelLoop.store(true);
    channel.WakeUp();
}

} // namespace exm
