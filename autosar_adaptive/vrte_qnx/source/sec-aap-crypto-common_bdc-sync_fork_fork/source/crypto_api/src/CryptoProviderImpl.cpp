/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "CryptoProviderImpl.hpp"

#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "AlgIdMapping.hpp"
#include "AuthCipherCtxImpl.hpp"
#include "CryptoServiceImpl.hpp"
#include "DecryptorPrivateCtxImpl.hpp"
#include "EncryptorPublicCtxImpl.hpp"
#include "ErrorHandlerCommon.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcConnectionHelper.hpp"
#include "KeyAgreementPrivateCtxImpl.hpp"
#include "KeyDecapsulatorPrivateCtxImpl.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "KeyEncapsulatorPublicCtxImpl.hpp"
#include "MessageAuthnCodeCtxImpl.hpp"
#include "MsgRecoveryPublicCtxImpl.hpp"
#include "ObjectAllocator.hpp"
#include "PrivateKeyImpl.hpp"
#include "PublicKeyImpl.hpp"
#include "RandomGeneratorCtxImpl.hpp"
#include "SecretSeedImpl.hpp"
#include "SigEncodePrivateCtxImpl.hpp"
#include "SignatureImpl.hpp"
#include "SignerPrivateCtxImpl.hpp"
#include "StreamCipherCtxImpl.hpp"
#include "SymmetricBlockCipherCtxImpl.hpp"
#include "SymmetricKeyImpl.hpp"
#include "SymmetricKeyWrapperCtxImpl.hpp"
#include "VerifierPublicCtxImpl.hpp"
#include "ara/core/optional.h"
#include "ara/core/vector.h"
#include "decryptor_private_ctx.h"
#include "encryptor_public_ctx.h"
#include "hash_function_ctx.h"
#include "key_agreement_private_ctx.h"
#include "key_decapsulator_private_ctx.h"
#include "key_derivation_function_ctx.h"
#include "key_encapsulator_public_ctx.h"
#include "msg_recovery_public_ctx.h"
#include "sig_encode_private_ctx.h"
#include "stream_cipher_ctx.h"
#include "symmetric_block_cipher_ctx.h"
#include "util/CommonConstants.hpp"
#include "verifier_public_ctx.h"

#ifdef USE_LOCAL_PROVIDER
    #include "LocalSvcProvider.hpp"
#endif

namespace ara
{
namespace crypto
{
namespace cryp
{

namespace
{

// Default serialization format for Export APIs
const ara::crypto::Serializable::FormatId kDefaultExportFormat{Serializable::kFormatDerEncoded};

} // namespace

CryptoProviderImpl::CryptoProviderImpl(ipc::crypto_providers::CryptoProviderId serviceProvider,
                                       ipc::Connection::Uptr&& conn) noexcept:
    CryptoProvider(),
    m_ServiceProvider{serviceProvider},
    m_handler{std::move(conn)}
{
}

CryptoProvider::AlgId
CryptoProviderImpl::ConvertToAlgId(core::StringView primitiveName) const noexcept
{
    return AlgIdFromName(primitiveName);
}

core::Result<core::String> CryptoProviderImpl::ConvertToAlgName(AlgId algId) const noexcept
{
    auto name = AlgNameFromId(algId);

    auto err = m_ErrorHandler.ValidateConvertToAlgName(!name.empty());
    CRY_CHECK_ERR(err);
    return core::String{name};
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "defined in AUTOSAR interface, cannot change signature", true)
// clang-format on
core::Result<SymmetricKey::Uptrc>
CryptoProviderImpl::GenerateSymmetricKey(AlgId algId,
                                         AllowedUsageFlags allowedUsage,
                                         bool isSession,
                                         bool isExportable) noexcept
{
    auto err = m_ErrorHandler.ValidateGenerateSymmetricKey(algId);
    CRY_CHECK_ERR(err);

    const auto keySize = KeySizeFromAlgId(algId);

    const auto coidRes =
        m_handler.GenerateSymmetricKey(keySize, algId, allowedUsage, isSession, isExportable);
    if (!coidRes)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(coidRes.Error());
    }

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(conn.Error());
    }

    auto coid = coidRes.Value();
    coid.mCOType = CryptoObjectType::kSymmetricKey;

