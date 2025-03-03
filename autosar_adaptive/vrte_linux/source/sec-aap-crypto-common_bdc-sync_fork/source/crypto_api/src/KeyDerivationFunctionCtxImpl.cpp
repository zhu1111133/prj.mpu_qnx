/*
 * KeyDerivationFunctionCtxImpl.cpp
 *
 *  Created on: Jun 10, 2019
 *      Author: silvi
 */

#include "KeyDerivationFunctionCtxImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ExtensionServiceImpl.hpp"
#include "IpcConnectionHelper.hpp"
#include "KeyImpl.hpp"
#include "SecretSeedImpl.hpp"
#include "ara/core/result.h"
#include "cryobj/secret_seed.h"
#include "cryobj/symmetric_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
KeyDerivationFunctionCtxImpl::KeyDerivationFunctionCtxImpl(AlgId iAlgId,
                                                           CryptoProvider* cryptoProvider,
                                                           ipc::Connection::Uptr&& conn) noexcept:
    KeyDerivationFunctionCtx(),
    m_IsInitialized{false},
    m_AlgId{iAlgId},
    m_Iterations(0),
    m_SaltSize(0),
    m_IsSourceKeyMaterialSet(false),
    m_targetAlgId{kAlgIdUndefined},
    m_allowedUsage{kAllowKdfMaterialAnyUsage},
    m_sourceKMAllowedUsage{kAllowKdfMaterialAnyUsage},
    m_ExtensionService{std::make_unique<ExtensionServiceImpl>(iAlgId)},
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<KeyDerivationFunctionCtxHandler>((std::move(conn)))),
    m_ErrorHandler(std::make_unique<ErrorHandlerKeyDerivationFunctionCtx>(iAlgId, m_allowedUsage)),
    m_Provider{cryptoProvider}
{
}

bool KeyDerivationFunctionCtxImpl::IsInitialized() const noexcept
{
    return m_IsInitialized;
}

CryptoPrimitiveId::Uptr KeyDerivationFunctionCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

core::Result<void> KeyDerivationFunctionCtxImpl::AddSalt(ReadOnlyMemRegion salt) noexcept
{
    auto err = m_ErrorHandler->ValidateSalt(salt.size());

    if (!err)
    {
        return err;
    }

    m_SaltSize = salt.size();
    return m_handler->addSalt(salt);
}

core::Result<void> KeyDerivationFunctionCtxImpl::AddSecretSalt(const SecretSeed& salt) noexcept
{
    auto err = m_ErrorHandler->ValidateSalt(salt.GetPayloadSize());

    if (!err)
    {
        return err;
    }

    m_SaltSize = salt.GetPayloadSize();
    return m_handler->addSecretSalt(salt.GetObjectId().mHandleId);
}

std::uint32_t KeyDerivationFunctionCtxImpl::ConfigIterations(std::uint32_t iterations) noexcept
{
    m_Iterations = iterations;

    static_cast<void>(m_handler->configIterations(iterations));

    return m_Iterations;
}

core::Result<SymmetricKey::Uptrc>
KeyDerivationFunctionCtxImpl::DeriveKey(bool isSession, bool isExportable) const noexcept
{
    static_cast<void>(isSession);    // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(isExportable); // static_cast added to avoid SCA warnings (unused_parameter)

    auto err =
        m_ErrorHandler->ValidateDeriveKey<SymmetricKey>(m_IsInitialized, m_SaltSize, m_Iterations);
    if (!err)
    {
        return err;
    }

    std::uint32_t keyId;
    ara::crypto::Guid generator;
    std::uint64_t version;
    auto result = derive(keyId, generator, version);
    if (!result)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(result.Error());
    }

    // TODO mVersionStamp should come from Crypto Service
    CryptoObjectUid couid;
    couid.mGeneratorUid = generator;
    couid.mVersionStamp = version;

    CryptoObject::COIdentifier coid{CryptoObjectType::kSymmetricKey, couid, keyId};

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
    if (!conn)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto key = std::make_unique<KeyImpl>(m_targetAlgId,
                                         m_allowedUsage,
                                         m_Provider,
                                         "SymmetricKey",
                                         std::move(conn));

    key->setCOIdentifier(coid);
    key->setActualKeySize(KeySizeFromAlgId(m_targetAlgId));

    return core::Result<SymmetricKey::Uptrc>::FromValue(std::move(key));
}

