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
    const int result = ipc_request_response(request_msg, response_msg);
    if (result != 0)
    {
        std::cout << "ipc_request_response:" << result << std::endl;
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
        const int poll_result = ipc_request_response(poll_msg, response_msg);
        if (poll_result != 0)
        {
            std::cout << "[INFO] ipc_request_response:" << poll_result << std::endl;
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
            const int result = ipc_request_response(request_msg, response_msg);
            if (result != 0)
            {
                std::cout << "ipc_request_response:" << result << std::endl;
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
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
            #if 0 // TBD, should request by CAN
            const std::vector<std::uint8_t> reqData{requestData.begin(), requestData.end()};
            ara::diag::GenericRoutine::OperationOutput operationOutput{};
            std::vector<std::uint8_t> response_data(6, 0x00U);

            if ((reqData[0] & 0x01U) == 0x01U)
            {
                char cable_diag_status = 0;
                int cable_diag_status_ret = start_Cable_diag(cable_diag_status);
                if (cable_diag_status_ret < 0)
                {
                    std::cout << "start_Cable_diag failed with ret: " << cable_diag_status_ret << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                    return promise.get_future();
                }
                else
                {
                    std::cout << "start_Cable_diag success with ret: " << cable_diag_status_ret << std::endl;
                    std::cout << "Cable diag status: " << static_cast<int>(cable_diag_status) << std::endl;

                    response_data[0] = static_cast<std::uint8_t>(cable_diag_status);
                }
            }
            else
            {
                response_data[0] = 0x03U;
            }

            // Check bits[5:1] individually and set corresponding response bytes
            // bit1 -> byte1, bit2 -> byte2, ..., bit5 -> byte5
            for (std::uint8_t bit_index = 1; bit_index <= 5; ++bit_index)
            {
                const std::uint8_t bit_mask = (1U << bit_index);
                const std::uint8_t bit_value = (reqData[0] & bit_mask);
                
                if (bit_value == 0x00U)
                {
                    // Bit is 0 -> set byte to 0x03
                    response_data[bit_index] = 0x03U;
                }
                else
                {
                    // Bit is 1 -> set byte to 0xFF
                    response_data[bit_index] = 0xFFU;
                }
            }

            operationOutput.responseData.assign(response_data.begin(), response_data.end());
            promise.set_value(operationOutput);
            #endif

            break;
        }
        case RID_4086:
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
            #if 0 // TBD, should request by CAN
            ara::diag::GenericRoutine::OperationOutput operationOutput{};
            std::vector<std::uint8_t> response_data(1, 0x00U);

            char master_slave_request = ((requestData[0] & 0x01U) != 0) ? '1' : '0';
            std::cout << "request master slave: " << static_cast<int>(master_slave_request) << std::endl;

            int master_slave_request_ret = set_Master_Slave(master_slave_request);
            if (master_slave_request_ret < 0)
            {
                std::cout << "set_Master_Slave failed with ret: " << master_slave_request_ret << std::endl;
                response_data[0] = 0x01U;
            }
            else
            {
                std::cout << "set_Master_Slave success with ret: " << master_slave_request_ret << std::endl;
                response_data[0] = 0x00U;
            }

            operationOutput.responseData.assign(response_data.begin(), response_data.end());
            promise.set_value(operationOutput);

            #endif

            break;
        }
        case RID_4087:
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
            #if 0 // TBD, should request by CAN
            const std::vector<std::uint8_t> reqData{requestData.begin(), requestData.end()};
            ara::diag::GenericRoutine::OperationOutput operationOutput{};
            std::vector<std::uint8_t> response_data(2, 0x00U);

            /// check if test mode request is set
            if ((reqData[0] & 0x01U) == 0x01U)
            {
                int set_test_mode_ret = set_test_mode(reqData[1]);
                if (set_test_mode_ret < 0)
                {
                    std::cout << "set_test_mode failed with ret: " << set_test_mode_ret << std::endl;
                    /// 01b: Test mode activation failed
                    response_data[0] = static_cast<std::uint8_t>((response_data[0] & 0xFCU) | 0x01U);
                }
                else
                {
                    std::cout << "set_test_mode success with ret: " << set_test_mode_ret << std::endl;
                    /// 00b: Test mode activated successfully
                    response_data[0] = static_cast<std::uint8_t>((response_data[0] & 0xFCU) | 0x00U);
                }
            }
            else
            {
                /// 11b:No request to activate Test Mode
                response_data[0] = static_cast<std::uint8_t>((response_data[0] & 0xFCU) | 0x03U);
            }

            // Map reqData[0] bit1..bit5 to response_data 2-bit fields.
            // Rule: req bit = 0 -> field value 0b11, req bit = 1 -> field value 0b10(test mode not supported).
            const auto set_pair_from_req_bit = [&reqData](std::uint8_t& dst, std::uint8_t dst_shift, std::uint8_t req_bit) {
                const std::uint8_t field_val = ((reqData[0] & static_cast<std::uint8_t>(1U << req_bit)) == 0U) ? 0x03U : 0x02U;
                const std::uint8_t clear_mask = static_cast<std::uint8_t>(~(0x03U << dst_shift));
                dst = static_cast<std::uint8_t>((dst & clear_mask) | static_cast<std::uint8_t>(field_val << dst_shift));
            };

            set_pair_from_req_bit(response_data[0], 2U, 1U); // req bit1 -> resp[0] bit3:2
            set_pair_from_req_bit(response_data[0], 4U, 2U); // req bit2 -> resp[0] bit5:4
            set_pair_from_req_bit(response_data[0], 6U, 3U); // req bit3 -> resp[0] bit7:6
            set_pair_from_req_bit(response_data[1], 0U, 4U); // req bit4 -> resp[1] bit1:0
            set_pair_from_req_bit(response_data[1], 2U, 5U); // req bit5 -> resp[1] bit3:2

            operationOutput.responseData.assign(response_data.begin(), response_data.end());
            promise.set_value(operationOutput);

            #endif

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

    switch (routineId)
    {
        case RID_4081:
        case RID_4084:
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
                    std::ignore = SetPositiveResponse(response_msg, 5U, promise);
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