    auto pSymKey = std::make_unique<SymmetricKeyImpl>(algId, allowedUsage, std::move(conn).Value());
    if (!pSymKey)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kBusyResource);
    }

    pSymKey->setCOIdentifier(coid);
    pSymKey->setActualKeySize(keySize);
    pSymKey->setSession(isSession);
    pSymKey->setExportable(isExportable);

    return SymmetricKey::Uptrc{std::move(pSymKey)};
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "defined in AUTOSAR interface, cannot change signature", true)
// clang-format on
core::Result<PrivateKey::Uptrc>
CryptoProviderImpl::GeneratePrivateKey(AlgId algId,
                                       AllowedUsageFlags allowedUsage,
                                       bool isSession,
                                       bool isExportable) noexcept
{
    auto err = m_ErrorHandler.ValidateGeneratePrivateKey(algId);
    CRY_CHECK_ERR(err);

    std::uint32_t privKeyId{0U};
    std::uint32_t pubKeyId{0U};

    std::size_t privKeySz{0U};
    std::size_t pubKeySz{0U};
    CryptoObjectUid couid{};

    auto status = m_handler.GeneratePrivateKey(KeySizeFromAlgId(algId),
                                               algId,
                                               allowedUsage,
                                               isSession,
                                               isExportable,
                                               privKeyId,
                                               pubKeyId,
                                               couid,
                                               privKeySz,
                                               pubKeySz);
    if (!status)
    {
        return core::Result<PrivateKey::Uptrc>::FromError(status.Error());
    }

    auto pubConn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!pubConn)
    {
        return core::Result<PrivateKey::Uptrc>::FromError(pubConn.Error());
    }

    auto pPubKey = std::make_unique<PublicKeyImpl>(algId, allowedUsage, std::move(pubConn).Value());
    if (!pPubKey)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<PrivateKey::Uptrc>::FromError(CryptoErrc::kBusyResource);
    }

    pPubKey->setCOIdentifier({CryptoObjectType::kPublicKey, couid, pubKeyId});
    pPubKey->setActualKeySize(pubKeySz);
    pPubKey->setExportable(isExportable);
    pPubKey->setSession(isSession);

    auto privConn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!privConn)
    {
        return core::Result<PrivateKey::Uptrc>::FromError(privConn.Error());
    }

    auto pPrivKey = std::make_unique<PrivateKeyImpl>(algId,
                                                     allowedUsage,
                                                     std::move(pPubKey),
                                                     std::move(privConn).Value());
    if (!pPrivKey)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<PrivateKey::Uptrc>::FromError(CryptoErrc::kBusyResource);
    }

    pPrivKey->setCOIdentifier({CryptoObjectType::kPrivateKey, couid, privKeyId});
    pPrivKey->setActualKeySize(privKeySz);
    pPrivKey->setExportable(isExportable);
    pPrivKey->setSession(isSession);

    return PrivateKey::Uptrc(std::move(pPrivKey));
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "defined in AUTOSAR interface, cannot change signature", true)
// clang-format on
core::Result<SecretSeed::Uptrc> CryptoProviderImpl::GenerateSeed(AlgId algId,
                                                                 SecretSeed::Usage allowedUsage,
                                                                 bool isSession,
                                                                 bool isExportable) noexcept
{
    auto err = m_ErrorHandler.ValidateGenerateSeed(algId);
    CRY_CHECK_ERR(err);

    const auto seedSize = SeedSizeFromAlgId(algId);

    const auto coidRes =
        m_handler.GenerateSeed(seedSize, algId, allowedUsage, isSession, isExportable);
    if (!coidRes)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(coidRes.Error());
    }

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(conn.Error());
    }

    auto coid = coidRes.Value();
    coid.mCOType = CryptoObjectType::kSecretSeed;

    auto pSecret =
        std::make_unique<SecretSeedImpl>(algId, allowedUsage, this, std::move(conn).Value());
    if (!pSecret)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kBusyResource);
    }

    pSecret->setCOIdentifier(coid);
    pSecret->setActualKeySize(seedSize);
    pSecret->setExportable(isExportable);
    pSecret->setSession(isSession);

    return SecretSeed::Uptrc(std::move(pSecret));
}

core::Result<std::size_t>
CryptoProviderImpl::GetSerializedSize(CryptoObjectType cryptoObjectType,
                                      AlgId algId,
                                      Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(
        cryptoObjectType);       // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(formatId); // static_cast added to avoid SCA warnings (unused_parameter)

    auto err = m_ErrorHandler.ValidateGetSerializedSize(IsValidAlgId(algId));
    CRY_CHECK_ERR(err);
    return core::Result<std::size_t>::FromValue(sizeof(int));
}

