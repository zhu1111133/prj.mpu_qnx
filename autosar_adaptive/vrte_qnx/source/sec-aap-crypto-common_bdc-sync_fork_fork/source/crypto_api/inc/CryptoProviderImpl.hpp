/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPROVIDERIMPL_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPROVIDERIMPL_HPP_

#include <map>

#include "ErrorHandlerCryptoProvider.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/optional.h"
#include "ara/core/utility.h"
#include "ara/core/vector.h"
#include "crypto_provider.h"

#include "AdaptiveCryptoUtils.hpp"
#include "CryptoProviderHandler.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent CryptoProvider
class CryptoProviderImpl : public CryptoProvider
{
public:
    /// @brief Constructor.
    explicit CryptoProviderImpl(ipc::crypto_providers::CryptoProviderId serviceProvider,
                                ipc::Connection::Uptr&& conn) noexcept;

    //-----------------Inherited member functions------------
    /// See parent CryptoProvider::ConvertToAlgId
    AlgId ConvertToAlgId(core::StringView primitiveName) const noexcept override;
    /// See parent CryptoProvider::ConvertToAlgName
    core::Result<core::String> ConvertToAlgName(AlgId algId) const noexcept override;

    /// See parent CryptoProvider::GenerateSymmetricKey
    core::Result<SymmetricKey::Uptrc>
    GenerateSymmetricKey(AlgId algId,
                         AllowedUsageFlags allowedUsage,
                         bool isSession = true,
                         bool isExportable = false) noexcept override;

    /// See parent CryptoProvider::GeneratePrivateKey
    core::Result<PrivateKey::Uptrc> GeneratePrivateKey(AlgId algId,
                                                       AllowedUsageFlags allowedUsage,
                                                       bool isSession = false,
                                                       bool isExportable = false) noexcept override;

    /// See parent CryptoProvider::GenerateSeed
    core::Result<SecretSeed::Uptrc> GenerateSeed(AlgId algId,
                                                 SecretSeed::Usage allowedUsage,
                                                 bool isSession = true,
                                                 bool isExportable = false) noexcept override;

    /// See parent CryptoProvider::GetSerializedSize
    core::Result<std::size_t> GetSerializedSize(
        CryptoObjectType cryptoObjectType,
        AlgId algId,
        Serializable::FormatId formatId = Serializable::kFormatDefault) const noexcept override;

    /// See parent CryptoProvider::GetSerializedSize
    core::Result<std::size_t> GetPayloadStorageSize(CryptoObjectType cryptoObjectType,
                                                    AlgId algId) const noexcept override;

    /// See parent CryptoProvider::AllocVolatileContainer
    core::Result<VolatileTrustedContainer::Uptr>
    AllocVolatileContainer(std::size_t capacity = 0U) noexcept override;

    /// See parent CryptoProvider::AllocVolatileContainer
    core::Result<VolatileTrustedContainer::Uptr>
    AllocVolatileContainer(std::pair<AlgId, CryptoObjectType> theObjectDef) noexcept override;

    /// See parent CryptoProvider::ExportSecuredObject
    core::Result<core::Vector<core::Byte>>
    ExportSecuredObject(const CryptoObject& object,
                        SymmetricKeyWrapperCtx& transportContext) noexcept override;

    /// See parent CryptoProvider::ExportSecuredObject
    core::Result<core::Vector<core::Byte>>
    ExportSecuredObject(const IOInterface& container,
                        SymmetricKeyWrapperCtx& transportContext) noexcept override;

    /// See parent CryptoProvider::ImportSecuredObject
    core::Result<core::Optional<core::Vector<core::Byte>>> ImportSecuredObject(
        IOInterface& container,
        ReadOnlyMemRegion serialized,
        SymmetricKeyWrapperCtx& transportContext,
        bool isExportable = false,
        CryptoObjectType expectedObject = CryptoObjectType::kUndefined) noexcept override;

    /// See parent CryptoProvider::ExportPublicObject
    core::Result<core::Vector<core::Byte>> ExportPublicObject(
        const IOInterface& container,
        Serializable::FormatId formatId = Serializable::kFormatDefault) noexcept override;

    /// See parent CryptoProvider::ImportPublicObject
    core::Result<void> ImportPublicObject(
        IOInterface& container,
        ReadOnlyMemRegion serialized,
        CryptoObjectType expectedObject = CryptoObjectType::kUndefined) noexcept override;

