/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "IOInterface.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "CryptoLog.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
ara::crypto::ipc::IPCReturnCode
IOInterface::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    ara::crypto::ipc::IPCReturnCode result{};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::IOInterfaceIsValid:
        result = isValid();
        break;
    case ara::crypto::ipc::ReqID::DecrementRefCount:
        result = decrementRefCount();
        break;
    default:
    {
        LOG_ERROR << "Unknown request operation:" << ReqID_toString(req.reqId);
        result = ara::crypto::ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ;
        break;
    }
    }
    return result;
}

ara::crypto::ipc::IPCReturnCode IOInterface::isValid() const
{
    ksp::IOInterfaceHandleType sourceIoiHandle{};
    sourceIoiHandle.Id = static_cast<ksp::IOInterfaceId>(mShmObj->KeyHandleId);
    sourceIoiHandle.RuntimeVersion = static_cast<ksp::RuntimeVersionType>(mShmObj->Id_1);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();
    
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validIoiRes = ksp.IsIOInterfaceValid(sourceIoiHandle);
    if (validIoiRes.HasValue())
    {
        mShmObj->offset = validIoiRes.Value();
    }
    else
    {
        // The AR API does not expect here any error. Thus, in an error case, we simply
        // tell the API, the IOI is not Valid
        mShmObj->offset = false;
    }
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode IOInterface::decrementRefCount() const
{
    // TODO: Check if all elements are populated from Lib
    ksp::IOInterfaceHandleType ioiHandle{};
    ioiHandle.Id = static_cast<ksp::IOInterfaceId>(mShmObj->KeyHandleId);
    ioiHandle.RuntimeVersion = static_cast<ksp::RuntimeVersionType>(mShmObj->Id_1);
    ioiHandle.WriteAccess = static_cast<bool>(mShmObj->flag_1);
    ioiHandle.InstanceHandle =
        static_cast<ksp::CryptoObjectHandleType>(mShmObj->RefKeyHandleId);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    ksp.CloseIOInterface(ioiHandle);
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