core::Result<std::size_t>
CryptoProviderImpl::GetPayloadStorageSize(CryptoObjectType cryptoObjectType,
                                          AlgId algId) const noexcept
{
    auto err = m_ErrorHandler.ValidateGetPayloadStorageSize(cryptoObjectType, algId);
    CRY_CHECK_ERR(err);
    return core::Result<std::size_t>::FromValue(sizeof(int));
}

core::Result<VolatileTrustedContainer::Uptr>
CryptoProviderImpl::AllocVolatileContainer(std::size_t capacity) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::IoInterface, m_ServiceProvider);
    if (!conn)
    {
        return core::Result<VolatileTrustedContainer::Uptr>::FromError(conn.Error());
    }
    if (capacity == 0U)
    {
        capacity = api::utils::kMaxCryptoObjectCapacity;
    }
    return m_handler.AllocVolatileContainer(std::move(conn).Value(), capacity);
}

core::Result<VolatileTrustedContainer::Uptr>
CryptoProviderImpl::AllocVolatileContainer(std::pair<AlgId, CryptoObjectType> theObjectDef) noexcept
{
    static_cast<void>(theObjectDef); // static_cast added to avoid SCA warnings (unused_parameter)

    return core::Result<VolatileTrustedContainer::Uptr>::FromError(
        CryptoErrorDomain::Errc::kUnsupported);

    // TODO: Dependency on GetPayloadStorageSize impl
    // auto requiredPayLoadSize = GetPayloadStorageSize(theObjectDef.first, theObjectDef.second);
    // if( requiredPayLoadSize.HasValue() )
    // {
    //     return AllocVolatileContainer( requiredPayLoadSize.Value() );
    // }
    // else
    // {
    //     return core::Result<VolatileTrustedContainer::Uptr>::FromError(
    //     requiredPayLoadSize.Error() );
    // }
}

core::Result<core::Vector<core::Byte>>
CryptoProviderImpl::ExportSecuredObject(const CryptoObject& object,
                                        SymmetricKeyWrapperCtx& transportContext) noexcept
{
    auto err = m_ErrorHandler.ValidateExportSecuredObject(object, transportContext);
    CRY_CHECK_ERR(err);

    auto& wrapper = static_cast<SymmetricKeyWrapperCtxImpl&>(transportContext);

    uint32_t handle{object.GetObjectId().mHandleId};

    return m_handler.ExportSecuredCryptoObject(handle,
                                               wrapper.GetConnectionID(),
                                               kDefaultExportFormat);
}

core::Result<core::Vector<core::Byte>>
CryptoProviderImpl::ExportSecuredObject(const IOInterface& container,
                                        SymmetricKeyWrapperCtx& transportContext) noexcept
{
    auto err = m_ErrorHandler.ValidateExportSecuredObject(container.GetPayloadSize(),
                                                          container.IsValid(),
                                                          transportContext.IsInitialized());
    CRY_CHECK_ERR(err);

    auto& wrapper = static_cast<SymmetricKeyWrapperCtxImpl&>(transportContext);

    return m_handler.ExportSecuredIOInterface(container,
                                              wrapper.GetConnectionID(),
                                              kDefaultExportFormat);
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "defined in AUTOSAR interface, cannot change signature", true)
// clang-format on
core::Result<core::Optional<core::Vector<core::Byte>>>
CryptoProviderImpl::ImportSecuredObject(IOInterface& container,
                                        ReadOnlyMemRegion serialized,
                                        SymmetricKeyWrapperCtx& transportContext,
                                        bool isExportable,
                                        CryptoObjectType expectedObject) noexcept
{
    auto err = m_ErrorHandler.ValidateImportSecuredObject(container, transportContext);
    CRY_CHECK_ERR(err);

    auto& wrapper = static_cast<SymmetricKeyWrapperCtxImpl&>(transportContext);

    auto& targetIOI = static_cast<IOInterfaceImpl&>(container);

    auto algId = wrapper.GetCryptoPrimitiveId()->GetPrimitiveId();
    if (algId == CtxAlgId::SHE_LOAD_KEY)
    {
        // SHE/LoadKey
        return m_handler.SHELoadKey(serialized,
                                    targetIOI,
                                    expectedObject,
                                    wrapper.GetConnectionID(),
                                    isExportable);
    }

    return m_handler.ImportSecuredObject(serialized,
                                         targetIOI,
                                         expectedObject,
                                         wrapper.GetConnectionID(),
                                         isExportable);
}

