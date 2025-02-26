/*
 * KeyAgreementPrivateCtxImpl.cpp
 *
 *  Created on: Jun 21, 2019
 *      Author: silvi
 */

#include "KeyAgreementPrivateCtxImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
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
KeyAgreementPrivateCtxImpl::KeyAgreementPrivateCtxImpl(AlgId iAlgId,
                                                       CryptoProvider* cryptoProvider,
                                                       ipc::Connection::Uptr&& conn) noexcept:
    KeyAgreementPrivateCtx(),
    m_AlgId(iAlgId),
    m_ExtensionService(std::make_unique<ExtensionServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<KeyAgreementPrivateCtxHandler>((std::move(conn)))),
    m_ErrorHandler(std::make_unique<ErrorHandlerKeyAgreementPrivateCtx>(iAlgId)),
    m_Provider{cryptoProvider}
{
}

//----------Inherited member functions
bool KeyAgreementPrivateCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService->getServiceData().isKeyAvailable();
}

ExtensionService::Uptr KeyAgreementPrivateCtxImpl::GetExtensionService() const noexcept
{
    ExtensionService::Uptr aService{std::make_unique<ExtensionServiceImpl>(*m_ExtensionService)};
    return aService;
}

CryptoPrimitiveId::Uptr KeyAgreementPrivateCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

core::Result<SecretSeed::Uptrc> KeyAgreementPrivateCtxImpl::AgreeSeed(
    const PublicKey& otherSideKey,
    ara::core::Optional<AllowedUsageFlags> allowedUsage) const noexcept
{
    auto err = m_ErrorHandler->ValidateAgreeSeed(IsInitialized(), otherSideKey);

    if (!err)
    {
        return err;
    }

    auto seedAllowedUsage = (allowedUsage) ? *allowedUsage : kAllowKdfMaterialAnyUsage;

    std::uint32_t seedId;
    auto res = m_handler->AgreeSeed(m_AlgId,
                                    otherSideKey.GetObjectId().mHandleId,
                                    seedAllowedUsage,
                                    seedId);
    if (!res)
    {
        CLOG_ERROR("kRuntimeFault: backend interaction failed");
        return core::Result<SecretSeed::Uptrc>::FromError(res.Error());
    }

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto seed =
        std::make_unique<SecretSeedImpl>(m_AlgId, seedAllowedUsage, m_Provider, std::move(conn));

    seed->setCOIdentifier({
        CryptoObjectType::kSecretSeed,
        otherSideKey.GetObjectId().mCouid,
        seedId,
    });

    return SecretSeed::Uptrc(std::move(seed));
}

core::Result<SymmetricKey::Uptrc>
KeyAgreementPrivateCtxImpl::AgreeKey(const PublicKey& otherSideKey,
                                     core::Optional<KeyDerivationFunctionCtx*> kdf,
                                     CryptoAlgId targetAlgId,
                                     AllowedUsageFlags allowedUsage,
                                     core::Optional<ReadOnlyMemRegion> salt,
                                     core::Optional<ReadOnlyMemRegion> ctxLabel) const noexcept
{
    static_cast<void>(ctxLabel); // static_cast added to avoid SCA warnings (unused_parameter)

    auto err = m_ErrorHandler->ValidateAgreeKey(IsInitialized(), otherSideKey);
    if (!err)
    {
        return err;
    }

    std::uint32_t keyId;
    ara::crypto::Guid generator;
    std::uint64_t version;

    ReadOnlyMemRegion actualSalt{};
    if (salt)
    {
        actualSalt = *salt;
    }

    core::Result<void> res;
    if (kdf.has_value())
    {
        // clang-format off
        // RULECHECKER_comment(2, 4, check_polymorphic_downcast, "Required because the IDs from GetConnectionID() and GetPrimitiveId() can only be obtained through a KeyDerivationFunctionCtxImpl.", true)
        // clang-format on
        auto kdfId = static_cast<KeyDerivationFunctionCtxImpl*>(*kdf)->GetConnectionID();
        auto kdfPrimitiveId = static_cast<KeyDerivationFunctionCtxImpl*>(*kdf)
                                  ->GetCryptoPrimitiveId()
                                  ->GetPrimitiveId();

        res = m_handler->AgreeKeyWithKdf(m_AlgId,
                                         targetAlgId,
                                         kdfPrimitiveId,
                                         allowedUsage,
                                         actualSalt,
                                         otherSideKey.GetObjectId().mHandleId,
                                         kdfId,
                                         keyId,
                                         generator,
                                         version);
    }
    else
    {
        res = m_handler->AgreeKey(m_AlgId,
                                  targetAlgId,
                                  allowedUsage,
                                  actualSalt,
                                  otherSideKey.GetObjectId().mHandleId,
                                  keyId,
                                  generator,
                                  version);
    }
    if (!res)
    {
        CLOG_ERROR("kRuntimeFault: backend interaction failed");
        return core::Result<SymmetricKey::Uptrc>::FromError(res.Error());
    }

    CryptoObjectUid couid;
    couid.mGeneratorUid = generator;
    couid.mVersionStamp = version;

    CryptoObject::COIdentifier coid{CryptoObjectType::kSymmetricKey, couid, keyId};

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
    if (!conn)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto key = std::make_unique<KeyImpl>(targetAlgId,
                                         allowedUsage,
                                         m_Provider,
                                         "SymmetricKey",
                                         std::move(conn));

    key->setCOIdentifier(coid);
    key->setActualKeySize(KeySizeFromAlgId(targetAlgId));

    return SymmetricKey::Uptrc(std::move(key));
}

core::Result<void> KeyAgreementPrivateCtxImpl::SetKey(const PrivateKey& key) noexcept
{
    auto err = m_ErrorHandler->ValidateSetKey(key);
    if (!err)
    {
        return err;
    }

    auto setKeyRes = m_handler->setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        return setKeyRes;
    }

    m_ExtensionService->getServiceData().setKeyAvailable(true);
    m_ExtensionService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<void> KeyAgreementPrivateCtxImpl::Reset() noexcept
{
    m_ExtensionService->getServiceData().setKeyAvailable(false);
    return {};
}

CryptoProvider& KeyAgreementPrivateCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
