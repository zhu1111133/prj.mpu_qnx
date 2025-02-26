/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "CryptoProviderHandler.hpp"

#include "ara/core/result.h"
#include "ara/core/utility.h"
#include "ara/core/vector.h"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include "ara/crypto/keys/key_slot_content_props.h"

#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcConnectionHelper.hpp"
#include "ObjectHandles.hpp"
#include "PrivateKeyImpl.hpp"
#include "PublicKeyImpl.hpp"
#include "SecretSeedImpl.hpp"
#include "SymmetricKeyImpl.hpp"
#include "VolatileTrustedContainerImpl.hpp"
#include "util/SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
// clang-format off
// RULECHECKER_comment(2, 10, check_max_parameters, "the method has similar signature as CryptoProvider::GeneratePrivateKey, cannot reduce the number any further", true)
// clang-format on
core::Result<void> CryptoProviderHandler::GeneratePrivateKey(std::size_t keySize,
                                                             std::uint64_t algId,
                                                             std::uint32_t allowedUsageFlags,
                                                             bool isSession,
                                                             bool isExportable,
                                                             std::uint32_t& privKeyId,
                                                             std::uint32_t& pubKeyId,
                                                             CryptoObjectUid& couid,
                                                             std::size_t& privKeySize,
                                                             std::size_t& pubKeySize) const
{
    mObj->KeySz_1 = keySize;
    mObj->Id_1 = algId;
    mObj->offset = allowedUsageFlags;
    mObj->flag_1 = isSession;
    mObj->flag_2 = isExportable;

    ipc::IPCRequest req{ipc::ReqID::GeneratePrivateKey};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    privKeyId = mObj->KeyHandleId;
    pubKeyId = mObj->RefKeyHandleId;
    couid = mObj->Coid.mCouid;
    privKeySize = mObj->KeySz_1;
    pubKeySize = mObj->KeySz_2;

    return {};
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "the method has similar signature as CryptoProvider::GenerateSeed, cannot reduce the number any further", true)
// clang-format on
core::Result<CryptoObject::COIdentifier>
CryptoProviderHandler::GenerateSeed(std::size_t seedSize,
                                    CryptoAlgId algId,
                                    AllowedUsageFlags allowedUsageFlags,
                                    bool isSession,
                                    bool isExportable) const
{
    mObj->KeySz_1 = seedSize;
    mObj->Id_1 = algId;
    mObj->offset = allowedUsageFlags;
    mObj->flag_1 = isSession;
    mObj->flag_2 = isExportable;

    ipc::IPCRequest req{ipc::ReqID::GenerateSeed};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<CryptoObject::COIdentifier>::FromError(err);
    }

    return {mObj->Coid};
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "the method has similar signature as CryptoProvider::GenerateSymmetricKey, cannot reduce the number any further", true)
// clang-format on
core::Result<CryptoObject::COIdentifier>
CryptoProviderHandler::GenerateSymmetricKey(const std::size_t keySize,
                                            const CryptoAlgId algId,
                                            const AllowedUsageFlags allowedUsageFlags,
                                            bool isSession,
                                            bool isExportable) const
{
    mObj->KeySz_1 = keySize;
    mObj->Id_1 = algId;
    mObj->offset = allowedUsageFlags;
    mObj->flag_1 = isSession;
    mObj->flag_2 = isExportable;

    ipc::IPCRequest req{ipc::ReqID::GenerateSymmetricKey};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<CryptoObject::COIdentifier>::FromError(err);
    }

    return {mObj->Coid};
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "the method has similar signature as CryptoProvider::CreateSignature, cannot reduce the number any further", true)
// clang-format on
core::Result<CryptoObjectHandle>
CryptoProviderHandler::CreateSignature(CryptoObjectHandle keyHandle,
                                       ReadOnlyMemRegion value,
                                       std::uint64_t signAlgId,
                                       std::uint64_t hashAlgId) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};

    auto copyRes = util::safemem::Copy(shmBuf, value, value.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<CryptoObjectHandle>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = value.size();

    mObj->KeyHandleId = keyHandle;
    mObj->Id_1 = signAlgId;
    mObj->Id_2 = hashAlgId;

    ipc::IPCRequest req{ipc::ReqID::SignatureGenerate};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<CryptoObjectHandle>::FromError(err);
    }

    return {mObj->KeyHandleId};
}