core::Result<core::Vector<core::Byte>>
CryptoProviderImpl::ExportPublicObject(const IOInterface& container,
                                       Serializable::FormatId formatId) noexcept
{
    if (formatId == Serializable::kFormatDefault)
    {
        formatId = kDefaultExportFormat;
    }

    auto err = m_ErrorHandler.ValidateExportPublicObject(container, formatId);
    CRY_CHECK_ERR(err);
    return m_handler.ExportObject(container, formatId);
}

core::Result<void> CryptoProviderImpl::ImportPublicObject(IOInterface& container,
                                                          ReadOnlyMemRegion serialized,
                                                          CryptoObjectType expectedObject) noexcept
{
    // error handling done on daemon side
    return m_handler.ImportObject(serialized,
                                  static_cast<IOInterfaceImpl&>(container),
                                  expectedObject);
}

core::Result<CryptoObject::Uptrc>
CryptoProviderImpl::LoadObject(const IOInterface& container) noexcept
{
    auto err = m_ErrorHandler.ValidateLoadObject(container);
    CRY_CHECK_ERR(err);

    auto loadStatus = m_handler.LoadObject(container, container.GetCryptoObjectType());
    if (loadStatus.HasValue())
    {
        return core::Result<CryptoObject::Uptrc>::FromValue(loadStatus.Value());
    }
    return core::Result<CryptoObject::Uptrc>::FromError(loadStatus.Error());
}

core::Result<SymmetricKey::Uptrc>
CryptoProviderImpl::LoadSymmetricKey(const IOInterface& container) noexcept
{
    auto err = m_ErrorHandler.ValidateLoadSymmetricKey(container);
    CRY_CHECK_ERR(err);

    auto loadStatus = m_handler.LoadSymmetricKey(container, CryptoObjectType::kSymmetricKey);
    if (loadStatus.HasValue())
    {
        return core::Result<SymmetricKey::Uptrc>::FromValue(loadStatus.Value());
    }
    return core::Result<SymmetricKey::Uptrc>::FromError(loadStatus.Error());
}

core::Result<PublicKey::Uptrc>
CryptoProviderImpl::LoadPublicKey(const IOInterface& container) noexcept
{
    auto err = m_ErrorHandler.ValidateLoadPublicKey(container);
    CRY_CHECK_ERR(err);

    auto loadStatus = m_handler.LoadPublicKey(container, CryptoObjectType::kPublicKey);
    if (loadStatus.HasValue())
    {
        return core::Result<PublicKey::Uptrc>::FromValue(loadStatus.Value());
    }
    return core::Result<PublicKey::Uptrc>::FromError(loadStatus.Error());
}

core::Result<PrivateKey::Uptrc>
CryptoProviderImpl::LoadPrivateKey(const IOInterface& container) noexcept
{
    auto err = m_ErrorHandler.ValidateLoadPrivateKey(container);
    CRY_CHECK_ERR(err);

    auto loadStatus = m_handler.LoadPrivateKey(container, CryptoObjectType::kPrivateKey);
    if (loadStatus.HasValue())
    {
        return core::Result<PrivateKey::Uptrc>::FromValue(loadStatus.Value());
    }
    return core::Result<PrivateKey::Uptrc>::FromError(loadStatus.Error());
}

core::Result<SecretSeed::Uptrc>
CryptoProviderImpl::LoadSecretSeed(const IOInterface& container) noexcept
{
    auto err = m_ErrorHandler.ValidateLoadSecretSeed(container);
    CRY_CHECK_ERR(err);
    SecretSeed::Uptrc aSeed{};
    return aSeed;
}

