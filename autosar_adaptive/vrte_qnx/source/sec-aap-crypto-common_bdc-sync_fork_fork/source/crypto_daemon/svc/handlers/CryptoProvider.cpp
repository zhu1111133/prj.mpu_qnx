/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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

// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
ara::crypto::ipc::IPCReturnCode
CryptoProvider::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode result{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::SignatureGenerate:
    {
        mShmObj->ErrorCode =
            mSvc->GenerateSignature({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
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
                                                      mShmObj->Coid.mCouid,
                                                      mShmObj->KeySz_1,
                                                      mShmObj->KeySz_2);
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
    case ara::crypto::ipc::ReqID::GetProviderId:
    {
        result = getProviderId();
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
    case ara::crypto::ipc::ReqID::SHELoadKey:
        result = sheLoadKey();
        break;
    case ara::crypto::ipc::ReqID::IsDefaultRngSupported:
        result = isDefaultRngSupported();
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

ara::crypto::ipc::IPCReturnCode CryptoProvider::allocateVolatileContainer() const
{
    size_t capacity{mShmObj->KeySz_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
    ara::crypto::IOIHandle ioiHandle{static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId)};
    ara::crypto::IOIVersion ioiVersion{static_cast<ara::crypto::IOIVersion>(mShmObj->Id_1)};
    ara::crypto::IOIInstanceHandle coHandle{
        static_cast<ara::crypto::IOIInstanceHandle>(mShmObj->RefKeyHandleId)};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto expectedType = static_cast<ara::crypto::CryptoObjectType>(mShmObj->KeyType_1);

    mShmObj->flag_1 = false; // isSession
    mShmObj->flag_2 = false; // isExportable
    mShmObj->flag_3 = false; // hasPublicKey

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
    ara::crypto::IOIHandle ioiHandle{static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId)};
    ara::crypto::IOIVersion ioiVersion{static_cast<ara::crypto::IOIVersion>(mShmObj->Id_1)};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto expectedObject = static_cast<ara::crypto::CryptoObjectType>(mShmObj->KeyType_1);
    std::uint64_t symmetricWrapperCtxId{static_cast<std::uint64_t>(mShmObj->Id_2)};

    // isExportable is initialized from API

    mShmObj->flag_2 = false; // isSession

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result =
        mSvc->ImportSecuredObject(ioiHandle,
                                  ioiVersion,
                                  expectedObject,
                                  symmetricWrapperCtxId,
                                  {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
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
    ara::crypto::CryptoObjectHandle coHandle{
        static_cast<ara::crypto::CryptoObjectHandle>(mShmObj->KeyHandleId)};
    uint64_t symmetricWrapperCtxId{mShmObj->Id_2};
    ara::crypto::Serializable::FormatId formatId{
        static_cast<ara::crypto::Serializable::FormatId>(mShmObj->offset)};

    mShmObj->buffType.inOutSz_1 = mShmObj->buffType.inOut_1.size();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
    ara::crypto::IOIHandle ioiHandle{static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId)};
    ara::crypto::IOIVersion ioiVersion{static_cast<ara::crypto::IOIVersion>(mShmObj->Id_1)};
    ara::crypto::IOIInstanceHandle ioiInstanceHandle{
        static_cast<ara::crypto::IOIInstanceHandle>(mShmObj->Id_3)};
    ara::crypto::Serializable::FormatId formatId{
        static_cast<ara::crypto::Serializable::FormatId>(mShmObj->offset)};
    static_cast<void>(ioiInstanceHandle);

    uint64_t symmetricWrapperCtxId{mShmObj->Id_2};

    mShmObj->buffType.inOutSz_1 = mShmObj->buffType.inOut_1.size();

    // TODO: Once ExportSecuredObjectFromIOI will implemented, it shall actually take a
    // full IOInterfaceHandleType object and thus honor all elements e.g. InstanceHandle
    // InstanceHandle must als be reflected back to lib-side
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
    ksp::IOInterfaceHandleType ioi{};
    ioi.Id = mShmObj->KeyHandleId;
    ioi.RuntimeVersion = mShmObj->Id_1;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto expectedObject = static_cast<ara::crypto::CryptoObjectType>(mShmObj->KeyType_1);

    // Setting PublicObject to be always exportable
    mShmObj->flag_1 = true; // isExportable

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result =
        mSvc->ImportPublicObject(ioi,
                                 expectedObject,
                                 {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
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
    ksp::IOInterfaceHandleType ioiHandle{};
    ioiHandle.Id = static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId);
    ioiHandle.RuntimeVersion =
        static_cast<ksp::RuntimeVersionType>(mShmObj->Id_1); // Is it required ?
    ioiHandle.InstanceHandle = static_cast<ara::crypto::IOIInstanceHandle>(mShmObj->Id_3);

    ara::crypto::Serializable::FormatId formatId{
        static_cast<ara::crypto::Serializable::FormatId>(mShmObj->offset)};
    mShmObj->buffType.inOutSz_1 = mShmObj->buffType.inOut_1.size();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
    uint32_t ioiHandle{static_cast<ara::crypto::IOIHandle>(mShmObj->KeyHandleId)};
    uint64_t ioiVersion{static_cast<ara::crypto::IOIVersion>(mShmObj->Id_1)};
    uint64_t symmetricWrapperCtxId{static_cast<std::uint64_t>(mShmObj->Id_2)};

    mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();

    // isExportable is initialized from API

    mShmObj->flag_2 = false; // isSession

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = mSvc->SHELoadKey(ioiHandle,
                                   ioiVersion,
                                   symmetricWrapperCtxId,
                                   mShmObj->flag_1,
                                   mShmObj->flag_2,
                                   {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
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

ara::crypto::ipc::IPCReturnCode CryptoProvider::isDefaultRngSupported() const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = mSvc->IsDefaultRngSupported();

    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->flag_1 = *result;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

ara::crypto::ipc::IPCReturnCode CryptoProvider::getProviderId() const
{
    ara::crypto::ReadWriteMemRegion out{mShmObj->buffType.inOut_2.data(),
                                        mShmObj->buffType.inOut_2.size()};
    ara::crypto::ReadOnlyMemRegion in =
        mShmObj->flag_1 ? ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                                         mShmObj->buffType.inOutSz_1} :
                          ara::crypto::ReadOnlyMemRegion{};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = mSvc->GetProviderId(in, out);
    
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }
    mShmObj->buffType.inOutSz_2 = result.Value();
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
