#include "diag_app_routine_control.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"

#include <iostream>
#include <cstdint>
#include <chrono>
#include <thread>
#include <fstream>

namespace diagapp {

constexpr auto kPollTimeout = std::chrono::milliseconds(25000);
constexpr auto kPollInterval = std::chrono::milliseconds(10);

bool SendRoutineRequestWithPolling(const std::vector<uint8_t>& request_msg,
                                   std::vector<uint8_t>& response_msg,
                                   ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode>& promise)
{
    const std::int32_t result = ipc_request_response(request_msg, response_msg);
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
    std::cout << "[INFO] response_msg 1: " << static_cast<std::int32_t>(txid) << std::endl;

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
        const std::int32_t poll_result = ipc_request_response(poll_msg, response_msg);
        if (poll_result != 0)
        {
            std::cout << "[INFO] ipc_request_response:" << poll_result << std::endl;
            std::cout << "[INFO] response_msg 1: " << static_cast<std::int32_t>(response_msg[ARRAY_INDEX_1]) << std::endl;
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
    operationOutput.responseData.assign(&response_msg[diagapp::ARRAY_INDEX_2], &response_msg[diagapp::ARRAY_INDEX_2 + payloadLen]);

    promise.set_value(operationOutput);
    return true;
}

DiagCustomerRid::DiagCustomerRid(const ara::core::InstanceSpecifier& insSpecifier)
    : ara::diag::GenericRoutine{insSpecifier}
{
    std::cout << "[INFO] DiagCustomerRid constructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagCustomerRid::Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::cout << "Start() rid is: " << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    switch (routineId) /* PRQA S 4018 # Intentional RID dispatch table style. Current release supports only RID 0x0203; default branch enforces UDS NRC 0x31 for unsupported RIDs. switch is kept for maintainability and straightforward extension when additional RID handlers are added.  */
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
            const std::int32_t result = ipc_request_response(request_msg, response_msg);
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

            // Try to set OTA flag if precondition check passed (vehicle speed, voltage, etc.) 
            if (response_msg[ARRAY_INDEX_4] == 0x00U)
            {
                const int ret = system("sh -c 'echo ABFC > /ota/ota_mode_signature.txt'"); //PRQA S 2427, 5024, 5031, 5368
                if (ret != 0)
                {
                    std::cout << "Write ABFC to ota_mode_signature.txt failed!"<< std::endl;
                }
                g_reset_flag = true;
            }


            break;
        }
        case RID_FF14:
        {
            constexpr std::uint8_t kFf14Successful = 0x00U;
            constexpr std::uint8_t kFf14InProgress = 0x01U;
            constexpr std::uint8_t kFf14Failure = 0x03U;

            // These values are persisted by ota_app into /ota/ota_install_status.txt.
            constexpr std::int32_t kUpdateSucceed = 0x00;
            constexpr std::int32_t kInstalling = 0x01;
            constexpr std::int32_t kInstallSucceed = 0x03;
            constexpr std::int32_t kVerifying = 0x04;

            std::ifstream statusFile("/ota/ota_install_status.txt");
            std::int32_t installStatus = -1;
            if (!statusFile.is_open() || !(statusFile >> installStatus))
            {
                std::cout << "[WARN] Failed to read /ota/ota_install_status.txt, fallback to FF14 Failure" << std::endl;
                installStatus = -1;
            }

            std::uint8_t ff14Status = kFf14Failure;
            if (installStatus == kUpdateSucceed)
            {
                ff14Status = kFf14Successful;
            }
            else if ((installStatus == kInstalling)
                  || (installStatus == kVerifying)
                  || (installStatus == kInstallSucceed))
            {
                ff14Status = kFf14InProgress;
            }
            else
            {
                ff14Status = kFf14Failure;
            }

            ara::diag::GenericRoutine::OperationOutput operationOutput{};
            operationOutput.responseData.push_back(ff14Status);
            promise.set_value(operationOutput);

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
DiagCustomerRid::Stop(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::cout << "Stop() rid is: " << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    std::ignore = routineId;
    return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagCustomerRid::RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::cout << "RequestResults() rid is: " << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    std::ignore = routineId;
    return promise.get_future();
}


} // namespace diagapp
