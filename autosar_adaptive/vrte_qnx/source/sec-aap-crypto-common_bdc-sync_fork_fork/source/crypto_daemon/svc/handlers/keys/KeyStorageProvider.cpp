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
    if (req.reqId == ReqID::KeySlotLoad)
    {
        return loadKeySlot();
    }

    LOG_ERROR << "Unknown request operation:" << ReqID_toString(req.reqId);
    return IPCReturnCode::DAEMON_UNKNOWN_REQ;
}

IPCReturnCode KeyStorageProvider::loadKeySlot()
{
    size_t iSpecSize {std::min(mShmObj->buffType.inOutSz_1, mShmObj->buffType.inOut_1.size())};

    // reinterpret_cast added in order to avoid the c_style_cast and the extended SCA warnings
    // regarding the usage of it. the below cast will not have a negative impact. We are casting two
    // similar data types (from uint8_t* to char*).
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iSpec = ara::core::InstanceSpecifier(ara::core::StringView(
        const_cast<char*>(reinterpret_cast<const char*>(mShmObj->buffType.inOut_1.data())),
        iSpecSize));

    LOG_INFO << "iSpec:" << iSpec.ToString();

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotLoaded = ara::core::Result<bool>::FromError(CryptoErrc::kLogicFault);
    do
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto& ksp = ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto keySlot = ksp.LoadKeySlot(iSpec, mPeerUid);
        if (!keySlot)
        {
            keySlotLoaded.EmplaceError(keySlot.Error());
            break;
        }

        LOG_INFO << "keySlot:" << keySlot->Id;

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto associatedProviderHandle = ksp.GetAssociatedProviderHandle(*keySlot);
        if (!associatedProviderHandle)
        {
            keySlotLoaded.EmplaceError(associatedProviderHandle.Error());
            break;
        }

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto protoProps = ksp.GetKeySlotPrototypeProps(*keySlot);
        if (!protoProps)
        {
            keySlotLoaded.EmplaceError(protoProps.Error());
            break;
        }

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto isEmpty = ksp.IsKeySlotEmpty(*keySlot);
        if (!isEmpty.HasValue())
        {
            keySlotLoaded.EmplaceError(isEmpty.Error());
            break;
        }

        if (!isEmpty.Value())
        {
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto contentProps = ksp.GetKeySlotContentProps(*keySlot);
            if (!contentProps)
            {
                break;
            }

            memcpy(mShmObj->buffType.inOut_1.data(),
                   &contentProps.Value(),
                   sizeof(contentProps.Value()));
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
