/*
 * KeyDecapsulatorPrivateCtxImpl.cpp
 *
 *  Created on: Aug 21, 2019
 *      Author: silvi
 */

#include "KeyDecapsulatorPrivateCtxImpl.hpp"
#include "IpcConnectionHelper.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "KeyImpl.hpp"
#include "SecretSeedImpl.hpp"
#include "base_id_types.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
KeyDecapsulatorPrivateCtxImpl::KeyDecapsulatorPrivateCtxImpl(AlgId iAlgId,
                                                             CryptoProvider* cryptoProvider,
                                                             ipc::Connection::Uptr&& conn) noexcept:
    KeyDecapsulatorPrivateCtx(),
    m_AlgId(iAlgId),
    m_ExtensionService(std::make_unique<ExtensionServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<KeyDecapsulatorPrivateCtxHandler>((std::move(conn)))),
    m_ErrorHandler(std::make_unique<ErrorHandlerKeyDecapsulatorPrivateCtx>(iAlgId)),
    m_Provider{cryptoProvider}
{
}

//----------Inherited member functions
CryptoPrimitiveId::Uptr KeyDecapsulatorPrivateCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

bool KeyDecapsulatorPrivateCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService->getServiceData().isKeyAvailable();
}

ExtensionService::Uptr KeyDecapsulatorPrivateCtxImpl::GetExtensionService() const noexcept
{
    ExtensionService::Uptr aService{std::make_unique<ExtensionServiceImpl>(*m_ExtensionService)};
    return aService;
}

core::Result<SecretSeed::Uptrc> KeyDecapsulatorPrivateCtxImpl::DecapsulateSeed(
    ReadOnlyMemRegion input,
    core::Optional<AllowedUsageFlags> allowedUsage) const noexcept
{
    static_cast<void>(allowedUsage); // static_cast added to avoid SCA warnings (unused_parameter)

    DEF_FUN_LOG

    auto err = m_ErrorHandler->ValidateDecapsulateSeed(IsInitialized(), input);
    if (!err)
    {
        return err;
    }

    std::uint32_t aSecretSeedId;
    std::size_t aSecretSeedSz = 0U;
    ara::crypto::Guid generator;
    std::uint64_t version;

    auto res = m_handler->decapsulateSeed(input, aSecretSeedId, aSecretSeedSz, generator, version);
    if (!res)
    {
        LOG_ERROR("decapsulateSeed failed");
        return core::Result<SecretSeed::Uptrc>::FromError(res.Error());
    }

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto pSecretSeed =
        std::make_unique<SecretSeedImpl>(m_AlgId,
                                         m_ExtensionService->getServiceData().getAllowedFlags(),
                                         m_Provider,
                                         std::move(conn));

    pSecretSeed->setActualKeySize(aSecretSeedSz);

    CryptoObjectUid couid;
    couid.mGeneratorUid = generator;
    couid.mVersionStamp = version;

    pSecretSeed->setCOIdentifier({CryptoObjectType::kSecretSeed, couid, aSecretSeedId});

    LOG_INFO("pSecretSeed->GetPayloadSize() = ", pSecretSeed->GetPayloadSize());

    return SecretSeed::Uptrc(std::move(pSecretSeed));
}

core::Result<SymmetricKey::Uptrc> KeyDecapsulatorPrivateCtxImpl::DecapsulateKey(
    ReadOnlyMemRegion input,
    CryptoAlgId keyingDataAlgId,
    KeyDerivationFunctionCtx& kdf,
    CryptoAlgId kekAlgId,
    core::Optional<AllowedUsageFlags> allowedUsage) const noexcept
{
    auto err = m_ErrorHandler->ValidateDecapsulateKey(IsInitialized(), input, kdf, kekAlgId);
    if (!err)
    {
        return err;
    }

    AllowedUsageFlags usage = kAllowKdfMaterialAnyUsage;
    if (allowedUsage)
    {
        usage = *allowedUsage;
    }

    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorId;
    std::uint64_t keyVersion;
    std::size_t keySize;

    auto kdfId = static_cast<KeyDerivationFunctionCtxImpl*>(&kdf)->GetConnectionID();

    auto res = m_handler->decapsulateKey(input,
                                         kdfId,
                                         kekAlgId,
                                         keyingDataAlgId,
                                         usage,
                                         keyId,
                                         keyGeneratorId,
                                         keyVersion,
                                         keySize);
    if (!res)
    {
        CLOG_ERROR("decapsulateKey failed");
        return core::Result<SymmetricKey::Uptrc>::FromError(res.Error());
    }

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
    if (!conn)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto pKey = std::make_unique<KeyImpl>(keyingDataAlgId,
                                          usage,
                                          m_Provider,
                                          "SymmetricKey",
                                          std::move(conn));

    CryptoObjectUid couid;
    couid.mGeneratorUid = keyGeneratorId;
    couid.mVersionStamp = keyVersion;

    pKey->setCOIdentifier({CryptoObjectType::kSymmetricKey, couid, keyId});
    pKey->setActualKeySize(keySize);

    SymmetricKey::Uptrc key(std::move(pKey));

    return key;
}

core::Result<void> KeyDecapsulatorPrivateCtxImpl::SetKey(const PrivateKey& key) noexcept
{
    DEF_FUN_LOG

    auto err = m_ErrorHandler->ValidateSetKey(key);
    if (!err)
    {
        return err;
    }

    ipc::ReqID aReqID{ipc::ReqID::KeyDecapsulateSetKey};

    auto setKeyRes = m_handler->setKey(aReqID, key.GetObjectId().mHandleId);
    auto keyAvailable = setKeyRes.HasValue();
    if (!keyAvailable)
    {
        LOG_ERROR("SetKeyFailed: ", setKeyRes.Error().Message());
        return setKeyRes;
    }

    m_ExtensionService->getServiceData().setKeyAvailable(keyAvailable);
    m_ExtensionService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    LOG_INFO("IsKeyAvailable = ", keyAvailable);

    return {};
}

core::Result<void> KeyDecapsulatorPrivateCtxImpl::Reset() noexcept
{
    return {};
}

std::size_t KeyDecapsulatorPrivateCtxImpl::GetKekEntropy() const noexcept
{
    return 0U;
}

std::size_t KeyDecapsulatorPrivateCtxImpl::GetEncapsulatedSize() const noexcept
{
    return api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE;
}

CryptoProvider& KeyDecapsulatorPrivateCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