    /// See parent CryptoProvider::LoadObject
    core::Result<CryptoObject::Uptrc> LoadObject(const IOInterface& container) noexcept override;

    /// See parent CryptoProvider::LoadSymmetricKey
    core::Result<SymmetricKey::Uptrc>
    LoadSymmetricKey(const IOInterface& container) noexcept override;

    /// See parent CryptoProvider::LoadPublicKey
    core::Result<PublicKey::Uptrc> LoadPublicKey(const IOInterface& container) noexcept override;

    /// See parent CryptoProvider::LoadPrivateKey
    core::Result<PrivateKey::Uptrc> LoadPrivateKey(const IOInterface& container) noexcept override;

    /// See parent CryptoProvider::LoadSecretSeed
    core::Result<SecretSeed::Uptrc> LoadSecretSeed(const IOInterface& container) noexcept override;

    /// See parent CryptoProvider::CreateRandomGeneratorCtx
    core::Result<RandomGeneratorCtx::Uptr>
    CreateRandomGeneratorCtx(AlgId algId = kAlgIdDefault, bool initialize = true) noexcept override;

    /// See parent CryptoProvider::CreateSymmetricBlockCipherCtx
    core::Result<SymmetricBlockCipherCtx::Uptr>
    CreateSymmetricBlockCipherCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateSymmetricKeyWrapperCtx
    core::Result<SymmetricKeyWrapperCtx::Uptr>
    CreateSymmetricKeyWrapperCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateStreamCipherCtx
    core::Result<StreamCipherCtx::Uptr> CreateStreamCipherCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateAuthCipherCtx
    core::Result<AuthCipherCtx::Uptr> CreateAuthCipherCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateMessageAuthCodeCtx
    core::Result<MessageAuthnCodeCtx::Uptr> CreateMessageAuthCodeCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateHashFunctionCtx
    core::Result<HashFunctionCtx::Uptr> CreateHashFunctionCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateHashFunctionCtx
    core::Result<KeyDerivationFunctionCtx::Uptr>
    CreateKeyDerivationFunctionCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateEncryptorPublicCtx
    core::Result<EncryptorPublicCtx::Uptr> CreateEncryptorPublicCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateDecryptorPrivateCtx
    core::Result<DecryptorPrivateCtx::Uptr>
    CreateDecryptorPrivateCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateKeyEncapsulatorPublicCtx
    core::Result<KeyEncapsulatorPublicCtx::Uptr>
    CreateKeyEncapsulatorPublicCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateKeyDecapsulatorPrivateCtx
    core::Result<KeyDecapsulatorPrivateCtx::Uptr>
    CreateKeyDecapsulatorPrivateCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateSigEncodePrivateCtx
    core::Result<SigEncodePrivateCtx::Uptr>
    CreateSigEncodePrivateCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateMsgRecoveryPublicCtx
    core::Result<MsgRecoveryPublicCtx::Uptr>
    CreateMsgRecoveryPublicCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateMsgRecoveryPublicCtx
    core::Result<SignerPrivateCtx::Uptr> CreateSignerPrivateCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateVerifierPublicCtx
    core::Result<VerifierPublicCtx::Uptr> CreateVerifierPublicCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateKeyAgreementPrivateCtx
    core::Result<KeyAgreementPrivateCtx::Uptr>
    CreateKeyAgreementPrivateCtx(AlgId algId) noexcept override;

    /// See parent CryptoProvider::CreateSignature
    core::Result<Signature::Uptrc> CreateSignature(AlgId signAlgId,
                                                   ReadOnlyMemRegion value,
                                                   const RestrictedUseObject& key,
                                                   AlgId hashAlgId = kAlgIdNone) noexcept override;

    /// See parent CryptoProvider::CreateHashDigest
    core::Result<Signature::Uptrc> CreateHashDigest(AlgId hashAlgId,
                                                    ReadOnlyMemRegion value) noexcept override;

    /// See parent CryptoProvider::GetProviderID
    core::Result<std::size_t> GetProviderID(core::Optional<ReadOnlyMemRegion> in,
                                     ReadWriteMemRegion idData) noexcept override;

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// ServiceProvider
    ipc::crypto_providers::CryptoProviderId m_ServiceProvider{};

    /// ErrorHandlerCryptoProvider
    CryptoProviderHandler m_handler{};

    /// ErrorHandlerCryptoProvider
    ErrorHandlerCryptoProvider m_ErrorHandler{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPROVIDERIMPL_HPP_ */
