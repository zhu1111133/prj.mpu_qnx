/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "CryptoProviderImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
using namespace ipc;

CryptoProviderImpl::CryptoProviderImpl(crypto_providers::CryptoProviderId serviceProvider,
                                       Connection::Uptr&& conn) noexcept:
    m_ServiceProvider{serviceProvider}
{
}

CryptoProvider::AlgId
CryptoProviderImpl::ConvertToAlgId(core::StringView primitiveName) const noexcept
{
    return kAlgIdUndefined;
}

core::Result<core::String> CryptoProviderImpl::ConvertToAlgName(AlgId algId) const noexcept
{
    return {{}};
}

core::Result<SymmetricKey::Uptrc>
CryptoProviderImpl::GenerateSymmetricKey(AlgId algId,
                                         AllowedUsageFlags allowedUsage,
                                         bool isSession,
                                         bool isExportable) noexcept
{
    return {{}};
}

core::Result<PrivateKey::Uptrc>
CryptoProviderImpl::GeneratePrivateKey(AlgId algId,
                                       AllowedUsageFlags allowedUsage,
                                       bool isSession,
                                       bool isExportable) noexcept
{
    return {{}};
}

core::Result<SecretSeed::Uptrc> CryptoProviderImpl::GenerateSeed(AlgId algId,
                                                                 SecretSeed::Usage allowedUsage,
                                                                 bool isSession,
                                                                 bool isExportable) noexcept
{
    return {{}};
}

core::Result<std::size_t>
CryptoProviderImpl::GetSerializedSize(CryptoObjectType cryptoObjectType,
                                      AlgId algId,
                                      Serializable::FormatId formatId) const noexcept
{
    return {{}};
}

core::Result<std::size_t>
CryptoProviderImpl::GetPayloadStorageSize(CryptoObjectType cryptoObjectType,
                                          AlgId algId) const noexcept
{
    return {{}};
}

core::Result<VolatileTrustedContainer::Uptr>
CryptoProviderImpl::AllocVolatileContainer(std::size_t capacity) noexcept
{
    return {{}};
}

core::Result<VolatileTrustedContainer::Uptr>
CryptoProviderImpl::AllocVolatileContainer(std::pair<AlgId, CryptoObjectType> theObjectDef) noexcept
{
    return {{}};
}

core::Result<core::Vector<core::Byte>>
CryptoProviderImpl::ExportSecuredObject(const CryptoObject& object,
                                        SymmetricKeyWrapperCtx& ctx) noexcept
{
    return {{}};
}

core::Result<core::Vector<core::Byte>>
CryptoProviderImpl::ExportSecuredObject(const IOInterface& container,
                                        SymmetricKeyWrapperCtx& ctx) noexcept
{
    return {{}};
}

core::Result<core::Optional<core::Vector<core::Byte>>>
CryptoProviderImpl::ImportSecuredObject(IOInterface& container,
                                        ReadOnlyMemRegion serialized,
                                        SymmetricKeyWrapperCtx& ctx,
                                        bool isExportable,
                                        CryptoObjectType expectedObject) noexcept
{
    return {{}};
}

core::Result<core::Vector<core::Byte>>
CryptoProviderImpl::ExportPublicObject(const IOInterface& container,
                                       Serializable::FormatId formatId) noexcept
{
    return {{}};
}

core::Result<void> CryptoProviderImpl::ImportPublicObject(IOInterface& container,
                                                          ReadOnlyMemRegion serialized,
                                                          CryptoObjectType expectedObject) noexcept
{
    return {};
}

core::Result<CryptoObject::Uptrc>
CryptoProviderImpl::LoadObject(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<SymmetricKey::Uptrc>
CryptoProviderImpl::LoadSymmetricKey(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<PublicKey::Uptrc>
CryptoProviderImpl::LoadPublicKey(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<PrivateKey::Uptrc>
CryptoProviderImpl::LoadPrivateKey(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<SecretSeed::Uptrc>
CryptoProviderImpl::LoadSecretSeed(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<RandomGeneratorCtx::Uptr>
CryptoProviderImpl::CreateRandomGeneratorCtx(AlgId algId, bool initialize) noexcept
{
    return {{}};
}

core::Result<SymmetricBlockCipherCtx::Uptr>
CryptoProviderImpl::CreateSymmetricBlockCipherCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<SymmetricKeyWrapperCtx::Uptr>
CryptoProviderImpl::CreateSymmetricKeyWrapperCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<StreamCipherCtx::Uptr> CryptoProviderImpl::CreateStreamCipherCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<AuthCipherCtx::Uptr>
CryptoProviderImpl::CreateAuthCipherCtx(CryptoProvider::AlgId algId) noexcept
{
    return {{}};
}

core::Result<MessageAuthnCodeCtx::Uptr>
CryptoProviderImpl::CreateMessageAuthCodeCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<HashFunctionCtx::Uptr> CryptoProviderImpl::CreateHashFunctionCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<KeyDerivationFunctionCtx::Uptr>
CryptoProviderImpl::CreateKeyDerivationFunctionCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<EncryptorPublicCtx::Uptr>
CryptoProviderImpl::CreateEncryptorPublicCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<DecryptorPrivateCtx::Uptr>
CryptoProviderImpl::CreateDecryptorPrivateCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<KeyEncapsulatorPublicCtx::Uptr>
CryptoProviderImpl::CreateKeyEncapsulatorPublicCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<KeyDecapsulatorPrivateCtx::Uptr>
CryptoProviderImpl::CreateKeyDecapsulatorPrivateCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<SigEncodePrivateCtx::Uptr>
CryptoProviderImpl::CreateSigEncodePrivateCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<MsgRecoveryPublicCtx::Uptr>
CryptoProviderImpl::CreateMsgRecoveryPublicCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<SignerPrivateCtx::Uptr>
CryptoProviderImpl::CreateSignerPrivateCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<VerifierPublicCtx::Uptr>
CryptoProviderImpl::CreateVerifierPublicCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<KeyAgreementPrivateCtx::Uptr>
CryptoProviderImpl::CreateKeyAgreementPrivateCtx(AlgId algId) noexcept
{
    return {{}};
}

core::Result<Signature::Uptrc> CryptoProviderImpl::CreateSignature(AlgId signAlgId,
                                                                   ReadOnlyMemRegion value,
                                                                   const RestrictedUseObject& key,
                                                                   AlgId hashAlgId) noexcept
{
    return {{}};
}

core::Result<Signature::Uptrc>
CryptoProviderImpl::CreateHashDigest(AlgId hashAlgId, ReadOnlyMemRegion value) noexcept
{
    return {{}};
}

core::Result<std::size_t> CryptoProviderImpl::GetProviderID(core::Optional<ReadOnlyMemRegion> in,
                                                     ReadWriteMemRegion out) noexcept
{
    return {};
}

void* CryptoProviderImpl::operator new(std::size_t count) noexcept
{
    return malloc(count);
}

void CryptoProviderImpl::operator delete(void* ptr) noexcept
{
    free(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
