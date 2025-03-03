/*
 * IOInterface.cpp
 *
 *  Created on: Aug 27, 2021
 *      Author: silvi
 */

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
IOInterface::IOInterface(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                         ara::crypto::ipc::CryptoDataType* shmObj):
    Handler{serviceProvider, shmObj}
{
}

ara::crypto::ipc::IPCReturnCode
IOInterface::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));
    ara::crypto::ipc::IPCReturnCode result;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::IOInterfaceIsValid:
        result = isValid();
        break;
    case ara::crypto::ipc::ReqID::IOIntefaceDecrementRefCount:
        result = decrementRefCount();
        break;
    default:
    {
        CLOG_ERROR("Unknown request operation: %s", ReqID_toString(req.reqId));
        result = ara::crypto::ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ;
        break;
    }
    }
    return result;
}

ara::crypto::ipc::IPCReturnCode IOInterface::isValid() const
{
    keystore::IOInterfaceHandleType sourceIoiHandle;
    sourceIoiHandle.Id = static_cast<keystore::IOInterfaceIdType>(mShmObj->KeyHandleId);
    sourceIoiHandle.RuntimeVersion = static_cast<keystore::RuntimeVersionType>(mShmObj->Id_1);

    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(mServiceProvider);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    auto validIoiRes = ksp->get().IsIOInterfaceValid(sourceIoiHandle);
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
    keystore::IOInterfaceHandleType ioiHandle;
    ioiHandle.Id = static_cast<keystore::IOInterfaceIdType>(mShmObj->KeyHandleId);
    ioiHandle.RuntimeVersion = static_cast<keystore::RuntimeVersionType>(mShmObj->Id_1);
    ioiHandle.WriteAccess = static_cast<bool>(mShmObj->flag_1);
    ioiHandle.InstanceHandle =
        static_cast<keystore::CryptoObjectHandleType>(mShmObj->RefKeyHandleId);

    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(mServiceProvider);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    ksp->get().CloseIOInterface(ioiHandle);
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