core::Result<void> CryptoProviderHandler::CreateHashDigest(const std::uint64_t hashAlgId,
                                                           ReadOnlyMemRegion value,
                                                           CryptoObject::COIdentifier& coid) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};

    auto copyRes = util::safemem::Copy(shmBuf, value, value.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = value.size();
    mObj->Id_1 = hashAlgId;

    ipc::IPCRequest req{ipc::ReqID::CreateHashDigest};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    coid = mObj->Coid;

    return {};
}

core::Result<CryptoObject::COIdentifier>
CryptoProviderHandler::loadObject(const IOInterfaceImpl& container,
                                  CryptoObjectType expectedType) const noexcept
{
    mObj->KeyHandleId = static_cast<decltype(mObj->KeyHandleId)>(container.getIOIHandleId());
    mObj->Id_1 = container.getIOIVersion();
    mObj->RefKeyHandleId =
        static_cast<decltype(mObj->RefKeyHandleId)>(container.getCOIdentifier().mHandleId);
    mObj->KeyType_1 = static_cast<decltype(mObj->KeyType_1)>(expectedType);

    ipc::IPCRequest req{ipc::ReqID::CryptoProviderLoadObject};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<CryptoObject::COIdentifier>::FromError(err);
    }

    CryptoObject::COIdentifier objectId{mObj->ContentProps1.mObjectType,
                                        mObj->ContentProps1.mObjectUid,
                                        mObj->KeyHandleId};

    return {objectId};
}

core::Result<SymmetricKey*>
CryptoProviderHandler::createSymmetricKey(const IOInterfaceImpl& container,
                                          const CryptoObject::COIdentifier& objectId) const noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_ComClient->GetServiceProvider());
    if (!conn)
    {
        return core::Result<SymmetricKey*>::FromError(conn.Error());
    }

    auto loadedCryptoObject =
        std::make_unique<SymmetricKeyImpl>(mObj->ContentProps1.mAlgId,
                                           mObj->ContentProps1.mContentAllowedUsage,
                                           std::move(conn).Value());
    if (!loadedCryptoObject)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<SymmetricKey*>::FromError(CryptoErrc::kBusyResource);
    }

    loadedCryptoObject->setExportable(mObj->flag_2);
    loadedCryptoObject->setSession(mObj->flag_1);

    loadedCryptoObject->setCOIdentifier(objectId);
    loadedCryptoObject->setActualKeySize(mObj->ContentProps1.mObjectSize);
    // TODO: Set dependence COID, currently not transmitted

    container.UpdateCOIdentifier(objectId);

    return core::Result<SymmetricKey*>::FromValue(loadedCryptoObject.release());
}

core::Result<PrivateKey*>
CryptoProviderHandler::createPrivateKey(const IOInterfaceImpl& container,
                                        const CryptoObject::COIdentifier& objectId) const noexcept
{
    std::unique_ptr<PublicKeyImpl> pPubKey;
    if (mObj->flag_3)
    {
        auto pubConn =
            NewIpcConnection(ipc::CtxID::CryptoObject, m_ComClient->GetServiceProvider());
        if (!pubConn)
        {
            return core::Result<PrivateKey*>::FromError(pubConn.Error());
        }

        pPubKey = std::make_unique<PublicKeyImpl>(mObj->ContentProps2.mAlgId,
                                                  mObj->ContentProps2.mContentAllowedUsage,
                                                  std::move(pubConn).Value());
        if (!pPubKey)
        {
            // coverity[autosar_cpp14_m0_1_2_violation] can be null
            // coverity[autosar_cpp14_m0_1_9_violation] can be null
            return core::Result<PrivateKey*>::FromError(CryptoErrc::kBusyResource);
        }

        pPubKey->setCOIdentifier({
            CryptoObjectType::kPublicKey,
            mObj->ContentProps2.mObjectUid,
            mObj->RefKeyHandleId,
        });

        pPubKey->setActualKeySize(mObj->ContentProps2.mObjectSize);
    }

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_ComClient->GetServiceProvider());
    if (!conn)
    {
        return core::Result<PrivateKey*>::FromError(conn.Error());
    }

    auto loadedCryptoObject =
        std::make_unique<PrivateKeyImpl>(mObj->ContentProps1.mAlgId,
                                         mObj->ContentProps1.mContentAllowedUsage,
                                         std::move(pPubKey),
                                         std::move(conn).Value());
    if (!loadedCryptoObject)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<PrivateKey*>::FromError(CryptoErrc::kBusyResource);
    }

    loadedCryptoObject->setSession(mObj->flag_1);
    loadedCryptoObject->setExportable(mObj->flag_2);

    loadedCryptoObject->setCOIdentifier(objectId);
    loadedCryptoObject->setActualKeySize(mObj->ContentProps1.mObjectSize);

    // TODO: Set dependence COID, currently not transmitted

    container.UpdateCOIdentifier(objectId);

    return core::Result<PrivateKey*>::FromValue(loadedCryptoObject.release());
}

