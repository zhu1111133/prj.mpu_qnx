#include "diag_app_routine_control.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"

#include <iostream>
#include <cstdint>

namespace diagapp {

DiagCustomerRid::DiagCustomerRid(ara::core::InstanceSpecifier insSpecifier)
    : ara::diag::GenericRoutine{std::move(insSpecifier)}
{
    std::cout << "[INFO] DiagCustomerRid constructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagCustomerRid::Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::cout << "Start() rid is" << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    switch (routineId)
    {
        case RID_FF12:
        {
            // Response data of positive respone message
            ara::diag::GenericRoutine::OperationOutput operationOutput{};

            std::vector<std::uint8_t> Data{0x00};
            operationOutput.responseData.assign(Data.begin(), Data.end());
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
DiagCustomerRid::Stop(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::cout << "Stop() rid is" << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    switch (routineId)
    {
        case RID_FF12:
        {
            // Response data of positive respone message
            ara::diag::GenericRoutine::OperationOutput operationOutput{};

            std::vector<std::uint8_t> Data(1, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());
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
DiagCustomerRid::RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::cout << "RequestResults() rid is" << routineId << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    switch (routineId)
    {
        case RID_FF12:
        {
            // Response data of positive respone message
            ara::diag::GenericRoutine::OperationOutput operationOutput{};

            std::vector<std::uint8_t> Data(5, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());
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

} // namespace diagapp
