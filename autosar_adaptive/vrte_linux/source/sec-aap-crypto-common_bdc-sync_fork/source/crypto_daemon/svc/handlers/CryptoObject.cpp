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
                           keystore::IKeyStorageProvider& ksp):
    Handler{serviceProvider, shmObj},
    mKsp{ksp}
{
}

ara::crypto::ipc::IPCReturnCode
CryptoObject::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));
    ara::crypto::ipc::IPCReturnCode result{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::CryptoObjectDecrementRefCount:
        result = decrementRefCount();
        break;
    case ara::crypto::ipc::ReqID::CryptoObjectIncrementRefCount:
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
        CLOG_ERROR("Unknown request operation: %s", ReqID_toString(req.reqId));
        result = ara::crypto::ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ;
        break;
    }
    }
    return result;
}

ara::crypto::ipc::IPCReturnCode CryptoObject::decrementRefCount()
{
    auto cryptoObjectHandle = static_cast<keystore::CryptoObjectHandleType>(mShmObj->KeyHandleId);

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
    auto cryptoObjectHandle = static_cast<keystore::CryptoObjectHandleType>(mShmObj->KeyHandleId);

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
    keystore::IOInterfaceHandleType destIoiHandle;
    destIoiHandle.Id = static_cast<decltype(destIoiHandle.Id)>(mShmObj->RefKeyHandleId);
    destIoiHandle.RuntimeVersion =
        static_cast<decltype(destIoiHandle.RuntimeVersion)>(mShmObj->Id_1);
    destIoiHandle.WriteAccess = static_cast<decltype(destIoiHandle.WriteAccess)>(mShmObj->Id_2);
    destIoiHandle.InstanceHandle =
        static_cast<decltype(destIoiHandle.InstanceHandle)>(mShmObj->Id_3);

    auto sourceCryptoObjectHandle =
        static_cast<keystore::CryptoObjectHandleType>(mShmObj->KeyHandleId);

    auto saveResult = mKsp.SaveCryptoObject(destIoiHandle, sourceCryptoObjectHandle);
    if (!saveResult)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(saveResult.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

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
    const auto objId = mShmObj->KeyHandleId;
    const auto formatId = mShmObj->Id_3;

    if (!((formatId == ara::crypto::Serializable::kFormatDefault) ||
          (formatId == ara::crypto::Serializable::kFormatRawValueOnly)))
    {
        CLOG_ERROR("format not supported");
        mShmObj->ErrorCode = ara::crypto::CryptoErrc::kUnsupported;
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    const auto contentProps = mKsp.GetCryptoObjectContentProps(objId);
    if (!contentProps)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(contentProps.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    if (contentProps->mObjectType != ara::crypto::CryptoObjectType::kSignature)
    {
        CLOG_ERROR("only signatures are supported");
        mShmObj->ErrorCode = ara::crypto::CryptoErrc::kUnsupported;
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    const auto data = mKsp.GetCryptoObjectData(objId);
    if (!data)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(data.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    const ara::core::Span<uint8_t> buf{mShmObj->buffType.inOut_1};
    auto copyRes = ara::crypto::util::safemem::Copy(buf, *data, data->size());
    if (!copyRes)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(copyRes.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->buffType.inOutSz_1 = data->size();

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
