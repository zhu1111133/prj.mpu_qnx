/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "KeyDecapsulatorPrivateCtxImpl.hpp"
#include "IpcConnectionHelper.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "SymmetricKeyImpl.hpp"
#include "ObjectAllocator.hpp"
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
    m_ExtensionService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId, m_ExtensionService},
    m_Provider{cryptoProvider}
{
}

//----------Inherited member functions
CryptoPrimitiveId::Uptr KeyDecapsulatorPrivateCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

bool KeyDecapsulatorPrivateCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService.getServiceData().isKeyAvailable();
}

ExtensionService::Uptr KeyDecapsulatorPrivateCtxImpl::GetExtensionService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<ExtensionServiceImpl>(m_AlgId);
    service->getServiceData().setKeyAvailable(m_ExtensionService.IsKeyAvailable());
    service->getServiceData().setActualKeyCOUID(m_ExtensionService.GetActualKeyCOUID());

    return service;
}

core::Result<SecretSeed::Uptrc> KeyDecapsulatorPrivateCtxImpl::DecapsulateSeed(
    ReadOnlyMemRegion input,
    core::Optional<AllowedUsageFlags> allowedUsage) const noexcept
{
    static_cast<void>(allowedUsage); // static_cast added to avoid SCA warnings (unused_parameter)

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateDecapsulateSeed(input);
    if (!err)
    {
        return err;
    }

    std::size_t aSecretSeedSz{0U};
    CryptoObject ::COIdentifier coid{};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.decapsulateSeed(input, aSecretSeedSz, coid);
    if (!res)
    {
        LOG_ERROR << "decapsulateSeed failed";
        return core::Result<SecretSeed::Uptrc>::FromError(res.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto pSecretSeed =
        std::make_unique<SecretSeedImpl>(m_AlgId,
                                         m_ExtensionService.getServiceData().getAllowedFlags(),
                                         m_Provider,
                                         std::move(conn).Value());

    pSecretSeed->setActualKeySize(aSecretSeedSz);

    coid.mCOType = CryptoObjectType::kSecretSeed;
    pSecretSeed->setCOIdentifier(coid);

    return SecretSeed::Uptrc(std::move(pSecretSeed));
}

// RULECHECKER_comment(1, 6, check_max_parameters, "Inherited from autosar interface", true);
core::Result<SymmetricKey::Uptrc> KeyDecapsulatorPrivateCtxImpl::DecapsulateKey(
    ReadOnlyMemRegion input,
    CryptoAlgId keyingDataAlgId,
    KeyDerivationFunctionCtx& kdf,
    CryptoAlgId kekAlgId,
    core::Optional<AllowedUsageFlags> allowedUsage) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateDecapsulateKey(input, kdf, kekAlgId);
    if (!err)
    {
        return err;
    }

    AllowedUsageFlags usage{kAllowKdfMaterialAnyUsage};
    if (allowedUsage)
    {
        usage = *allowedUsage;
    }

    CryptoObject::COIdentifier coid{};
    std::size_t keySize{};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto kdfId = static_cast<KeyDerivationFunctionCtxImpl*>(&kdf)->GetConnectionID();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res =
        m_handler.decapsulateKey(input, kdfId, kekAlgId, keyingDataAlgId, usage, coid, keySize);
    if (!res)
    {
        LOG_ERROR << "decapsulateKey failed";
        return core::Result<SymmetricKey::Uptrc>::FromError(res.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto pKey =
        std::make_unique<SymmetricKeyImpl>(keyingDataAlgId, usage, std::move(conn).Value());

    coid.mCOType = CryptoObjectType::kSymmetricKey;

    pKey->setCOIdentifier(coid);
    pKey->setActualKeySize(keySize);

    SymmetricKey::Uptrc key{std::move(pKey)};

    return key;
}

core::Result<void> KeyDecapsulatorPrivateCtxImpl::SetKey(const PrivateKey& key) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateSetKey(key);
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setKeyRes = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKeyFailed: %s", setKeyRes.Error().Message().data();
        return setKeyRes;
    }

    m_ExtensionService.getServiceData().setKeyAvailable(true);
    m_ExtensionService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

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

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* KeyDecapsulatorPrivateCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void KeyDecapsulatorPrivateCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