core::Result<RandomGeneratorCtx::Uptr>
CryptoProviderImpl::CreateRandomGeneratorCtx(AlgId algId, bool initialize) noexcept
{
    // If AlgIdDefault it means we shall use the Global RNG in service (SWS_CRYPT_00501);
    AlgId rngAlgId{kAlgIdUndefined};
    if (algId == kAlgIdDefault)
    {
        rngAlgId = CtxAlgId::RNG_GLOBAL;
    }
    else
    {
        rngAlgId = algId;
    }

    auto isDefaultRngSupported = m_handler.IsDefaultRngSupported();
    if (!isDefaultRngSupported)
    {
        return core::Result<RandomGeneratorCtx::Uptr>::FromError(isDefaultRngSupported.Error());
    }

    // {SWS_CRYPT_00500}

    if (!IsValidAlgId(rngAlgId) || ((algId == kAlgIdDefault) && !isDefaultRngSupported.Value()))
    {
        return core::Result<RandomGeneratorCtx::Uptr>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (!IsRandomNumberGeneratorCtxAlgId(rngAlgId))
    {
        return core::Result<RandomGeneratorCtx::Uptr>::FromError(CryptoErrc::kInvalidArgument);
    }

    // TODO: Check this in the backend
    /// @error CryptoErrorDomain::kBusyResource  if <tt>(initialize == true)</tt> but the context
    /// currently cannot be seeded (e.g., due to a lack of entropy)

    auto conn = NewIpcConnection(ipc::CtxID::RngCtx, m_ServiceProvider, rngAlgId);
    if (!conn)
    {
        return core::Result<RandomGeneratorCtx::Uptr>::FromError(conn.Error());
    }

    auto rngCtx = std::make_unique<RandomGeneratorCtxImpl>(rngAlgId, this, std::move(conn).Value());
    // coverity[autosar_cpp14_m0_1_2_violation] can be null
    // coverity[autosar_cpp14_m0_1_9_violation] can be null
    if (!rngCtx || (initialize && (rngAlgId == CtxAlgId::RNG_GLOBAL) && !rngCtx->IsInitialized()))
    {
        return core::Result<RandomGeneratorCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    //[SWS_CRYPT_00500] - seeding cannot be made for a local state rng with initialize set
    // to true because at the moment we only have wolfcrypt provider which does not support seeding

    return RandomGeneratorCtx::Uptr(std::move(rngCtx));
}

core::Result<SymmetricBlockCipherCtx::Uptr>
CryptoProviderImpl::CreateSymmetricBlockCipherCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::BlockCipherCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<SymmetricBlockCipherCtx::Uptr>(
        IsValidAlgId(algId),
        IsBlockCipherCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<SymmetricBlockCipherCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<SymmetricBlockCipherCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return SymmetricBlockCipherCtx::Uptr{std::move(ctx)};
}

core::Result<SymmetricKeyWrapperCtx::Uptr>
CryptoProviderImpl::CreateSymmetricKeyWrapperCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::KeyWrapperCtx, m_ServiceProvider, algId);

    auto err =
        m_ErrorHandler.ValidateCreateCtx<SymmetricKeyWrapperCtx::Uptr>(IsValidAlgId(algId),
                                                                       IsKeyWrappingCtxAlgId(algId),
                                                                       conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<SymmetricKeyWrapperCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<SymmetricKeyWrapperCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return SymmetricKeyWrapperCtx::Uptr{std::move(ctx)};
}

core::Result<StreamCipherCtx::Uptr> CryptoProviderImpl::CreateStreamCipherCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::StreamCipherCtx, m_ServiceProvider, algId);

    auto err =
        m_ErrorHandler.ValidateCreateCtx<StreamCipherCtx::Uptr>(IsValidAlgId(algId),
                                                                IsStreamCipherCtxAlgId(algId),
                                                                conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<StreamCipherCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<StreamCipherCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return StreamCipherCtx::Uptr{std::move(ctx)};
}

core::Result<AuthCipherCtx::Uptr>
CryptoProviderImpl::CreateAuthCipherCtx(CryptoProvider::AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::AuthCipherCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<AuthCipherCtx::Uptr>(IsValidAlgId(algId),
                                                                     IsAuthCipherCtxAlgId(algId),
                                                                     conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<AuthCipherCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<AuthCipherCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }
    return AuthCipherCtx::Uptr{std::move(ctx)};
}

core::Result<MessageAuthnCodeCtx::Uptr>
CryptoProviderImpl::CreateMessageAuthCodeCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::MacCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<MessageAuthnCodeCtx::Uptr>(
        IsValidAlgId(algId),
        IsMessageAuthenticationCodeCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<MessageAuthnCodeCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<MessageAuthnCodeCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return MessageAuthnCodeCtx::Uptr{std::move(ctx)};
}