core::Result<PublicKey*>
CryptoProviderHandler::createPublicKey(const IOInterfaceImpl& container,
                                       const CryptoObject::COIdentifier& objectId) const noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_ComClient->GetServiceProvider());
    if (!conn)
    {
        return core::Result<PublicKey*>::FromError(conn.Error());
    }

    auto loadedCryptoObject =
        std::make_unique<PublicKeyImpl>(mObj->ContentProps1.mAlgId,
                                        mObj->ContentProps1.mContentAllowedUsage,
                                        std::move(conn).Value());
    if (!loadedCryptoObject)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<PublicKey*>::FromError(CryptoErrc::kBusyResource);
    }

    loadedCryptoObject->setExportable(mObj->flag_2);
    loadedCryptoObject->setSession(mObj->flag_1);

    loadedCryptoObject->setCOIdentifier(objectId);
    loadedCryptoObject->setActualKeySize(mObj->ContentProps1.mObjectSize);
    // TODO: Set dependence COID, currently not transmitted

    container.UpdateCOIdentifier(objectId);

    return core::Result<PublicKey*>::FromValue(loadedCryptoObject.release());
}

core::Result<SecretSeed*>
CryptoProviderHandler::createSecretSeed(const IOInterfaceImpl& container,
                                        const CryptoObject::COIdentifier& objectId) const noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_ComClient->GetServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed*>::FromError(conn.Error());
    }

    auto loadedCryptoObject =
        std::make_unique<SecretSeedImpl>(mObj->ContentProps1.mAlgId,
                                         mObj->ContentProps1.mContentAllowedUsage,
                                         nullptr,
                                         std::move(conn).Value());
    if (!loadedCryptoObject)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<SecretSeed*>::FromError(CryptoErrc::kBusyResource);
    }

    loadedCryptoObject->setCOIdentifier(objectId);
    loadedCryptoObject->setActualKeySize(mObj->ContentProps1.mObjectSize);

    container.UpdateCOIdentifier(objectId);

    return core::Result<SecretSeed*>::FromValue(loadedCryptoObject.release());
}

