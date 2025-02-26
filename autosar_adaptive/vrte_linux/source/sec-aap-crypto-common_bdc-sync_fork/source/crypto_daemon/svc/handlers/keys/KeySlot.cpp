
#include "KeySlot.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

#include "ksp/KeyStorageProviderFactory.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"

using namespace ara::crypto::ipc;

namespace svc
{
namespace crypto
{
namespace handlers
{
KeySlot::KeySlot(CryptoDataType* shmObj): Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj}
{
}

IPCReturnCode KeySlot::handleClientRequest(const IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));
    IPCReturnCode res{IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ReqID::KeySlotClear:
    {
        res = clear();
        break;
    }
    case ReqID::KeySlotOpen:
    {
        res = open();
        break;
    }
    case ReqID::KeySlotDecrementRefCount:
    {
        res = decrementRefCount();
        break;
    }
    case ReqID::KeySlotSaveCopy:
    {
        res = saveCopy();
        break;
    }
    case ReqID::KeySlotIsEmpty:
    {
        res = getIsEmpty();
        break;
    }
    case ReqID::KeySlotContentProps:
    {
        res = getContentProps();
        break;
    }
    case ReqID::KeySlotPrototypeProps:
    {
        res = getPrototypeProps();
        break;
    }

    default:
    {
        CLOG_ERROR("Unknown request operation: %s", ReqID_toString(req.reqId));
        res = IPCReturnCode::DAEMON_UNKNOWN_REQ;
        break;
    }
    }
    return res;
}