core::Result<HashFunctionCtx::Uptr> CryptoProviderImpl::CreateHashFunctionCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::HashFuncCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<HashFunctionCtx::Uptr>(IsValidAlgId(algId),
                                                                       IsHashingCtxAlgId(algId),
                                                                       conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<HashFunctionCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<HashFunctionCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return HashFunctionCtx::Uptr{std::move(ctx)};
}

core::Result<KeyDerivationFunctionCtx::Uptr>
CryptoProviderImpl::CreateKeyDerivationFunctionCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::KeyDerivFuncCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<KeyDerivationFunctionCtx::Uptr>(
        IsValidAlgId(algId),
        IsKeyDerivationFunctionCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<KeyDerivationFunctionCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<KeyDerivationFunctionCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return KeyDerivationFunctionCtx::Uptr{std::move(ctx)};
}

core::Result<EncryptorPublicCtx::Uptr>
CryptoProviderImpl::CreateEncryptorPublicCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::EncryptorPublicCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<EncryptorPublicCtx::Uptr>(
        IsValidAlgId(algId),
        IsAsymmetricEncryptionCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<EncryptorPublicCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<EncryptorPublicCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return EncryptorPublicCtx::Uptr{std::move(ctx)};
}

core::Result<DecryptorPrivateCtx::Uptr>
CryptoProviderImpl::CreateDecryptorPrivateCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::DecryptorPrivateCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<DecryptorPrivateCtx::Uptr>(
        IsValidAlgId(algId),
        IsAsymmetricDecryptionCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<DecryptorPrivateCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<DecryptorPrivateCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return DecryptorPrivateCtx::Uptr{std::move(ctx)};
}

core::Result<KeyEncapsulatorPublicCtx::Uptr>
CryptoProviderImpl::CreateKeyEncapsulatorPublicCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::KeyEncapsulatorCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<KeyEncapsulatorPublicCtx::Uptr>(
        IsValidAlgId(algId),
        IsKeyEncapsulationMechanismCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<KeyEncapsulatorPublicCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<KeyEncapsulatorPublicCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return KeyEncapsulatorPublicCtx::Uptr{std::move(ctx)};
}

core::Result<KeyDecapsulatorPrivateCtx::Uptr>
CryptoProviderImpl::CreateKeyDecapsulatorPrivateCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::KeyDecapsulatorCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<KeyDecapsulatorPrivateCtx::Uptr>(
        IsValidAlgId(algId),
        IsKeyEncapsulationMechanismCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    auto ctx =
        std::make_unique<KeyDecapsulatorPrivateCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<KeyDecapsulatorPrivateCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return KeyDecapsulatorPrivateCtx::Uptr{std::move(ctx)};
}

core::Result<SigEncodePrivateCtx::Uptr>
CryptoProviderImpl::CreateSigEncodePrivateCtx(AlgId algId) noexcept
{
    static_cast<void>(algId); // static_cast added to avoid SCA warnings (unused_parameter_virtual)
    /*
    auto conn = NewIpcConnection(CtxID::SigEncodeCtx, m_ServiceProvider, algId);
    auto err = m_ErrorHandler.ValidateCreateCtx<SigEncodePrivateCtx::Uptr>(
        IsValidAlgId(algId),
        IsSignatureEncodingCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    return SigEncodePrivateCtx::Uptr(
        std::make_unique<SigEncodePrivateCtxImpl>(algId, this, std::move(conn).Value()));
    */

    return ara::core::Result<SigEncodePrivateCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
}

core::Result<MsgRecoveryPublicCtx::Uptr>
CryptoProviderImpl::CreateMsgRecoveryPublicCtx(AlgId algId) noexcept
{
    static_cast<void>(algId); // static_cast added to avoid SCA warnings (unused_parameter_virtual)
    /*
    auto conn = NewIpcConnection(CtxID::MsgRecoveryCtx, m_ServiceProvider, algId);
    auto err = m_ErrorHandler.ValidateCreateCtx<MsgRecoveryPublicCtx::Uptr>(
        IsValidAlgId(algId),
        IsMessageRecoveryCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    return MsgRecoveryPublicCtx::Uptr(
        std::make_unique<MsgRecoveryPublicCtxImpl>(algId, this, std::move(conn).Value()));
    */

    return ara::core::Result<MsgRecoveryPublicCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
}

