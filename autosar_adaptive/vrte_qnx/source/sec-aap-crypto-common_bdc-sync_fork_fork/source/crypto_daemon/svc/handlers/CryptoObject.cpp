/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "CryptoObject.hpp"
#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace handlers
{

CryptoObject::CryptoObject(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                           ara::crypto::ipc::CryptoDataType* shmObj,
                           ksp::IKeyStorageProvider& ksp,
                           providers::CryptoProvider::Uptr&& cp):
    Handler{serviceProvider, shmObj},
    mKsp{ksp},
    mCp{std::move(cp)}
{
}

ara::crypto::ipc::IPCReturnCode
CryptoObject::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    ara::crypto::ipc::IPCReturnCode result{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::DecrementRefCount:
        result = decrementRefCount();
        break;
    case ara::crypto::ipc::ReqID::IncrementRefCount:
        result = incrementRefCount();
        break;
    case ara::crypto::ipc::ReqID::CryptoObjectSave:
        result = save();
        break;
    case ara::crypto::ipc::ReqID::ExportPublicly:
        result = exportPublicly();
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

ara::crypto::ipc::IPCReturnCode CryptoObject::decrementRefCount()
{
    ksp::CryptoObjectHandleType cryptoObjectHandle{
        static_cast<ksp::CryptoObjectHandleType>(mShmObj->KeyHandleId)};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = mKsp.DecrementRefCountCryptoObject(cryptoObjectHandle);
    if (!res)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(res.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoObject::incrementRefCount()
{
    ksp::CryptoObjectHandleType cryptoObjectHandle{
        static_cast<ksp::CryptoObjectHandleType>(mShmObj->KeyHandleId)};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = mKsp.IncrementRefCountCryptoObject(cryptoObjectHandle);
    if (!res)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(res.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoObject::save()
{
    ksp::IOInterfaceHandleType destIoiHandle{};
    destIoiHandle.Id = static_cast<decltype(destIoiHandle.Id)>(mShmObj->RefKeyHandleId);
    destIoiHandle.RuntimeVersion =
        static_cast<decltype(destIoiHandle.RuntimeVersion)>(mShmObj->Id_1);
    destIoiHandle.WriteAccess = static_cast<decltype(destIoiHandle.WriteAccess)>(mShmObj->Id_2);
    destIoiHandle.InstanceHandle =
        static_cast<decltype(destIoiHandle.InstanceHandle)>(mShmObj->Id_3);

    ksp::CryptoObjectHandleType sourceCryptoObjectHandle{
        static_cast<ksp::CryptoObjectHandleType>(mShmObj->KeyHandleId)};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto saveResult = mKsp.SaveCryptoObject(destIoiHandle, sourceCryptoObjectHandle);
    if (!saveResult)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(saveResult.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto contentProps = mKsp.GetIOInterfaceContentProps(destIoiHandle);
    if (!contentProps)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(contentProps.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->ContentProps1 = contentProps.Value();

    mShmObj->flag_1 = contentProps->mIsExportable;
    mShmObj->flag_2 = contentProps->mIsSession;
    mShmObj->KeyHandleId = destIoiHandle.Id;
    mShmObj->Id_1 = destIoiHandle.RuntimeVersion;
    mShmObj->RefKeyHandleId = destIoiHandle.InstanceHandle;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoObject::exportPublicly() const
{
    const uint32_t objId{mShmObj->KeyHandleId};
    const ara::crypto::Serializable::FormatId formatId{mShmObj->Id_3};

    auto result = mCp->ExportPublicly(objId, formatId, mShmObj->buffType.inOut_1);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->buffType.inOutSz_1 = *result;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
