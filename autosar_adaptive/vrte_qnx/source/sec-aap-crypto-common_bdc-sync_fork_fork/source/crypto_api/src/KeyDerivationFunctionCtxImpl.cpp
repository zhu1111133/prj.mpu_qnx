/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "KeyDerivationFunctionCtxImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ExtensionServiceImpl.hpp"
#include "IpcConnectionHelper.hpp"
#include "SymmetricKeyImpl.hpp"
#include "ObjectAllocator.hpp"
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
    m_AlgId{iAlgId},
    m_targetAlgId{kAlgIdUndefined},
    m_allowedUsage{kAllowKdfMaterialAnyUsage},
    m_sourceKMAllowedUsage{kAllowKdfMaterialAnyUsage},
    m_ExtensionService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId, m_allowedUsage},
    m_Provider{cryptoProvider}
{
}

bool KeyDerivationFunctionCtxImpl::IsInitialized() const noexcept
{
    return m_IsInitialized;
}

CryptoPrimitiveId::Uptr KeyDerivationFunctionCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

core::Result<void> KeyDerivationFunctionCtxImpl::AddSalt(ReadOnlyMemRegion salt) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateSalt(salt.size());

    if (!err)
    {
        return err;
    }

    m_SaltSize = salt.size();
    return m_handler.addSalt(salt);
}

core::Result<void> KeyDerivationFunctionCtxImpl::AddSecretSalt(const SecretSeed& salt) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateSalt(salt.GetPayloadSize());

    if (!err)
    {
        return err;
    }

    m_SaltSize = salt.GetPayloadSize();
    return m_handler.addSecretSalt(salt.GetObjectId().mHandleId);
}

std::uint32_t KeyDerivationFunctionCtxImpl::ConfigIterations(std::uint32_t iterations) noexcept
{
    m_Iterations = iterations;

    static_cast<void>(m_handler.configIterations(iterations));

    return m_Iterations;
}

core::Result<SymmetricKey::Uptrc>
KeyDerivationFunctionCtxImpl::DeriveKey(bool isSession, bool isExportable) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err =
        m_ErrorHandler.ValidateDeriveKey<SymmetricKey>(m_IsInitialized, m_SaltSize, m_Iterations);
    if (!err)
    {
        return err;
    }

    CryptoObject::COIdentifier coid{};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = derive(coid, isSession, isExportable);
    if (!result)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(result.Error());
    }

    coid.mCOType = CryptoObjectType::kSymmetricKey;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto key =
        std::make_unique<SymmetricKeyImpl>(m_targetAlgId, m_allowedUsage, std::move(conn).Value());

    key->setCOIdentifier(coid);
    key->setActualKeySize(KeySizeFromAlgId(m_targetAlgId));
    key->setSession(isSession);
    key->setExportable(isExportable);

    return core::Result<SymmetricKey::Uptrc>::FromValue(std::move(key));
}

core::Result<SecretSeed::Uptrc>
KeyDerivationFunctionCtxImpl::DeriveSeed(bool isSession, bool isExportable) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err =
        m_ErrorHandler.ValidateDeriveKey<SecretSeed>(m_IsInitialized, m_SaltSize, m_Iterations);
    if (!err)
    {
        return err;
    }

    CryptoObject::COIdentifier coid{};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = derive(coid, isSession, isExportable);
    if (!result)
    {
        LOG_ERROR << "Seed Derivation failed";
        return core::Result<SecretSeed::Uptrc>::FromError(result.Error());
    }

    coid.mCOType = CryptoObjectType::kSecretSeed;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto seed = std::make_unique<SecretSeedImpl>(m_targetAlgId,
                                                 m_allowedUsage,
                                                 m_Provider,
                                                 std::move(conn).Value());

    seed->setCOIdentifier(coid);
    seed->setActualKeySize(SeedSizeFromAlgId(m_targetAlgId));
    seed->setSession(isSession);
    seed->setExportable(isExportable);

    return core::Result<SecretSeed::Uptrc>::FromValue(std::move(seed));
}

ExtensionService::Uptr KeyDerivationFunctionCtxImpl::GetExtensionService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<ExtensionServiceImpl>(m_AlgId);
    return service;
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

// RULECHECKER_comment(1, 4, check_max_parameters, "Inherited from autosar interface", true);
core::Result<void> KeyDerivationFunctionCtxImpl::Init(ReadOnlyMemRegion targetKeyId,
                                                      AlgId targetAlgId,
                                                      AllowedUsageFlags allowedUsage,
                                                      ReadOnlyMemRegion ctxLabel) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateInit(allowedUsage, m_sourceKMAllowedUsage, targetAlgId);

    if (!err)
    {
        return err;
    }

    m_targetKeyId = targetKeyId;
    m_targetAlgId = targetAlgId;
    m_allowedUsage = allowedUsage;
    m_ctxLabel = ctxLabel;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.init(targetAlgId, KeySizeFromAlgId(m_targetAlgId), allowedUsage, ctxLabel);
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateSourceKeyMaterial(sourceKM);

    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.setSourceKeyMaterial(sourceKM.GetObjectId().mHandleId);
    if (!res)
    {
        return res;
    }

    m_sourceKMAllowedUsage = sourceKM.GetAllowedUsage();
    m_IsSourceKeyMaterialSet = true;
    m_ExtensionService.getServiceData().setKeyAvailable(true);

    return {};
}

CryptoProvider& KeyDerivationFunctionCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

std::uint64_t KeyDerivationFunctionCtxImpl::GetConnectionID() const noexcept
{
    return m_handler.ConnectionID();
}

core::Result<void> KeyDerivationFunctionCtxImpl::derive(CryptoObject::COIdentifier& coid,
                                                        bool isSession,
                                                        bool isExportable) const
{
    return m_handler.derive(coid, isSession, isExportable);
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* KeyDerivationFunctionCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void KeyDerivationFunctionCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
