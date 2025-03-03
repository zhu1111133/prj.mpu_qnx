#include "CryptoProvider.hpp"

#include "CryptoLog.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
CryptoProvider::CryptoProvider(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                               ara::crypto::ipc::CryptoDataType* shmObj,
                               providers::CryptoProvider::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
CryptoProvider::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    // RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
    CLOG_INFO("reqId=[%hu/%s]", static_cast<uint16_t>(req.reqId), ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode result = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::SignatureGenerate:
    {
        mShmObj->ErrorCode = mSvc->GenerateSignature(mShmObj->buffType.inOut_1.data(),
                                                     mShmObj->buffType.inOutSz_1,
                                                     mShmObj->Id_1,
                                                     mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::CreateHashDigest:
    {
        mShmObj->ErrorCode =
            mSvc->CreateHashDigest(mShmObj->Id_1,
                                   {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                                   mShmObj->Coid);
        break;
    }
    case ara::crypto::ipc::ReqID::GeneratePrivateKey:
    {
        mShmObj->ErrorCode = mSvc->GeneratePrivateKey(mShmObj->KeySz_1,
                                                      mShmObj->Id_1,
                                                      mShmObj->offset,
                                                      mShmObj->flag_1,
                                                      mShmObj->flag_2,
                                                      mShmObj->KeyHandleId,
                                                      mShmObj->RefKeyHandleId,
                                                      mShmObj->Guid_1,
                                                      mShmObj->KeySz_1,
                                                      mShmObj->KeySz_2,
                                                      mShmObj->algId);
        break;
    }
    case ara::crypto::ipc::ReqID::GenerateSeed:
    {
        mShmObj->ErrorCode = mSvc->GenerateSeed(mShmObj->KeySz_1,
                                                mShmObj->Id_1,
                                                mShmObj->offset,
                                                mShmObj->flag_1,
                                                mShmObj->flag_1,
                                                mShmObj->Coid);
        break;
    }
    case ara::crypto::ipc::ReqID::GenerateSymmetricKey:
    {
        mShmObj->ErrorCode = mSvc->GenerateSymmetricKey(mShmObj->KeySz_1,
                                                        mShmObj->Id_1,
                                                        mShmObj->offset,
                                                        mShmObj->flag_1,
                                                        mShmObj->flag_2,
                                                        mShmObj->Coid);
        break;
    }
    case ara::crypto::ipc::ReqID::ExportPublicObject:
        result = exportPublicObject();
        break;
    case ara::crypto::ipc::ReqID::ImportPublicObject:
        result = importPublicObject();
        break;
    case ara::crypto::ipc::ReqID::CryptoProviderAllocateContainer:
        result = allocateVolatileContainer();
        break;
    case ara::crypto::ipc::ReqID::CryptoProviderLoadObject:
        result = loadObject();
        break;
    case ara::crypto::ipc::ReqID::ImportPrivateObject:
        result = importSecuredObject();
        break;
    case ara::crypto::ipc::ReqID::ExportPrivateCryptoObject:
        result = exportSecuredObjectFromCO();
        break;
    case ara::crypto::ipc::ReqID::ExportPrivateIOInterface:
        result = exportSecuredObjectFromIOI();
        break;
    case ara::crypto::ipc::ReqID::SHE_LOAD_KEY:
        result = sheLoadKey();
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

ara::crypto::ipc::IPCReturnCode CryptoProvider::allocateVolatileContainer() const
{
    auto capacity = mShmObj->KeySz_1;

    auto result = mSvc->AllocVolatileContainer(capacity, mShmObj->KeyHandleId, mShmObj->Id_1);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoProvider::loadObject() const
{
    auto ioiHandle = static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId);
    auto ioiVersion = static_cast<ara::crypto::IOIVersion>(mShmObj->Id_1);
    auto coHandle = static_cast<ara::crypto::IOIInstanceHandle>(mShmObj->RefKeyHandleId);
    auto expectedType = static_cast<ara::crypto::CryptoObjectType>(mShmObj->KeyType_1);

    mShmObj->flag_1 = false; // isSession
    mShmObj->flag_2 = false; // isExportable
    mShmObj->flag_3 = false; // hasPublicKey

    auto result = mSvc->LoadObject(ioiHandle,
                                   ioiVersion,
                                   coHandle,
                                   expectedType,
                                   mShmObj->flag_1,
                                   mShmObj->flag_2,
                                   mShmObj->ContentProps1,
                                   mShmObj->KeyHandleId,
                                   mShmObj->ContentProps2,
                                   mShmObj->flag_3,
                                   mShmObj->RefKeyHandleId);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoProvider::importSecuredObject() const
{
    auto ioiHandle = static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId);
    auto ioiVersion = static_cast<ara::crypto::IOIVersion>(mShmObj->Id_1);
    auto expectedObject = static_cast<ara::crypto::CryptoObjectType>(mShmObj->KeyType_1);
    auto symmetricWrapperCtxId = static_cast<std::uint64_t>(mShmObj->Id_2);
    auto* data = &mShmObj->buffType.inOut_1[0U];
    auto dataSize = mShmObj->buffType.inOutSz_1;

    // isExportable is initialized from API

    mShmObj->flag_2 = false; // isSession

    auto result = mSvc->ImportSecuredObject(ioiHandle,
                                            ioiVersion,
                                            expectedObject,
                                            symmetricWrapperCtxId,
                                            {data, dataSize},
                                            mShmObj->flag_1,
                                            mShmObj->flag_2,
                                            mShmObj->ContentProps1);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->KeyHandleId = ioiHandle;
    mShmObj->Id_1 = ioiVersion;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoProvider::exportSecuredObjectFromCO() const
{
    auto coHandle = static_cast<ara::crypto::CryptoObjectHandle>(mShmObj->KeyHandleId);
    auto symmetricWrapperCtxId = mShmObj->Id_2;
    auto formatId = static_cast<ara::crypto::Serializable::FormatId>(mShmObj->offset);

    mShmObj->buffType.inOutSz_1 = mShmObj->buffType.inOut_1.size();

    auto result = mSvc->ExportSecuredObjectFromCO(coHandle,
                                                  symmetricWrapperCtxId,
                                                  mShmObj->buffType.inOut_1.data(),
                                                  mShmObj->buffType.inOutSz_1,
                                                  formatId);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoProvider::exportSecuredObjectFromIOI() const
{
    auto ioiHandle = static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId);
    auto ioiVersion = static_cast<ara::crypto::IOIVersion>(mShmObj->Id_1);
    auto ioiInstanceHandle = static_cast<ara::crypto::IOIInstanceHandle>(mShmObj->Id_3);
    auto formatId = static_cast<ara::crypto::Serializable::FormatId>(mShmObj->offset);
    static_cast<void>(ioiInstanceHandle);

    auto symmetricWrapperCtxId = mShmObj->Id_2;

    mShmObj->buffType.inOutSz_1 = mShmObj->buffType.inOut_1.size();

    // TODO: Once ExportSecuredObjectFromIOI will implemented, it shall actually take a
    // full IOInterfaceHandleType object and thus honor all elements e.g. InstanceHandle
    // InstanceHandle must als be reflected back to lib-side
    auto result = mSvc->ExportSecuredObjectFromIOI(ioiHandle,
                                                   ioiVersion,
                                                   symmetricWrapperCtxId,
                                                   mShmObj->buffType.inOut_1.data(),
                                                   mShmObj->buffType.inOutSz_1,
                                                   formatId);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->Id_3 = 0U; // ioiInstanceHandle;
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoProvider::importPublicObject() const
{
    keystore::IOInterfaceHandleType ioi;
    ioi.Id = mShmObj->KeyHandleId;
    ioi.RuntimeVersion = mShmObj->Id_1;

    auto expectedObject = static_cast<ara::crypto::CryptoObjectType>(mShmObj->KeyType_1);
    auto dataSize = mShmObj->buffType.inOutSz_1;
    auto* data = &mShmObj->buffType.inOut_1[0U];

    mShmObj->flag_1 = false; // isSession

    // Setting PublicObject to be always exportable
    mShmObj->flag_1 = true; // isExportable

    auto result = mSvc->ImportPublicObject(ioi,
                                           expectedObject,
                                           data,
                                           dataSize,
                                           mShmObj->flag_1,
                                           mShmObj->flag_2,
                                           mShmObj->ContentProps1);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->KeyHandleId = ioi.Id;
    mShmObj->Id_1 = ioi.RuntimeVersion;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoProvider::exportPublicObject() const
{
    // formulate the IOI handle
    keystore::IOInterfaceHandleType ioiHandle;
    ioiHandle.Id = static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId);
    ioiHandle.RuntimeVersion =
        static_cast<keystore::RuntimeVersionType>(mShmObj->Id_1); // Is it required ?
    ioiHandle.InstanceHandle = static_cast<ara::crypto::IOIInstanceHandle>(mShmObj->Id_3);

    auto formatId = static_cast<ara::crypto::Serializable::FormatId>(mShmObj->offset);
    mShmObj->buffType.inOutSz_1 = mShmObj->buffType.inOut_1.size();

    auto result = mSvc->ExportPublicObject(ioiHandle,
                                           formatId,
                                           mShmObj->buffType.inOut_1.data(),
                                           mShmObj->buffType.inOutSz_1);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->Id_3 = ioiHandle.InstanceHandle;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoProvider::sheLoadKey() const
{
    auto ioiHandle = static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId);
    auto expectedObject = static_cast<ara::crypto::CryptoObjectType>(mShmObj->KeyType_1);
    auto ioiVersion = static_cast<ara::crypto::IOIVersion>(mShmObj->Id_1);
    auto symmetricWrapperCtxId = static_cast<std::uint64_t>(mShmObj->Id_2);
    auto* data = &mShmObj->buffType.inOut_1[0U];
    auto dataSize = mShmObj->buffType.inOutSz_1;

    mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();

    // isExportable is initialized from API

    mShmObj->flag_2 = false; // isSession

    auto result = mSvc->SHELoadKey(ioiHandle,
                                   ioiVersion,
                                   expectedObject,
                                   symmetricWrapperCtxId,
                                   mShmObj->flag_1,
                                   mShmObj->flag_2,
                                   data,
                                   dataSize,
                                   mShmObj->ContentProps1,
                                   mShmObj->buffType.inOut_2.data(),
                                   mShmObj->buffType.inOutSz_2);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->KeyHandleId = ioiHandle;
    mShmObj->Id_1 = ioiVersion;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
