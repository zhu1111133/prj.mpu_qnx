/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "KeyAgreementPrivateCtxImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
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
KeyAgreementPrivateCtxImpl::KeyAgreementPrivateCtxImpl(AlgId iAlgId,
                                                       CryptoProvider* cryptoProvider,
                                                       ipc::Connection::Uptr&& conn) noexcept:
    KeyAgreementPrivateCtx(),
    m_AlgId(iAlgId),
    m_ExtensionService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId},
    m_Provider{cryptoProvider}
{
}

//----------Inherited member functions
bool KeyAgreementPrivateCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService.getServiceData().isKeyAvailable();
}

ExtensionService::Uptr KeyAgreementPrivateCtxImpl::GetExtensionService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<ExtensionServiceImpl>(m_AlgId);
    service->getServiceData().setKeyAvailable(m_ExtensionService.IsKeyAvailable());
    service->getServiceData().setActualKeyCOUID(m_ExtensionService.GetActualKeyCOUID());

    return service;
}

CryptoPrimitiveId::Uptr KeyAgreementPrivateCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

core::Result<SecretSeed::Uptrc> KeyAgreementPrivateCtxImpl::AgreeSeed(
    const PublicKey& otherSideKey,
    ara::core::Optional<AllowedUsageFlags> allowedUsage) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateAgreeSeed(IsInitialized(), otherSideKey);

    if (!err)
    {
        return err;
    }

    AllowedUsageFlags seedAllowedUsage{(allowedUsage) ? *allowedUsage : kAllowKdfMaterialAnyUsage};

    std::uint32_t seedId{0U};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.AgreeSeed(m_AlgId,
                                   otherSideKey.GetObjectId().mHandleId,
                                   seedAllowedUsage,
                                   seedId);
    if (!res)
    {
        LOG_ERROR << "kRuntimeFault: backend interaction failed";
        return core::Result<SecretSeed::Uptrc>::FromError(res.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto seed = std::make_unique<SecretSeedImpl>(m_AlgId,
                                                 seedAllowedUsage,
                                                 m_Provider,
                                                 std::move(conn).Value());

    seed->setCOIdentifier({
        CryptoObjectType::kSecretSeed,
        otherSideKey.GetObjectId().mCouid,
        seedId,
    });

    return SecretSeed::Uptrc(std::move(seed));
}

// RULECHECKER_comment(2, 7, check_max_parameters, "Inherited from autosar interface", true);
core::Result<SymmetricKey::Uptrc>
KeyAgreementPrivateCtxImpl::AgreeKey(const PublicKey& otherSideKey,
                                     core::Optional<KeyDerivationFunctionCtx*> kdf,
                                     CryptoAlgId targetAlgId,
                                     AllowedUsageFlags allowedUsage,
                                     core::Optional<ReadOnlyMemRegion> salt,
                                     core::Optional<ReadOnlyMemRegion> ctxLabel) const noexcept
{
    static_cast<void>(ctxLabel); // static_cast added to avoid SCA warnings (unused_parameter)

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateAgreeKey(IsInitialized(), otherSideKey);
    if (!err)
    {
        return err;
    }

    CryptoObject::COIdentifier coid{};

    ReadOnlyMemRegion actualSalt{};
    if (salt)
    {
        actualSalt = *salt;
    }

    core::Result<void> res{};
    if (kdf.has_value())
    {
        // clang-format off
        // RULECHECKER_comment(3, 5, check_polymorphic_downcast, "Required because the IDs from GetConnectionID() and GetPrimitiveId() can only be obtained through a KeyDerivationFunctionCtxImpl.", true)
        // clang-format on
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto kdfId = static_cast<KeyDerivationFunctionCtxImpl*>(*kdf)->GetConnectionID();
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto kdfPrimitiveId = static_cast<KeyDerivationFunctionCtxImpl*>(*kdf)
                                  ->GetCryptoPrimitiveId()
                                  ->GetPrimitiveId();

        res = m_handler.AgreeKeyWithKdf(targetAlgId,
                                        kdfPrimitiveId,
                                        allowedUsage,
                                        actualSalt,
                                        otherSideKey.GetObjectId().mHandleId,
                                        kdfId,
                                        coid);
    }
    else
    {
        res = m_handler.AgreeKey(targetAlgId,
                                 allowedUsage,
                                 actualSalt,
                                 otherSideKey.GetObjectId().mHandleId,
                                 coid);
    }
    if (!res)
    {
        LOG_ERROR << "kRuntimeFault: backend interaction failed";
        return core::Result<SymmetricKey::Uptrc>::FromError(res.Error());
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
        std::make_unique<SymmetricKeyImpl>(targetAlgId, allowedUsage, std::move(conn).Value());

    key->setCOIdentifier(coid);
    key->setActualKeySize(KeySizeFromAlgId(targetAlgId));

    return SymmetricKey::Uptrc(std::move(key));
}

core::Result<void> KeyAgreementPrivateCtxImpl::SetKey(const PrivateKey& key) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateSetKey(key);
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setKeyRes = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
        return setKeyRes;
    }

    m_ExtensionService.getServiceData().setKeyAvailable(true);
    m_ExtensionService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<void> KeyAgreementPrivateCtxImpl::Reset() noexcept
{
    m_ExtensionService.getServiceData().setKeyAvailable(false);
    return {};
}

CryptoProvider& KeyAgreementPrivateCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* KeyAgreementPrivateCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void KeyAgreementPrivateCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