ara::crypto::ipc::IPCReturnCode KeySlot::clear() const
{
    keystore::KeySlotHandleType keySlotHandle;
    keySlotHandle.Id = static_cast<keystore::KeySlotIdType>(mShmObj->KeyHandleId);
    keySlotHandle.RuntimeVersion = mShmObj->Id_1;

    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(keySlotHandle.Id);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return IPCReturnCode::NO_ERROR;
    }

    auto keySlotCleared = ksp->get().ClearKeySlot(keySlotHandle);
    if (!keySlotCleared)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(keySlotCleared.Error().Value());
        return IPCReturnCode::NO_ERROR;
    }
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return IPCReturnCode::NO_ERROR;
}
ara::crypto::ipc::IPCReturnCode KeySlot::getIsEmpty() const
{
    /* Target Key Slot */
    keystore::KeySlotHandleType targetKeySlot;
    targetKeySlot.Id = static_cast<decltype(targetKeySlot.Id)>(mShmObj->KeyHandleId);
    targetKeySlot.RuntimeVersion =
        static_cast<decltype(targetKeySlot.RuntimeVersion)>(mShmObj->Id_1);
    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(targetKeySlot.Id);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return IPCReturnCode::NO_ERROR;
    }

    // check if slot is empty
    auto isEmpty = ksp->get().IsKeySlotEmpty(targetKeySlot);
    if (!isEmpty.HasValue())
    {
        CLOG_ERROR("Failed to IsKeySlotEmpty. Error: %s", isEmpty.Error().Message().data());

        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(isEmpty.Error().Value());
        return IPCReturnCode::NO_ERROR;
    }
    mShmObj->flag_1 = isEmpty.Value();
    return IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode KeySlot::getContentProps() const
{
    /* Target Key Slot */
    keystore::KeySlotHandleType targetKeySlot;
    targetKeySlot.Id = static_cast<decltype(targetKeySlot.Id)>(mShmObj->KeyHandleId);
    targetKeySlot.RuntimeVersion =
        static_cast<decltype(targetKeySlot.RuntimeVersion)>(mShmObj->Id_1);
    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(targetKeySlot.Id);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return IPCReturnCode::NO_ERROR;
    }

    auto props = ksp->get().GetKeySlotContentProps(targetKeySlot);
    if (!props)
    {
        CLOG_ERROR("Failed to get content props from KeySlot. Error: %s",
                   props.Error().Message().data());

        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(props.Error().Value());
        return IPCReturnCode::NO_ERROR;
    }
    ara::crypto::keys::KeySlotContentProps contentProps = props.Value();
    static_cast<void>(memcpy(mShmObj->buffType.inOut_1.data(), &contentProps, sizeof(contentProps)));
    mShmObj->buffType.inOutSz_1 = sizeof(contentProps);
    return IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode KeySlot::getPrototypeProps() const
{
    /* Target Key Slot */
    keystore::KeySlotHandleType targetKeySlot;
    targetKeySlot.Id = static_cast<decltype(targetKeySlot.Id)>(mShmObj->KeyHandleId);
    targetKeySlot.RuntimeVersion =
        static_cast<decltype(targetKeySlot.RuntimeVersion)>(mShmObj->Id_1);
    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(targetKeySlot.Id);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return IPCReturnCode::NO_ERROR;
    }

    auto props = ksp->get().GetKeySlotPrototypeProps(targetKeySlot);
    if (!props)
    {
        CLOG_ERROR("Failed to get content props from KeySlot. Error: %s",

                   props.Error().Message().data());

        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(props.Error().Value());

        return IPCReturnCode::NO_ERROR;
    }
    static_cast<void>(memcpy(mShmObj->buffType.inOut_1.data(), &props.Value(), sizeof(props.Value())));
    mShmObj->buffType.inOutSz_1 = sizeof(props.Value());
    return IPCReturnCode::NO_ERROR;
}
ara::crypto::ipc::IPCReturnCode KeySlot::open() const
{
    keystore::KeySlotHandleType keySlotHandle;
    keySlotHandle.Id = mShmObj->KeyHandleId;
    keySlotHandle.RuntimeVersion =
        static_cast<decltype(keySlotHandle.RuntimeVersion)>(mShmObj->Id_1);

    auto writable = static_cast<bool>(mShmObj->offset);

    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(keySlotHandle.Id);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return IPCReturnCode::NO_ERROR;
    }

    // TODO: subscribeForUpdates for now always false
    auto keySlotIoi = ksp->get().OpenKeySlot(keySlotHandle, false, writable);
    if (!keySlotIoi)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(keySlotIoi.Error().Value());
        return IPCReturnCode::NO_ERROR;
    }

    mShmObj->KeyHandleId = keySlotIoi->Id;
    mShmObj->Id_1 = keySlotIoi->RuntimeVersion;
    mShmObj->RefKeyHandleId = 0U;
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode KeySlot::decrementRefCount() const
{
    keystore::KeySlotHandleType keySlotHandle;
    keySlotHandle.Id = mShmObj->KeyHandleId;
    keySlotHandle.RuntimeVersion = 0;

    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(keySlotHandle.Id);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return IPCReturnCode::NO_ERROR;
    }

    ksp->get().ReleaseKeySlotObject(keySlotHandle);
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode KeySlot::saveCopy() const
{
    /* Target Key Slot */
    keystore::KeySlotHandleType targetKeySlot;
    targetKeySlot.Id = static_cast<decltype(targetKeySlot.Id)>(mShmObj->KeyHandleId);
    targetKeySlot.RuntimeVersion =
        static_cast<decltype(targetKeySlot.RuntimeVersion)>(mShmObj->Id_1);

    /* Source IOI */
    keystore::IOInterfaceHandleType sourceIoiHandle;
    sourceIoiHandle.Id = static_cast<decltype(sourceIoiHandle.Id)>(mShmObj->RefKeyHandleId);
    sourceIoiHandle.RuntimeVersion =
        static_cast<decltype(sourceIoiHandle.RuntimeVersion)>(mShmObj->Id_2);
    sourceIoiHandle.WriteAccess = false;
    sourceIoiHandle.InstanceHandle =
        static_cast<decltype(sourceIoiHandle.InstanceHandle)>(mShmObj->Id_3);

    auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(targetKeySlot.Id);
    if (!ksp)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kUnreservedResource);
        return IPCReturnCode::NO_ERROR;
    }

    CLOG_INFO("Saving IOI[%d,%d] into KeySlot[%d]",
              sourceIoiHandle.Id,
              sourceIoiHandle.InstanceHandle,
              targetKeySlot.Id);
    auto saveResult = ksp->get().SaveCopyToKeySlot(targetKeySlot, sourceIoiHandle);
    if (!saveResult)
    {
        CLOG_ERROR("Failed to save IOI into KeySlot. Error: %s",
                   saveResult.Error().Message().data());
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(saveResult.Error().Value());
        return IPCReturnCode::NO_ERROR;
    }

    mShmObj->Id_1 = targetKeySlot.RuntimeVersion;
    mShmObj->Id_3 = sourceIoiHandle.InstanceHandle;
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