core::Result<CryptoObject*>
CryptoProviderHandler::LoadObject(const IOInterface& container,
                                  CryptoObjectType expectedType) const noexcept
{
    const auto& containerImpl = static_cast<const IOInterfaceImpl&>(container);

    auto objectId = loadObject(containerImpl, expectedType);
    if (!objectId)
    {
        return core::Result<CryptoObject*>::FromError(objectId.Error());
    }

    auto result = core::Result<CryptoObject*>::FromError(CryptoErrc::kResourceFault);

    switch (mObj->ContentProps1.mObjectType)
    {
    case CryptoObjectType::kSymmetricKey:
    {
        auto res = createSymmetricKey(containerImpl, *objectId);
        if (!res)
        {
            result.EmplaceError(res.Error());
        }
        else
        {
            result.EmplaceValue(res.Value());
        }
    }
    break;

    case CryptoObjectType::kPrivateKey:
    {
        auto res = createPrivateKey(containerImpl, *objectId);
        if (!res)
        {
            result.EmplaceError(res.Error());
        }
        else
        {
            result.EmplaceValue(res.Value());
        }
    }
    break;

    case CryptoObjectType::kPublicKey:
    {
        auto res = createPublicKey(containerImpl, *objectId);
        if (!res)
        {
            result.EmplaceError(res.Error());
        }
        else
        {
            result.EmplaceValue(res.Value());
        }
    }
    break;

    case CryptoObjectType::kSecretSeed:
    {
        auto res = createSecretSeed(containerImpl, *objectId);
        if (!res)
        {
            result.EmplaceError(res.Error());
        }
        else
        {
            result.EmplaceValue(res.Value());
        }
    }
    break;

    default:
    {
        result.EmplaceError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    break;
    }

    return result;
}

core::Result<SymmetricKey*>
CryptoProviderHandler::LoadSymmetricKey(const IOInterface& container,
                                        CryptoObjectType expectedType) const noexcept
{
    const auto& containerImpl = static_cast<const IOInterfaceImpl&>(container);

    auto objectId = loadObject(containerImpl, expectedType);
    if (!objectId)
    {
        return core::Result<SymmetricKey*>::FromError(objectId.Error());
    }

    return createSymmetricKey(containerImpl, *objectId);
}

core::Result<PrivateKey*>
CryptoProviderHandler::LoadPrivateKey(const IOInterface& container,
                                      CryptoObjectType expectedType) const noexcept
{
    const auto& containerImpl = static_cast<const IOInterfaceImpl&>(container);

    auto objectId = loadObject(containerImpl, expectedType);
    if (!objectId)
    {
        return core::Result<PrivateKey*>::FromError(objectId.Error());
    }

    return createPrivateKey(containerImpl, *objectId);
}

core::Result<PublicKey*>
CryptoProviderHandler::LoadPublicKey(const IOInterface& container,
                                     CryptoObjectType expectedType) const noexcept
{
    const auto& containerImpl = static_cast<const IOInterfaceImpl&>(container);

    auto objectId = loadObject(containerImpl, expectedType);
    if (!objectId)
    {
        return core::Result<PublicKey*>::FromError(objectId.Error());
    }

    return createPublicKey(containerImpl, *objectId);
}

core::Result<void> CryptoProviderHandler::ImportObject(ReadOnlyMemRegion iData,
                                                       IOInterfaceImpl& targetIoi,
                                                       CryptoObjectType expectedObject) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};

    auto copyRes = util::safemem::Copy(shmBuf, iData, iData.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = static_cast<decltype(mObj->buffType.inOutSz_1)>(iData.size());

    CryptoObjectUid couid{};
    CryptoObject::COIdentifier objectId{expectedObject, couid, 0U};
    targetIoi.setCOIdentifier(objectId);

    mObj->KeyType_1 = static_cast<decltype(mObj->KeyType_1)>(expectedObject);
    mObj->KeyHandleId = static_cast<decltype(mObj->KeyHandleId)>(targetIoi.getIOIHandleId());
    mObj->Id_1 = static_cast<decltype(mObj->Id_1)>(targetIoi.getIOIVersion());

    ipc::IPCRequest req{ipc::ReqID::ImportPublicObject};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    targetIoi.setIOIHandleId(mObj->KeyHandleId);
    targetIoi.setIOIVersion(mObj->Id_1);

    targetIoi.setSession(mObj->flag_1);
    targetIoi.setExportable(mObj->flag_2);

    targetIoi.setCOIdentifier(
        {mObj->ContentProps1.mObjectType, mObj->ContentProps1.mObjectUid, 0U});
    targetIoi.setPrimitiveId(mObj->ContentProps1.mAlgId);
    targetIoi.setAllowedUsage(mObj->ContentProps1.mContentAllowedUsage);
    targetIoi.setPayloadSize(mObj->ContentProps1.mObjectSize);

    // TODO: Set dependence COID, currently not transmitted

    return {};
}

core::Result<core::Vector<core::Byte>>
CryptoProviderHandler::ExportObject(const IOInterface& container,
                                    Serializable::FormatId formatId) const
{
    const auto& containerImpl = static_cast<const IOInterfaceImpl&>(container);
    mObj->KeyHandleId = containerImpl.getIOIHandleId();
    mObj->Id_1 = containerImpl.getIOIVersion();
    mObj->Id_3 = containerImpl.getCOIdentifier().mHandleId;
    mObj->offset = formatId;

    ipc::IPCRequest req{ipc::ReqID::ExportPublicObject};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    core::Vector<core::Byte> result{};
    result.resize(mObj->buffType.inOutSz_1);

    auto copyRes = util::safemem::Copy(result,
                                       core::Span<uint8_t>{mObj->buffType.inOut_1},
                                       mObj->buffType.inOutSz_1);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    ara::crypto::IOIInstanceHandle instanceHandle{
        static_cast<ara::crypto::IOIInstanceHandle>(mObj->Id_3)};

    auto coIdentifier = containerImpl.getCOIdentifier();
    coIdentifier.mHandleId = instanceHandle;
    containerImpl.UpdateCOIdentifier(coIdentifier);

    return result;
}

