#include "KeyStorageProvider.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

#include "ksp/KeyStorageProviderFactory.hpp"

using namespace ara::crypto::ipc;
using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace handlers
{
KeyStorageProvider::KeyStorageProvider(CryptoDataType* shmObj, uid_t peerUid):
    Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj},
    mPeerUid{peerUid}
{
}

IPCReturnCode KeyStorageProvider::handleClientRequest(const IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    if (req.reqId == ReqID::KeySlotLoad)
    {
        return loadKeySlot();
    }

    CLOG_ERROR("Unknown request operation: %s", ReqID_toString(req.reqId));
    return IPCReturnCode::DAEMON_UNKNOWN_REQ;
}

IPCReturnCode KeyStorageProvider::loadKeySlot()
{
    size_t iSpecSize = std::min(mShmObj->buffType.inOutSz_1, mShmObj->buffType.inOut_1.size());

    // reinterpret_cast added in order to avoid the c_style_cast and the extended SCA warnings
    // regarding the usage of it. the below cast will not have a negative impact. We are casting two
    // similar data types (from uint8_t* to char*).
    auto iSpec = ara::core::InstanceSpecifier(ara::core::StringView(
        const_cast<char*>(reinterpret_cast<const char*>(mShmObj->buffType.inOut_1.data())),
        iSpecSize));

    CLOG_INFO(" iSpec = %s", iSpec.ToString().data());

    auto keySlotLoaded = ara::core::Result<bool>::FromError(CryptoErrc::kLogicFault);
    do
    {
        auto ksp = keystore::KeyStorageProviderFactory::GetInstance().Get(iSpec, mPeerUid);
        if (!ksp)
        {
            keySlotLoaded.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
            break;
        }

        auto keySlot = ksp->get().LoadKeySlot(iSpec, mPeerUid);
        if (!keySlot)
        {
            keySlotLoaded.EmplaceError(keySlot.Error());
            break;
        }

        CLOG_INFO(" keySlot = %u", keySlot->Id);

        auto associatedProviderHandle = ksp->get().GetAssociatedProviderHandle(*keySlot);
        if (!associatedProviderHandle)
        {
            keySlotLoaded.EmplaceError(associatedProviderHandle.Error());
            break;
        }

        auto protoProps = ksp->get().GetKeySlotPrototypeProps(*keySlot);
        if (!protoProps)
        {
            keySlotLoaded.EmplaceError(protoProps.Error());
            break;
        }

        auto isEmpty = ksp->get().IsKeySlotEmpty(*keySlot);
        if (!isEmpty.HasValue())
        {
            keySlotLoaded.EmplaceError(isEmpty.Error());
            break;
        }

        if (!isEmpty.Value())
        {
            auto contentProps = ksp->get().GetKeySlotContentProps(*keySlot);
            if (!contentProps)
                break;

            memcpy(mShmObj->buffType.inOut_1.data(), &contentProps.Value(), sizeof(contentProps.Value()));
            mShmObj->buffType.inOutSz_1 = sizeof(contentProps.Value());
        }
        else
        {
            mShmObj->buffType.inOutSz_1 = 0;
        }

        mShmObj->KeyHandleId = keySlot.Value().Id;
        mShmObj->Id_1 = keySlot.Value().RuntimeVersion;
        mShmObj->offset = associatedProviderHandle.Value();

        memcpy(mShmObj->buffType.inOut_2.data(), &protoProps.Value(), sizeof(protoProps.Value()));
        mShmObj->buffType.inOutSz_2 = sizeof(protoProps.Value());

        keySlotLoaded.EmplaceValue(true);
    } while (false);

    if (keySlotLoaded)
    {
        mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    }
    else
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(keySlotLoaded.Error().Value());
    }

    return IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
