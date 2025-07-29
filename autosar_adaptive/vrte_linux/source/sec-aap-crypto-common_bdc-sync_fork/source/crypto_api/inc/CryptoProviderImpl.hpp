/*
 * CryptoProviderImpl.hpp
 *
 *  Created on: Apr 3, 2019
 *      Author: silvi
 */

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
class CryptoProviderImpl : public CryptoProvider
{
public:
    /// @brief Constructor.
    explicit CryptoProviderImpl(ipc::crypto_providers::CryptoProviderId serviceProvider,
                                ipc::Connection::Uptr&& conn) noexcept;

    //-----------------Inherited member functions------------
    AlgId ConvertToAlgId(core::StringView primitiveName) const noexcept override;
    core::Result<core::String> ConvertToAlgName(AlgId algId) const noexcept override;

    core::Result<SymmetricKey::Uptrc>
    GenerateSymmetricKey(AlgId algId,
                         AllowedUsageFlags allowedUsage,
                         bool isSession = true,
                         bool isExportable = false) noexcept override;

    core::Result<PrivateKey::Uptrc> GeneratePrivateKey(AlgId algId,
                                                       AllowedUsageFlags allowedUsage,
                                                       bool isSession = false,
                                                       bool isExportable = false) noexcept override;

    core::Result<SecretSeed::Uptrc> GenerateSeed(AlgId algId,
                                                 SecretSeed::Usage allowedUsage,
                                                 bool isSession = true,
                                                 bool isExportable = false) noexcept override;

    core::Result<std::size_t> GetSerializedSize(
        CryptoObjectType cryptoObjectType,
        AlgId algId,
        Serializable::FormatId formatId = Serializable::kFormatDefault) const noexcept override;

    core::Result<std::size_t> GetPayloadStorageSize(CryptoObjectType cryptoObjectType,
                                                    AlgId algId) const noexcept override;

    core::Result<VolatileTrustedContainer::Uptr>
    AllocVolatileContainer(std::size_t capacity = 0U) noexcept override;

    core::Result<VolatileTrustedContainer::Uptr>
    AllocVolatileContainer(std::pair<AlgId, CryptoObjectType> theObjectDef) noexcept override;

    core::Result<core::Vector<core::Byte>>
    ExportSecuredObject(const CryptoObject& object,
                        SymmetricKeyWrapperCtx& transportContext) noexcept override;

    core::Result<core::Vector<core::Byte>>
    ExportSecuredObject(const IOInterface& container,
                        SymmetricKeyWrapperCtx& transportContext) noexcept override;

    core::Result<core::Optional<core::Vector<core::Byte>>> ImportSecuredObject(
        IOInterface& container,
        ReadOnlyMemRegion serialized,
        SymmetricKeyWrapperCtx& transportContext,
        bool isExportable = false,
        CryptoObjectType expectedObject = CryptoObjectType::kUndefined) noexcept override;

    core::Result<core::Vector<core::Byte>> ExportPublicObject(
        const IOInterface& container,
        Serializable::FormatId formatId = Serializable::kFormatDefault) noexcept override;

    core::Result<void> ImportPublicObject(
        IOInterface& container,
        ReadOnlyMemRegion serialized,
        CryptoObjectType expectedObject = CryptoObjectType::kUndefined) noexcept override;

    core::Result<CryptoObject::Uptrc> LoadObject(const IOInterface& container) noexcept override;

    core::Result<SymmetricKey::Uptrc>
    LoadSymmetricKey(const IOInterface& container) noexcept override;

    core::Result<PublicKey::Uptrc> LoadPublicKey(const IOInterface& container) noexcept override;

    core::Result<PrivateKey::Uptrc> LoadPrivateKey(const IOInterface& container) noexcept override;

    core::Result<SecretSeed::Uptrc> LoadSecretSeed(const IOInterface& container) noexcept override;

    core::Result<RandomGeneratorCtx::Uptr>
    CreateRandomGeneratorCtx(AlgId algId = kAlgIdDefault, bool initialize = true) noexcept override;

    core::Result<SymmetricBlockCipherCtx::Uptr>
    CreateSymmetricBlockCipherCtx(AlgId algId) noexcept override;

    core::Result<SymmetricKeyWrapperCtx::Uptr>
    CreateSymmetricKeyWrapperCtx(AlgId algId) noexcept override;

    core::Result<StreamCipherCtx::Uptr> CreateStreamCipherCtx(AlgId algId) noexcept override;

    core::Result<AuthCipherCtx::Uptr> CreateAuthCipherCtx(AlgId algId) noexcept override;

    core::Result<MessageAuthnCodeCtx::Uptr> CreateMessageAuthCodeCtx(AlgId algId) noexcept override;

    core::Result<HashFunctionCtx::Uptr> CreateHashFunctionCtx(AlgId algId) noexcept override;

    core::Result<KeyDerivationFunctionCtx::Uptr>
    CreateKeyDerivationFunctionCtx(AlgId algId) noexcept override;

    core::Result<EncryptorPublicCtx::Uptr> CreateEncryptorPublicCtx(AlgId algId) noexcept override;

    core::Result<DecryptorPrivateCtx::Uptr>
    CreateDecryptorPrivateCtx(AlgId algId) noexcept override;

    core::Result<KeyEncapsulatorPublicCtx::Uptr>
    CreateKeyEncapsulatorPublicCtx(AlgId algId) noexcept override;

    core::Result<KeyDecapsulatorPrivateCtx::Uptr>
    CreateKeyDecapsulatorPrivateCtx(AlgId algId) noexcept override;

    core::Result<SigEncodePrivateCtx::Uptr>
    CreateSigEncodePrivateCtx(AlgId algId) noexcept override;

    core::Result<MsgRecoveryPublicCtx::Uptr>
    CreateMsgRecoveryPublicCtx(AlgId algId) noexcept override;

    core::Result<SignerPrivateCtx::Uptr> CreateSignerPrivateCtx(AlgId algId) noexcept override;

    core::Result<VerifierPublicCtx::Uptr> CreateVerifierPublicCtx(AlgId algId) noexcept override;

    core::Result<KeyAgreementPrivateCtx::Uptr>
    CreateKeyAgreementPrivateCtx(AlgId algId) noexcept override;

    core::Result<Signature::Uptrc> CreateSignature(AlgId signAlgId,
                                                   ReadOnlyMemRegion value,
                                                   const RestrictedUseObject& key,
                                                   AlgId hashAlgId = kAlgIdNone) noexcept override;

    core::Result<Signature::Uptrc> CreateHashDigest(AlgId hashAlgId,
                                                    ReadOnlyMemRegion value) noexcept override;

private:
    bool isRngSupported() const;

    ipc::crypto_providers::CryptoProviderId m_ServiceProvider{};

    std::unique_ptr<CryptoProviderHandler> m_handler{};

    std::unique_ptr<ErrorHandlerCryptoProvider> m_ErrorHandler{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPROVIDERIMPL_HPP_ */
