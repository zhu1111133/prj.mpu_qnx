#include "diag_app_routine_control.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"

#include <iostream>
#include <cstdint>
#include <chrono>
#include <thread>

namespace diagapp {

constexpr auto kPollTimeout = std::chrono::milliseconds(25000);
constexpr auto kPollInterval = std::chrono::milliseconds(10);

bool SendRoutineRequestWithPolling(const std::vector<uint8_t>& request_msg,
                                   std::vector<uint8_t>& response_msg,
                                   ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode>& promise)
{
    const std::int32_t result = diagapp::ipc_request_response(request_msg, response_msg);
    if (result != 0)
    {
        std::cout << "diagapp::ipc_request_response:" << result << std::endl;
    }

    if (result <= 0 || response_msg.empty())
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return false;
    }

    if (response_msg[ARRAY_INDEX_0] != NRC_78)
    {
        return true;
    }

    if (response_msg.size() <= ARRAY_INDEX_1)
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return false;
    }

    uint8_t txid = response_msg[ARRAY_INDEX_1];
    std::cout << "[INFO] response_msg 1: " << static_cast<int>(txid) << std::endl;

    const auto poll_start_time = std::chrono::high_resolution_clock::now();
    while (response_msg[ARRAY_INDEX_0] == NRC_78)
    {
        const auto elapsed = std::chrono::high_resolution_clock::now() - poll_start_time;
        if (elapsed > kPollTimeout)
        {
            std::cout << "[ERROR] Polling timeout exceeded " << std::endl;
            txid++;
            // if txid reaches 0, reset to 1
            if (txid == 0)
            {
                txid = 1;
            }
        }

        std::vector<uint8_t> poll_msg;
        poll_msg.push_back(SID_ROUTINE_CONTROL);
        poll_msg.push_back(txid);

        response_msg.resize(MAX_RESP_BUFFER_SIZE);
        const std::int32_t poll_result = diagapp::ipc_request_response(poll_msg, response_msg);
        if (poll_result != 0)
        {
            std::cout << "[INFO] diagapp::ipc_request_response:" << poll_result << std::endl;
            std::cout << "[INFO] response_msg 1: " << static_cast<int>(response_msg[ARRAY_INDEX_1]) << std::endl;
        }

        if (poll_result <= 0 || response_msg.empty())
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
            return false;
        }

        if (response_msg[ARRAY_INDEX_0] == NRC_78)
        {
            std::this_thread::sleep_for(kPollInterval);
        }
    }

    return true;
}

bool SetPositiveResponse(std::vector<uint8_t>& response_msg,
                         std::size_t payloadLen,
                         ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode>& promise)
{
    if (response_msg.size() < (ARRAY_INDEX_2 + payloadLen))
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return false;
    }

    ara::diag::GenericRoutine::OperationOutput operationOutput{};
    operationOutput.responseData.assign(response_msg.begin() + ARRAY_INDEX_2,
                                        response_msg.begin() + ARRAY_INDEX_2 + payloadLen);
    promise.set_value(operationOutput);
    return true;
}

