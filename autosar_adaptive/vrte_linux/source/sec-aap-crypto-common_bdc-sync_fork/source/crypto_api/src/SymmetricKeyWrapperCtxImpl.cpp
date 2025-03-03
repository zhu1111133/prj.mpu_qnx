/*
 * SymmetricKeyWrapperCtxImpl.cpp
 *
 *  Created on: Jun 11, 2019
 *      Author: silvi
 */

#include "SymmetricKeyWrapperCtxImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "IpcConnectionHelper.hpp"
#include "KeyImpl.hpp"
#include "SecretSeedImpl.hpp"
#include "cryobj/restricted_use_object.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
SymmetricKeyWrapperCtxImpl::SymmetricKeyWrapperCtxImpl(AlgId iAlgId,
                                                       CryptoProvider* cryptoProvider,
                                                       ipc::Connection::Uptr&& conn) noexcept:
    SymmetricKeyWrapperCtx(),
    m_DirectTransform{CryptoTransform::kEncrypt},
    m_ExtensionService(std::make_unique<ExtensionServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<SymmetricKeyWrapperCtxHandler>((std::move(conn)))),
    m_ErrorHandler{
        std::make_unique<ErrorHandlerSymmetricKeyWrapperCtx>(iAlgId, *m_ExtensionService)},
    m_Provider{cryptoProvider}
{
    m_ExtensionService->getServiceData().setMinKeyBitLength(128U);
    m_ExtensionService->getServiceData().setMaxKeyBitLength(256U);
}

//----------Inherited member functions
bool SymmetricKeyWrapperCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService->getServiceData().isKeyAvailable();
}

ExtensionService::Uptr SymmetricKeyWrapperCtxImpl::GetExtensionService() const noexcept
{
    ExtensionService::Uptr aService{std::make_unique<ExtensionServiceImpl>(*m_ExtensionService)};
    return aService;
}

CryptoPrimitiveId::Uptr SymmetricKeyWrapperCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

std::size_t SymmetricKeyWrapperCtxImpl::GetTargetKeyGranularity() const noexcept
{
    return 0U;
}

std::size_t SymmetricKeyWrapperCtxImpl::GetMaxTargetKeyLength() const noexcept
{
    return 0U;
}

std::size_t
SymmetricKeyWrapperCtxImpl::CalculateWrappedKeySize(std::size_t keyLength) const noexcept
{
    // Length is in bits hence convert to bytes
    auto keyLengthBytes = keyLength / 8U;

    if (keyLengthBytes % api::utils::AES_KEYWRAP_BLOCK_SIZE != 0U)
    {
        // align keyLength to AES_KEYWRAP block size
        keyLengthBytes += api::utils::AES_KEYWRAP_BLOCK_SIZE -
                          keyLengthBytes % static_cast<size_t>(api::utils::AES_KEYWRAP_BLOCK_SIZE);
    }

    // AES-KeyWrap always appends 8-Byte IV
    return keyLengthBytes + api::utils::AES_KEYWRAP_BLOCK_SIZE;
}

core::Result<core::Vector<core::Byte>>
SymmetricKeyWrapperCtxImpl::WrapKeyMaterial(const RestrictedUseObject& key) const noexcept
{
    auto err = m_ErrorHandler->ValidateWrapKeyMaterial(key);
    if (!err)
    {
        return err;
    }
    return m_handler->wrap(ipc::ReqID::KeyWrapAes, key.GetObjectId().mHandleId);
}

core::Result<SecretSeed::Uptrc>
SymmetricKeyWrapperCtxImpl::UnwrapSeed(ReadOnlyMemRegion wrappedSeed,
                                       AlgId targetAlgId,
                                       SecretSeed::Usage allowedUsage) const noexcept
{
    std::uint32_t outSeedId;
    Guid outGeneratorSeedId;
    std::size_t outSeedSize;
    std::uint64_t outVersion;

    auto err = m_ErrorHandler->ValidateUnwrapSeed(wrappedSeed, targetAlgId, allowedUsage);
    if (!err)
    {
        return err;
    }

    auto unwrapErr = m_handler->unwrap(ipc::ReqID::KeyUnwrapAesSeed,
                                       wrappedSeed,
                                       targetAlgId,
                                       allowedUsage,
                                       outSeedId,
                                       outGeneratorSeedId,
                                       outSeedSize,
                                       outVersion);
    if (!unwrapErr)
    {
        CLOG_ERROR("unwrap failed");
        return ara::core::Result<SecretSeed::Uptrc>::FromError(unwrapErr.Error());
    }

    CLOG_INFO("outSeedSize = %lu", outSeedSize);

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto seed =
        std::make_unique<SecretSeedImpl>(targetAlgId, allowedUsage, m_Provider, std::move(conn));

    CryptoObjectUid couid;
    couid.mGeneratorUid = outGeneratorSeedId;
    couid.mVersionStamp = outVersion;

    seed->setCOIdentifier({CryptoObjectType::kSecretSeed, couid, outSeedId});
    seed->setActualKeySize(outSeedSize);

    return core::Result<SecretSeed::Uptrc>::FromValue(std::move(seed));
}