core::Result<VolatileTrustedContainer::Uptr>
CryptoProviderHandler::AllocVolatileContainer(ipc::Connection::Uptr&& conn,
                                              std::size_t capacity) const noexcept
{
    mObj->KeySz_1 = static_cast<decltype(mObj->KeySz_1)>(capacity);

    ipc::IPCRequest req{ipc::ReqID::CryptoProviderAllocateContainer};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<VolatileTrustedContainer::Uptr>::FromError(err);
    }

    auto io = std::make_unique<IOInterfaceImpl>(std::move(conn), mObj->KeyHandleId, mObj->Id_1);
    if (!io)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<VolatileTrustedContainer::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    io->setCapacity(capacity);
    io->setIsVolatile(true);
    io->setIsWriteable(true);
    io->setTypeRestriction(CryptoObjectType::kUndefined);

    auto container = std::make_unique<VolatileTrustedContainerImpl>(std::move(io));
    if (!container)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<VolatileTrustedContainer::Uptr>::FromError(CryptoErrc::kBusyResource);
    }
    return VolatileTrustedContainer::Uptr{std::move(container)};
}

core::Result<core::Vector<core::Byte>>
CryptoProviderHandler::ExportSecuredCryptoObject(CryptoObjectHandle handle,
                                                 TransportCtxId ctxId,
                                                 Serializable::FormatId formatId) const
{
    mObj->KeyHandleId = static_cast<decltype(mObj->KeyHandleId)>(handle);
    mObj->Id_2 = static_cast<decltype(mObj->Id_2)>(ctxId);
    mObj->offset = static_cast<decltype(mObj->offset)>(formatId);

    ipc::IPCRequest req{ipc::ReqID::ExportPrivateCryptoObject};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    core::Vector<core::Byte> result{};
    result.resize(mObj->buffType.inOutSz_1);

    auto copyRes = util::safemem::Copy(result,
                                       core::Span<uint8_t>{mObj->buffType.inOut_1},
                                       mObj->buffType.inOutSz_1);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    return result;
}

