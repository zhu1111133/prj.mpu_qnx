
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
    case ReqID::DecrementRefCount:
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
        LOG_ERROR << "Unknown request operation:" << ReqID_toString(req.reqId);
        res = IPCReturnCode::DAEMON_UNKNOWN_REQ;
        break;
    }
    }
    return res;
}

ara::crypto::ipc::IPCReturnCode KeySlot::clear() const
{
    ksp::KeySlotHandleType keySlotHandle{};
    keySlotHandle.Id = static_cast<ksp::KeySlotId>(mShmObj->KeyHandleId);
    keySlotHandle.RuntimeVersion = mShmObj->Id_1;

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotCleared = ksp.ClearKeySlot(keySlotHandle);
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
    ksp::KeySlotHandleType targetKeySlot{};
    targetKeySlot.Id = static_cast<decltype(targetKeySlot.Id)>(mShmObj->KeyHandleId);
    targetKeySlot.RuntimeVersion =
        static_cast<decltype(targetKeySlot.RuntimeVersion)>(mShmObj->Id_1);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    // check if slot is empty
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isEmpty = ksp.IsKeySlotEmpty(targetKeySlot);
    if (!isEmpty.HasValue())
    {
        LOG_ERROR << "Failed to IsKeySlotEmpty. Error:" << isEmpty.Error().Message();

        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(isEmpty.Error().Value());
        return IPCReturnCode::NO_ERROR;
    }
    mShmObj->flag_1 = isEmpty.Value();
    return IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode KeySlot::getContentProps() const
{
    /* Target Key Slot */
    ksp::KeySlotHandleType targetKeySlot{};
    targetKeySlot.Id = static_cast<decltype(targetKeySlot.Id)>(mShmObj->KeyHandleId);
    targetKeySlot.RuntimeVersion =
        static_cast<decltype(targetKeySlot.RuntimeVersion)>(mShmObj->Id_1);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto props = ksp.GetKeySlotContentProps(targetKeySlot);
    if (!props)
    {
        LOG_ERROR << "Failed to get content props from KeySlot. Error:" << props.Error().Message();

        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(props.Error().Value());
        return IPCReturnCode::NO_ERROR;
    }
    ara::crypto::keys::KeySlotContentProps contentProps {props.Value()};
    static_cast<void>(
        memcpy(mShmObj->buffType.inOut_1.data(), &contentProps, sizeof(contentProps)));
    mShmObj->buffType.inOutSz_1 = sizeof(contentProps);
    return IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode KeySlot::getPrototypeProps() const
{
    /* Target Key Slot */
    ksp::KeySlotHandleType targetKeySlot{};
    targetKeySlot.Id = static_cast<decltype(targetKeySlot.Id)>(mShmObj->KeyHandleId);
    targetKeySlot.RuntimeVersion =
        static_cast<decltype(targetKeySlot.RuntimeVersion)>(mShmObj->Id_1);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto props = ksp.GetKeySlotPrototypeProps(targetKeySlot);
    if (!props)
    {
        LOG_ERROR << "Failed to get prototype props from KeySlot. Error:"
                  << props.Error().Message();

        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(props.Error().Value());

        return IPCReturnCode::NO_ERROR;
    }
    static_cast<void>(
        memcpy(mShmObj->buffType.inOut_1.data(), &props.Value(), sizeof(props.Value())));
    mShmObj->buffType.inOutSz_1 = sizeof(props.Value());
    return IPCReturnCode::NO_ERROR;
}
ara::crypto::ipc::IPCReturnCode KeySlot::open() const
{
    ksp::KeySlotHandleType keySlotHandle{};
    keySlotHandle.Id = mShmObj->KeyHandleId;
    keySlotHandle.RuntimeVersion =
        static_cast<decltype(keySlotHandle.RuntimeVersion)>(mShmObj->Id_1);

    bool writable {static_cast<bool>(mShmObj->offset)};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    // TODO: subscribeForUpdates for now always false
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotIoi = ksp.OpenKeySlot(keySlotHandle, false, writable);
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
    ksp::KeySlotHandleType keySlotHandle{};
    keySlotHandle.Id = mShmObj->KeyHandleId;
    keySlotHandle.RuntimeVersion = 0;

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    ksp.ReleaseKeySlotObject(keySlotHandle);
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode KeySlot::saveCopy() const
{
    /* Target Key Slot */
    ksp::KeySlotHandleType targetKeySlot{};
    targetKeySlot.Id = static_cast<decltype(targetKeySlot.Id)>(mShmObj->KeyHandleId);
    targetKeySlot.RuntimeVersion =
        static_cast<decltype(targetKeySlot.RuntimeVersion)>(mShmObj->Id_1);

    /* Source IOI */
    ksp::IOInterfaceHandleType sourceIoiHandle{};
    sourceIoiHandle.Id = static_cast<decltype(sourceIoiHandle.Id)>(mShmObj->RefKeyHandleId);
    sourceIoiHandle.RuntimeVersion =
        static_cast<decltype(sourceIoiHandle.RuntimeVersion)>(mShmObj->Id_2);
    sourceIoiHandle.WriteAccess = false;
    sourceIoiHandle.InstanceHandle =
        static_cast<decltype(sourceIoiHandle.InstanceHandle)>(mShmObj->Id_3);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    LOG_INFO << "Saving IOI[" << sourceIoiHandle.Id << "," << sourceIoiHandle.InstanceHandle
             << "] into KeySlot[" << targetKeySlot.Id << "]";

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto saveResult = ksp.SaveCopyToKeySlot(targetKeySlot, sourceIoiHandle);
    if (!saveResult)
    {
        LOG_ERROR << "Failed to save IOI into KeySlot. Error:" << saveResult.Error().Message();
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