core::Result<RestrictedUseObject::Uptrc>
SymmetricKeyWrapperCtxImpl::UnwrapKey(ReadOnlyMemRegion wrappedKey,
                                      AlgId algId,
                                      AllowedUsageFlags allowedUsage) const noexcept
{
    // TODO: How to determine which key type is expected.
    // For now we check the input AlgId although the comment from API is refering to
    // Symmetric Algo, but I assume is wrong: SymmetricKeyWrapperCtx::UnwrapKey()
    ///// @param[in] algId  an identifier of the target symmetric crypto algorithm

    auto err = m_ErrorHandler->ValidateUnwrapKey(wrappedKey, algId, allowedUsage);
    if (!err)
    {
        return err;
    }

    std::uint32_t keyId1;
    std::uint32_t keyId2;
    CryptoObjectUid generatorGuid;
    std::size_t keySize1;
    std::size_t keySize2;

    if ((CryptoObjectTypeFromKeyAlgId(algId) == CryptoObjectType::kSymmetricKey) ||
        (CryptoObjectTypeFromCtxAlgId(algId) == CryptoObjectType::kSymmetricKey))
    {
        auto err = m_handler->unwrap(ipc::ReqID::KeyUnwrapAes,
                                     wrappedKey,
                                     algId,
                                     allowedUsage,
                                     keyId1,
                                     generatorGuid.mGeneratorUid,
                                     keySize1,
                                     generatorGuid.mVersionStamp);

        if (!err)
        {
            CLOG_ERROR("unwrap failed");
            return core::Result<RestrictedUseObject::Uptrc>::FromError(err.Error());
        }

        CLOG_INFO("UnwrapKey Symmetric key size = %zu", keySize1);

        auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
        if (!conn)
        {
            return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
        }

        auto key = std::make_unique<KeyImpl>(algId,
                                             allowedUsage,
                                             m_Provider,
                                             "SymmetricKey",
                                             std::move(conn));

        key->setCOIdentifier({CryptoObjectType::kSymmetricKey, generatorGuid, keyId1});
        key->setActualKeySize(keySize1);

        return RestrictedUseObject::Uptrc(
            static_cast<std::unique_ptr<SymmetricKey>>(std::move(key)));
    }

    if ((CryptoObjectTypeFromKeyAlgId(algId) == CryptoObjectType::kPrivateKey) ||
        (CryptoObjectTypeFromCtxAlgId(algId) == CryptoObjectType::kPrivateKey))
    {
        auto err = m_handler->unwrap(ipc::ReqID::KeyUnwrapAes,
                                     wrappedKey,
                                     algId,
                                     allowedUsage,
                                     keyId1,
                                     keyId2,
                                     generatorGuid.mGeneratorUid,
                                     keySize1,
                                     keySize2,
                                     generatorGuid.mVersionStamp);
        if (!err)
        {
            CLOG_ERROR("unwrap failed");
            return core::Result<RestrictedUseObject::Uptrc>::FromError(err.Error());
        }

        CLOG_INFO("UnwrapKey Private key size = %zu", keySize1);

        auto pubConn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
        if (!pubConn)
        {
            return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
        }

        // Public Key
        auto pubKey = std::make_unique<KeyImpl>(algId,
                                                allowedUsage,
                                                m_Provider,
                                                "PublicKey",
                                                std::move(pubConn));

        pubKey->setCOIdentifier({CryptoObjectType::kPublicKey, generatorGuid, keyId2});
        pubKey->setActualKeySize(keySize2);

        // Private Key
        auto privConn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
        if (!privConn)
        {
            return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
        }

        auto privKey = std::make_unique<KeyImpl>(algId,
                                                 allowedUsage,
                                                 m_Provider,
                                                 "PrivateKey",
                                                 std::move(privConn));

        privKey->setCOIdentifier({CryptoObjectType::kPrivateKey, generatorGuid, keyId1});
        privKey->setActualKeySize(keySize1);
        privKey->setPublicKey(std::move(pubKey));

        return RestrictedUseObject::Uptrc(
            static_cast<std::unique_ptr<PrivateKey>>(std::move(privKey)));
    }
    CLOG_ERROR("Unknown crypto object type");
    return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
} // namespace cryp

core::Result<void> SymmetricKeyWrapperCtxImpl::SetKey(const SymmetricKey& key,
                                                      CryptoTransform transform) noexcept
{
    auto err = m_ErrorHandler->ValidateSetKey(key, transform);
    if (!err)
    {
        return err;
    }

    auto setKeyRes = m_handler->setKey(ipc::ReqID::KeyWrapSetKey, key.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        CLOG_ERROR("SetKey failed: %s", setKeyRes.Error().Message().data());
        return setKeyRes;
    }

    m_ExtensionService->getServiceData().setKeyAvailable(true);
    m_ExtensionService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    m_DirectTransform = transform;

    return {};
}

core::Result<void> SymmetricKeyWrapperCtxImpl::Reset() noexcept
{
    m_ExtensionService->getServiceData().setKeyAvailable(false);
    return core::Result<void>::FromValue();
}

CryptoProvider& SymmetricKeyWrapperCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

std::uint64_t SymmetricKeyWrapperCtxImpl::GetConnectionID() const noexcept
{
    return m_handler->ConnectionID();
}

} // namespace cryp
} // namespace crypto
} // namespace ara