core::Result<core::Vector<core::Byte>>
CryptoProviderHandler::ExportSecuredIOInterface(const IOInterface& container,
                                                TransportCtxId ctxId,
                                                Serializable::FormatId formatId) const
{
    const auto& containerImpl = static_cast<const IOInterfaceImpl&>(container);
    const uint32_t handle{containerImpl.getCOIdentifier().mHandleId};

    const auto version = containerImpl.getIOIVersion();

    mObj->KeyHandleId = static_cast<decltype(mObj->KeyHandleId)>(handle);
    mObj->Id_1 = static_cast<decltype(mObj->Id_1)>(version);
    mObj->Id_2 = static_cast<decltype(mObj->Id_2)>(ctxId);
    mObj->offset = static_cast<decltype(mObj->offset)>(formatId);

    ipc::IPCRequest req{ipc::ReqID::ExportPrivateIOInterface};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    core::Vector<core::Byte> result{};
    result.resize(mObj->buffType.inOutSz_1);

    auto copyRes = util::safemem::Copy(result,
                                       core::Span<uint8_t>{mObj->buffType.inOut_1},
                                       mObj->buffType.inOutSz_1);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    return result;
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "the method has similar signature as CryptoProvider::ImportSecuredObject, cannot reduce the number any further", true)
// clang-format on
core::Result<core::Optional<core::Vector<core::Byte>>>
CryptoProviderHandler::ImportSecuredObject(ReadOnlyMemRegion iData,
                                           IOInterfaceImpl& targetIoi,
                                           CryptoObjectType expectedObject,
                                           TransportCtxId ctxId,
                                           bool isExportable) const
{
    using RetType = core::Result<core::Optional<core::Vector<core::Byte>>>;

    CryptoObjectUid couid{};
    CryptoObject::COIdentifier objectId{expectedObject, couid, 0U};
    targetIoi.setCOIdentifier(objectId);

    mObj->KeyHandleId = static_cast<decltype(mObj->KeyHandleId)>(targetIoi.getIOIHandleId());
    mObj->KeyType_1 = static_cast<decltype(mObj->KeyType_1)>(expectedObject);
    mObj->Id_1 = static_cast<decltype(mObj->Id_1)>(targetIoi.getIOIVersion());
    mObj->Id_2 = static_cast<decltype(mObj->Id_2)>(ctxId);
    mObj->flag_1 = isExportable;

    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};

    auto copyRes = util::safemem::Copy(shmBuf, iData, iData.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return RetType::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = static_cast<decltype(mObj->buffType.inOutSz_1)>(iData.size());

    ipc::IPCRequest req{ipc::ReqID::ImportPrivateObject};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return RetType::FromError(err);
    }

    targetIoi.setIOIHandleId(mObj->KeyHandleId);
    targetIoi.setIOIVersion(mObj->Id_1);
    targetIoi.setExportable(mObj->flag_1);
    targetIoi.setSession(mObj->flag_2);
    targetIoi.setCOIdentifier(
        {mObj->ContentProps1.mObjectType, mObj->ContentProps1.mObjectUid, 0U});
    targetIoi.setPrimitiveId(mObj->ContentProps1.mAlgId);
    targetIoi.setAllowedUsage(mObj->ContentProps1.mContentAllowedUsage);
    targetIoi.setPayloadSize(mObj->ContentProps1.mObjectSize);

    return RetType{{}};
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "the method has similar signature as CryptoProvider::ImportSecuredObject, cannot reduce the number any further", true)
// clang-format on
core::Result<core::Optional<core::Vector<core::Byte>>>
CryptoProviderHandler::SHELoadKey(ReadOnlyMemRegion iData,
                                  IOInterfaceImpl& targetIoi,
                                  CryptoObjectType expectedObject,
                                  TransportCtxId ctxId,
                                  bool isExportable) const noexcept
{
    using RetType = core::Result<core::Optional<core::Vector<core::Byte>>>;

    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};

    auto copyRes = util::safemem::Copy(shmBuf, iData, iData.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return RetType::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = static_cast<decltype(mObj->buffType.inOutSz_1)>(iData.size());

    CryptoObjectUid couid{};
    CryptoObject::COIdentifier objectId{expectedObject, couid, 0U};
    targetIoi.setCOIdentifier(objectId);

    mObj->KeyHandleId = static_cast<decltype(mObj->KeyHandleId)>(targetIoi.getIOIHandleId());
    mObj->KeyType_1 = static_cast<decltype(mObj->KeyType_1)>(expectedObject);
    mObj->Id_1 = static_cast<decltype(mObj->Id_1)>(targetIoi.getIOIVersion());
    mObj->Id_2 = static_cast<decltype(mObj->Id_2)>(ctxId);
    mObj->flag_1 = isExportable;

    ipc::IPCRequest req{ipc::ReqID::SHELoadKey};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return RetType::FromError(err);
    }

    targetIoi.setIOIHandleId(mObj->KeyHandleId);
    targetIoi.setIOIVersion(mObj->Id_1);
    targetIoi.setExportable(mObj->flag_1);
    targetIoi.setSession(mObj->flag_2);
    targetIoi.setCOIdentifier(
        {mObj->ContentProps1.mObjectType, mObj->ContentProps1.mObjectUid, 0U});
    targetIoi.setPrimitiveId(mObj->ContentProps1.mAlgId);
    targetIoi.setAllowedUsage(mObj->ContentProps1.mContentAllowedUsage);
    targetIoi.setPayloadSize(mObj->ContentProps1.mObjectSize);

    core::Vector<core::Byte> result{};
    result.resize(mObj->buffType.inOutSz_2);

    copyRes = util::safemem::Copy(result,
                                  core::Span<uint8_t>{mObj->buffType.inOut_2},
                                  mObj->buffType.inOutSz_2);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return RetType::FromError(copyRes.Error());
    }

    return {result};
}

core::Result<bool> CryptoProviderHandler::IsDefaultRngSupported() const noexcept
{
    ipc::IPCRequest req{ipc::ReqID::IsDefaultRngSupported};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to check if rng is supported";
        return core::Result<bool>::FromError(err);
    }

    return mObj->flag_1;
}

core::Result<std::size_t>
CryptoProviderHandler::GetProviderID(core::Optional<ReadOnlyMemRegion> in,
                                     ReadWriteMemRegion out) const noexcept
{
    using RetType = core::Result<std::size_t>;

    if (in.has_value())
    {
        const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};

        auto copyRes = util::safemem::Copy(shmBuf, *in, in->size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy input to shm";
            return RetType::FromError(copyRes.Error());
        }
        mObj->buffType.inOutSz_1 = in->size();
        mObj->flag_1 = true;
    }

    ipc::IPCRequest req{ipc::ReqID::GetProviderId};

    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return RetType::FromError(err);
    }

    if (out.size() < mObj->buffType.inOutSz_2)
    {
        LOG_ERROR << "ouput size smaller than ProviderId";
        return RetType::FromError(CryptoErrc::kRuntimeFault);
    }

    auto copyRes = util::safemem::Copy(out,
                                       core::Span<uint8_t>{mObj->buffType.inOut_2},
                                       mObj->buffType.inOutSz_2);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return RetType::FromError(copyRes.Error());
    }

    return {mObj->buffType.inOutSz_2};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