core::Result<SignerPrivateCtx::Uptr>
CryptoProviderImpl::CreateSignerPrivateCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::SignerCtx, m_ServiceProvider, algId);

    auto err =
        m_ErrorHandler.ValidateCreateCtx<SignerPrivateCtx::Uptr>(IsValidAlgId(algId),
                                                                 IsDigitalSignatureCtxAlgId(algId),
                                                                 conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<SignerPrivateCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<SignerPrivateCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return SignerPrivateCtx::Uptr{std::move(ctx)};
}

core::Result<VerifierPublicCtx::Uptr>
CryptoProviderImpl::CreateVerifierPublicCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::VerifierCtx, m_ServiceProvider, algId);

    auto err =
        m_ErrorHandler.ValidateCreateCtx<VerifierPublicCtx::Uptr>(IsValidAlgId(algId),
                                                                  IsDigitalSignatureCtxAlgId(algId),
                                                                  conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<VerifierPublicCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<VerifierPublicCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return VerifierPublicCtx::Uptr{std::move(ctx)};
}

core::Result<KeyAgreementPrivateCtx::Uptr>
CryptoProviderImpl::CreateKeyAgreementPrivateCtx(AlgId algId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::KeyAgreeCtx, m_ServiceProvider, algId);

    auto err = m_ErrorHandler.ValidateCreateCtx<KeyAgreementPrivateCtx::Uptr>(
        IsValidAlgId(algId),
        IsKeyAgreementCtxAlgId(algId),
        conn);
    CRY_CHECK_ERR(err);

    auto ctx = std::make_unique<KeyAgreementPrivateCtxImpl>(algId, this, std::move(conn).Value());
    if (!ctx)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<KeyAgreementPrivateCtx::Uptr>::FromError(CryptoErrc::kBusyResource);
    }

    return KeyAgreementPrivateCtx::Uptr{std::move(ctx)};
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "defined in AUTOSAR interface, cannot change signature", true)
// clang-format on
core::Result<Signature::Uptrc> CryptoProviderImpl::CreateSignature(AlgId signAlgId,
                                                                   ReadOnlyMemRegion value,
                                                                   const RestrictedUseObject& key,
                                                                   AlgId hashAlgId) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());

    auto err = m_ErrorHandler.ValidateCreateSignature(signAlgId, value, key, hashAlgId, conn);
    CRY_CHECK_ERR(err);

    const auto signatureHandle =
        m_handler.CreateSignature(key.GetObjectId().mHandleId, value, signAlgId, hashAlgId);
    if (!signatureHandle)
    {
        return core::Result<Signature::Uptrc>::FromError(signatureHandle.Error());
    }

    auto pSignature =
        std::make_unique<SignatureImpl>(signAlgId, this, std::move(conn).Value(), hashAlgId);
    if (!pSignature)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kBusyResource);
    }

    pSignature->setCryptoObjectId(
        {key.GetObjectId().mCOType, key.GetObjectId().mCouid, *signatureHandle});
    pSignature->setDependenceCoid(key.GetObjectId());
    pSignature->setActualKeySize(SignatureSizeFromAlgId(signAlgId));

    return core::Result<Signature::Uptrc>::FromValue(std::move(pSignature));
}

core::Result<Signature::Uptrc>
CryptoProviderImpl::CreateHashDigest(AlgId hashAlgId, ReadOnlyMemRegion value) noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());

    auto err = m_ErrorHandler.ValidateCreateHashDigest(hashAlgId, value, conn);
    CRY_CHECK_ERR(err);

    CryptoObject::COIdentifier coid{};

    auto ok = m_handler.CreateHashDigest(hashAlgId, value, coid);
    if (!ok)
    {
        return core::Result<Signature::Uptrc>::FromError(ok.Error());
    }

    auto signature = std::make_unique<SignatureImpl>(0, this, std::move(conn).Value(), hashAlgId);
    if (!signature)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kBusyResource);
    }

    coid.mCOType = CryptoObjectType::kSignature;

    signature->setCryptoObjectId(coid);
    signature->setActualKeySize(value.size());

    return Signature::Uptrc(std::move(signature));
}
core::Result<std::size_t> CryptoProviderImpl::GetProviderID(core::Optional<ReadOnlyMemRegion> in,
                                                            ReadWriteMemRegion idData) noexcept
{
    auto res = m_handler.GetProviderID(in, idData);
    if (!res)
    {
        return core::Result<std::size_t>::FromError(res.Error());
    }
    return res;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* CryptoProviderImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoProvider(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void CryptoProviderImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoProvider(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
