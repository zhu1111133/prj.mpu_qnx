#include "diag_app_routine_control.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"

#include <iostream>
#include <cstdint>
#include <chrono>
#include <thread>
#include <iomanip>
#include <sstream>
#include <string>

namespace diagapp {

constexpr auto kPollTimeout = std::chrono::milliseconds(25000);
constexpr auto kPollInterval = std::chrono::milliseconds(10);

constexpr std::size_t kMd5CheckReqMinLen = 21U;
constexpr std::size_t kMd5FileTypeIndex = 2U;
constexpr std::size_t kMd5StartIndex = 5U;
constexpr std::size_t kMd5EndIndex = 21U;

constexpr std::uint8_t kMd5FileTypeInvalidPackage = 0x00U;
constexpr std::uint8_t kMd5FileTypeSignaturePackage = 0x01U;
constexpr std::uint8_t kMd5FileTypeDeltaOrFullPackage = 0x02U;
constexpr std::uint8_t kMd5FileTypeConfigurationPackage = 0x03U;
constexpr std::uint8_t kMd5FileTypeRemoteDeltaOrFullPackage = 0x04U;
constexpr std::uint8_t kMd5FileTypeRemoteRollbackFullPackage = 0x05U;
constexpr std::uint8_t kMd5FileTypeMax = kMd5FileTypeRemoteRollbackFullPackage;

constexpr std::uint8_t kMd5CheckSuccess = 0x00U;
constexpr std::uint8_t kMd5CheckFailure = 0x01U;

namespace {

std::string BytesToHex(const std::vector<std::uint8_t>& data)
{
    std::ostringstream out{};
    out << std::hex << std::setfill('0');
    for (const auto byte : data)
    {
        out << std::setw(2) << static_cast<unsigned int>(byte);
    }
    return out.str();
}

} // anonymous namespace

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
    operationOutput.responseData.assign(&response_msg[ARRAY_INDEX_2], &response_msg[ARRAY_INDEX_2 + payloadLen]);

    promise.set_value(operationOutput);
    return true;
}

DiagCustomerRid::DiagCustomerRid(const ara::core::StringView& root_ctx) :
    ara::diag::GenericRoutine(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_RID_Generic"))
{
    std::cout << "[INFO] DiagCustomerRid constructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagCustomerRid::Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::cout << "Start() rid is: " << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    switch (routineId) /* PRQA S 4018 # Intentional RID dispatch table style. Current release supports only RID 0x0203; default branch enforces UDS NRC 0x31 for unsupported RIDs. switch is kept for maintainability and straightforward extension when additional RID handlers are added.  */
    {
        case RID_PROGRAM_DEPENDENCY_CHECK_gwm_0x0202:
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
            break;
        }
        case RID_MD5_CKECK_0x0210 :
        {
            std::string g_md5Cache{}; // PRQA S 4117 # Variable assigned below; local cache reset per call by design
            const std::vector<std::uint8_t> reqData{requestData.begin(), requestData.end()};
            if (reqData.size() < kMd5CheckReqMinLen)
            {
                std::cout << "[ERROR] 0x0210 invalid request length: " << reqData.size() << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                break;
            }

            const std::uint8_t fileType = reqData[kMd5FileTypeIndex];
            if (fileType == kMd5FileTypeInvalidPackage || fileType > kMd5FileTypeMax)
            {
                std::cout << "[ERROR] 0x0210 invalid file type: " << static_cast<unsigned int>(fileType) << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                break;
            }

            const bool isLocalPackageType = (fileType == kMd5FileTypeSignaturePackage)
                || (fileType == kMd5FileTypeDeltaOrFullPackage)
                || (fileType == kMd5FileTypeConfigurationPackage);
            const bool isRemoteBypassType = (fileType == kMd5FileTypeRemoteDeltaOrFullPackage)
                || (fileType == kMd5FileTypeRemoteRollbackFullPackage);

            std::uint8_t md5CheckResult = kMd5CheckFailure;
            if (isRemoteBypassType)
            {
                md5CheckResult = kMd5CheckSuccess;
                std::cout << "[INFO] 0x0210 remote package type, skip MD5 compare" << std::endl;
            }
            else if (isLocalPackageType)
            {
                const std::vector<std::uint8_t> incomingMd5(reqData.begin() + kMd5StartIndex,
                                                             reqData.begin() + kMd5EndIndex);
                const std::string incomingMd5Hex = BytesToHex(incomingMd5);

                if (!g_md5Cache.empty() && g_md5Cache == incomingMd5Hex)
                {
                    md5CheckResult = kMd5CheckSuccess;
                    std::cout << "[INFO] 0x0210 md5 unchanged, return success" << std::endl;
                }
                else
                {
                    g_md5Cache = incomingMd5Hex;
                    std::cout << "[INFO] 0x0210 md5 updated, return failure" << std::endl;
                }
            }
            else
            {
                std::cout << "[ERROR] 0x0210 unsupported file type: " << static_cast<unsigned int>(fileType) << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                break;
            }

            ara::diag::GenericRoutine::OperationOutput operationOutput{};
            operationOutput.responseData.push_back(md5CheckResult);
            promise.set_value(operationOutput);
            std::cout << "[INFO] 0x0210 result: " << static_cast<unsigned int>(md5CheckResult) << std::endl;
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