DiagCustomerRid::DiagCustomerRid(ara::core::InstanceSpecifier insSpecifier)
    : ara::diag::GenericRoutine{std::move(insSpecifier)}
{
    std::cout << "[INFO] DiagCustomerRid constructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagCustomerRid::Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::cout << "Start() rid is: " << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    uint8_t reqDataLen = 0U;
    uint8_t resDataLen = 0U;

    if (RID_4081 == routineId)
    {
        reqDataLen = 3U;
        resDataLen = 4U;
    }
    else if (RID_4084 == routineId)
    {
        reqDataLen = 2U;
        resDataLen = 3U;
    }
    else if (RID_4082 == routineId)
    {
        reqDataLen = 2U;
        resDataLen = 3U;
    }
    else if (RID_800B == routineId)
    {
        reqDataLen = 12U;
        resDataLen = 1U;
    }
    else if (RID_800C == routineId)
    {
        reqDataLen = 0U;
        resDataLen = 1U;
    }
    else
    {
        /// do nothing
    }

    switch (routineId)
    {
        case RID_0203:
        {
            if (g_ipc_is_ready.load() == false)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }

            std::vector<uint8_t> request_msg;
            request_msg.push_back(SID_ROUTINE_CONTROL); // SID
            request_msg.push_back(SUBFUNC_START_ROUTINE); // Sub-function
            request_msg.push_back(static_cast<uint8_t>(routineId >> BITS_PER_BYTE));
            request_msg.push_back(static_cast<uint8_t>(routineId & G_CONST_MASK_VALUE));

            std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
            const std::int32_t result = diagapp::ipc_request_response(request_msg, response_msg);
            if (result != 0)
            {
                std::cout << "diagapp::ipc_request_response:" << result << std::endl;
            }

            if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_ROUTINE_CONTROL)
            {
                std::ignore = SetPositiveResponse(response_msg, 1U, promise);
            }
            else
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
            }

            break;
        }
        case RID_4081:
        case RID_4084:
        case RID_4082:
        case RID_800B:
        case RID_800C:
        {
            const std::vector<std::uint8_t> reqData{requestData.begin(), requestData.end()};

            if (g_ipc_is_ready.load() == false)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }

            if (reqData.size() < reqDataLen)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
                return promise.get_future();
            }

            std::vector<uint8_t> request_msg;
            request_msg.push_back(SID_ROUTINE_CONTROL); // SID
            request_msg.push_back(SUBFUNC_START_ROUTINE); // Sub-function
            request_msg.push_back(static_cast<uint8_t>(routineId >> BITS_PER_BYTE));
            request_msg.push_back(static_cast<uint8_t>(routineId & G_CONST_MASK_VALUE));
            request_msg.insert(request_msg.cend(), reqData.cbegin(), reqData.cbegin() + reqDataLen);

            std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
            if (SendRoutineRequestWithPolling(request_msg, response_msg, promise))
            {
                if (response_msg[0] == NRC_31)
                {
                    std::cout << "[INFO] response_msg 0 is NRC31 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
                }
                else if (response_msg[0] == NRC_10)
                {
                    std::cout << "[INFO] response_msg 0 is NRC10 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralReject));
                }
                else
                {
                    std::cout << "[INFO] response_msg 0 is 71 " << std::endl;
                    std::ignore = SetPositiveResponse(response_msg, resDataLen, promise);
                }
            }
            else
            {
                return promise.get_future();
            }

            break;
        }
        case RID_4085:
        {
            /// Ethernet will link down and link up, so perform the ethernet diag by CAN
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));

            break;
        }
        case RID_4086:
        {
            /// Ethernet will link down and link up, so perform the ethernet diag by CAN
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));

            break;
        }
        case RID_4087:
        {
            /// Ethernet will link down and link up, so perform the ethernet diag by CAN
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));

            break;
        }
        default:
        {
            break;
        }
    }
    return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagCustomerRid::Stop(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::cout << "Stop() rid is: " << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    switch (routineId)
    {
        case RID_4081:
        case RID_4084:
        case RID_4082:
        case RID_800B:
        case RID_800C:
        {
            if (g_ipc_is_ready.load() == false)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }

            std::vector<uint8_t> request_msg;
            request_msg.push_back(SID_ROUTINE_CONTROL); // SID
            request_msg.push_back(SUBFUNC_STOP_ROUTINE); // Sub-function
            request_msg.push_back(static_cast<uint8_t>(routineId >> BITS_PER_BYTE));
            request_msg.push_back(static_cast<uint8_t>(routineId & G_CONST_MASK_VALUE));

            std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
            if (SendRoutineRequestWithPolling(request_msg, response_msg, promise))
            {
                if (response_msg[0] == NRC_31)
                {
                    std::cout << "[INFO] response_msg 0 is NRC31 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
                }
                else if (response_msg[0] == NRC_10)
                {
                    std::cout << "[INFO] response_msg 0 is NRC10 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralReject));
                }
                else
                {
                    std::cout << "[INFO] response_msg 0 is 71 " << std::endl;
                    std::ignore = SetPositiveResponse(response_msg, 1U, promise);
                }
            }
            else
            {
                return promise.get_future();
            }

            break;
        }
        default:
        {
            break;
        }
    }
    return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagCustomerRid::RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::cout << "RequestResults() rid is: " << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    uint8_t resDataLen = 0U;

    if ((RID_4081 == routineId) || (RID_4084 == routineId))
    {
        resDataLen = 5U;
    }
    else if (RID_4082 == routineId)
    {
        resDataLen = 9U;
    }
    else if (RID_800B == routineId)
    {
        resDataLen = 3U;
    }
    else if (RID_800C == routineId)
    {
        resDataLen = 7U;
    }
    else
    {
        /// do nothing
    }

    switch (routineId)
    {
        case RID_4081:
        case RID_4084:
        case RID_4082:
        case RID_800B:
        case RID_800C:
        {
            if (g_ipc_is_ready.load() == false)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }

            std::vector<uint8_t> request_msg;
            request_msg.push_back(SID_ROUTINE_CONTROL); // SID
            request_msg.push_back(SUBFUNC_REQUEST_ROUTINE_RESULTS); // Sub-function
            request_msg.push_back(static_cast<uint8_t>(routineId >> BITS_PER_BYTE));
            request_msg.push_back(static_cast<uint8_t>(routineId & G_CONST_MASK_VALUE));

            std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
            if (SendRoutineRequestWithPolling(request_msg, response_msg, promise))
            {
                if (response_msg[0] == NRC_31)
                {
                    std::cout << "[INFO] response_msg 0 is NRC31 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
                }
                else if (response_msg[0] == NRC_10)
                {
                    std::cout << "[INFO] response_msg 0 is NRC10 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralReject));
                }
                else
                {
                    std::cout << "[INFO] response_msg 0 is 71 " << std::endl;
                    std::ignore = SetPositiveResponse(response_msg, resDataLen, promise);
                }
            }
            else
            {
                return promise.get_future();
            }

            break;
        }
        default:
        {
            break;
        }
    }
    return promise.get_future();
}


} // namespace diagapp