core::Result<SecretSeed::Uptrc>
KeyDerivationFunctionCtxImpl::DeriveSeed(bool isSession, bool isExportable) const noexcept
{
    static_cast<void>(isSession);    // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(isExportable); // static_cast added to avoid SCA warnings (unused_parameter)

    auto err =
        m_ErrorHandler->ValidateDeriveKey<SecretSeed>(m_IsInitialized, m_SaltSize, m_Iterations);
    if (!err)
    {
        return err;
    }

    std::uint32_t keyId;
    ara::crypto::Guid generator;
    std::uint64_t version;
    auto result = derive(keyId, generator, version);
    if (!result)
    {
        CLOG_ERROR("Seed Derivation failed");
        return core::Result<SecretSeed::Uptrc>::FromError(result.Error());
    }

    CryptoObjectUid couid;
    couid.mGeneratorUid = generator;
    couid.mVersionStamp = version;

    CryptoObject::COIdentifier coid{CryptoObjectType::kSecretSeed, couid, keyId};

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto seed = std::make_unique<SecretSeedImpl>(m_targetAlgId,
                                                 m_allowedUsage,
                                                 m_Provider,
                                                 std::move(conn));

    seed->setCOIdentifier(coid);
    seed->setActualKeySize(SeedSizeFromAlgId(m_targetAlgId));

    return core::Result<SecretSeed::Uptrc>::FromValue(std::move(seed));
}

ExtensionService::Uptr KeyDerivationFunctionCtxImpl::GetExtensionService() const noexcept
{
    ExtensionService::Uptr aService{std::make_unique<ExtensionServiceImpl>(*m_ExtensionService)};
    return aService;
}

std::size_t KeyDerivationFunctionCtxImpl::GetKeyIdSize() const noexcept
{
    return m_targetKeyId.size();
}

CryptoContext::AlgId KeyDerivationFunctionCtxImpl::GetTargetAlgId() const noexcept
{
    return m_targetAlgId;
}

AllowedUsageFlags KeyDerivationFunctionCtxImpl::GetTargetAllowedUsage() const noexcept
{
    if (IsInitialized())
    {
        return m_allowedUsage;
    }
    return m_sourceKMAllowedUsage;
}

std::size_t KeyDerivationFunctionCtxImpl::GetTargetKeyBitLength() const noexcept
{
    return 0U; // TODO(aburdulescu): what should this return?
}

core::Result<void> KeyDerivationFunctionCtxImpl::Init(ReadOnlyMemRegion targetKeyId,
                                                      AlgId targetAlgId,
                                                      AllowedUsageFlags allowedUsage,
                                                      ReadOnlyMemRegion ctxLabel) noexcept
{
    auto err = m_ErrorHandler->ValidateInit(allowedUsage,
                                            m_sourceKMAllowedUsage,
                                            m_IsSourceKeyMaterialSet,
                                            targetAlgId);

    if (!err)
    {
        return err;
    }

    m_targetKeyId = targetKeyId;
    m_targetAlgId = targetAlgId;
    m_allowedUsage = allowedUsage;
    m_ctxLabel = ctxLabel;

    auto res = m_handler->init(m_AlgId, KeySizeFromAlgId(m_targetAlgId));
    if (!res)
    {
        return res;
    }

    m_IsInitialized = true;

    return {};
}

core::Result<void> KeyDerivationFunctionCtxImpl::Reset() noexcept
{
    m_IsInitialized = false;

    m_Iterations = 0U;

    m_targetKeyId = ReadOnlyMemRegion{};
    m_targetAlgId = kAlgIdUndefined;
    m_allowedUsage = kAllowKdfMaterialAnyUsage;
    m_ctxLabel = ReadOnlyMemRegion{};

    m_sourceKMAllowedUsage = kAllowKdfMaterialAnyUsage;

    return {};
}

core::Result<void>
KeyDerivationFunctionCtxImpl::SetSourceKeyMaterial(const RestrictedUseObject& sourceKM) noexcept
{
    auto err = m_ErrorHandler->ValidateSourceKeyMaterial(sourceKM);

    if (!err)
    {
        return err;
    }

    auto res = m_handler->setSourceKeyMaterial(sourceKM.GetObjectId().mHandleId);
    if (!res)
    {
        return res;
    }

    m_sourceKMAllowedUsage = sourceKM.GetAllowedUsage();
    m_IsSourceKeyMaterialSet = true;

    return {};
}

CryptoProvider& KeyDerivationFunctionCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

std::uint64_t KeyDerivationFunctionCtxImpl::GetConnectionID() const noexcept
{
    return m_handler->ConnectionID();
}

core::Result<void> KeyDerivationFunctionCtxImpl::derive(std::uint32_t& keyId,
                                                        ara::crypto::Guid& generator,
                                                        std::uint64_t& version) const
{
    return m_handler->derive(keyId, generator, version);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
