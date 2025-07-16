#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCRYPTOPROVIDERIMPL_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCRYPTOPROVIDERIMPL_HPP_

#include "gmock/gmock.h"

#include "crypto_provider.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockCryptoProvider : public CryptoProvider
{
public:
    MOCK_METHOD(AlgId, ConvertToAlgId, (core::StringView), (const, noexcept, override));
    MOCK_METHOD(core::Result<core::String>, ConvertToAlgName, (AlgId), (const, noexcept, override));

    MOCK_METHOD(core::Result<SymmetricKey::Uptrc>,
                GenerateSymmetricKey,
                (AlgId, AllowedUsageFlags, bool, bool),
                (noexcept, override));

    MOCK_METHOD(core::Result<PrivateKey::Uptrc>,
                GeneratePrivateKey,
                (AlgId, AllowedUsageFlags, bool, bool),
                (noexcept, override));

    MOCK_METHOD(core::Result<SecretSeed::Uptrc>,
                GenerateSeed,
                (AlgId, SecretSeed::Usage, bool, bool),
                (noexcept, override));

    MOCK_METHOD(core::Result<std::size_t>,
                GetSerializedSize,
                (CryptoObjectType, AlgId, Serializable::FormatId),
                (const, noexcept, override));

    MOCK_METHOD(core::Result<std::size_t>,
                GetPayloadStorageSize,
                (CryptoObjectType cryptoObjectType, AlgId algId),
                (const, noexcept, override));

    MOCK_METHOD(core::Result<VolatileTrustedContainer::Uptr>,
                AllocVolatileContainer,
                (std::size_t),
                (noexcept, override));

    MOCK_METHOD(core::Result<VolatileTrustedContainer::Uptr>,
                AllocVolatileContainer,
                ((std::pair<AlgId, CryptoObjectType>)),
                (noexcept, override));

    MOCK_METHOD(core::Result<core::Vector<core::Byte>>,
                ExportSecuredObject,
                (const CryptoObject&, SymmetricKeyWrapperCtx&),
                (noexcept, override));

    MOCK_METHOD(core::Result<core::Vector<core::Byte>>,
                ExportSecuredObject,
                (const IOInterface&, SymmetricKeyWrapperCtx&),
                (noexcept, override));

    MOCK_METHOD(core::Result<core::Optional<core::Vector<core::Byte>>>,
                ImportSecuredObject,
                (IOInterface&,
                 ReadOnlyMemRegion,
                 SymmetricKeyWrapperCtx&,
                 bool,
                 CryptoObjectType expectedObject),
                (noexcept, override));

    MOCK_METHOD(core::Result<core::Vector<core::Byte>>,
                ExportPublicObject,
                (const IOInterface&, Serializable::FormatId formatId),
                (noexcept, override));

    MOCK_METHOD(core::Result<void>,
                ImportPublicObject,
                (IOInterface&, ReadOnlyMemRegion, CryptoObjectType),
                (noexcept, override));

    MOCK_METHOD(core::Result<CryptoObject::Uptrc>,
                LoadObject,
                (const IOInterface&),
                (noexcept, override));

    MOCK_METHOD(core::Result<SymmetricKey::Uptrc>,
                LoadSymmetricKey,
                (const IOInterface&),
                (noexcept, override));

    MOCK_METHOD(core::Result<PublicKey::Uptrc>,
                LoadPublicKey,
                (const IOInterface&),
                (noexcept, override));

    MOCK_METHOD(core::Result<PrivateKey::Uptrc>,
                LoadPrivateKey,
                (const IOInterface&),
                (noexcept, override));

    MOCK_METHOD(core::Result<SecretSeed::Uptrc>,
                LoadSecretSeed,
                (const IOInterface&),
                (noexcept, override));

    MOCK_METHOD(core::Result<RandomGeneratorCtx::Uptr>,
                CreateRandomGeneratorCtx,
                (AlgId, bool),
                (noexcept, override));

    MOCK_METHOD(core::Result<SymmetricBlockCipherCtx::Uptr>,
                CreateSymmetricBlockCipherCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<SymmetricKeyWrapperCtx::Uptr>,
                CreateSymmetricKeyWrapperCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<StreamCipherCtx::Uptr>,
                CreateStreamCipherCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<AuthCipherCtx::Uptr>,
                CreateAuthCipherCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<MessageAuthnCodeCtx::Uptr>,
                CreateMessageAuthCodeCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<HashFunctionCtx::Uptr>,
                CreateHashFunctionCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<KeyDerivationFunctionCtx::Uptr>,
                CreateKeyDerivationFunctionCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<EncryptorPublicCtx::Uptr>,
                CreateEncryptorPublicCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<DecryptorPrivateCtx::Uptr>,
                CreateDecryptorPrivateCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<KeyEncapsulatorPublicCtx::Uptr>,
                CreateKeyEncapsulatorPublicCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<KeyDecapsulatorPrivateCtx::Uptr>,
                CreateKeyDecapsulatorPrivateCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<SigEncodePrivateCtx::Uptr>,
                CreateSigEncodePrivateCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<MsgRecoveryPublicCtx::Uptr>,
                CreateMsgRecoveryPublicCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<SignerPrivateCtx::Uptr>,
                CreateSignerPrivateCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<VerifierPublicCtx::Uptr>,
                CreateVerifierPublicCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<KeyAgreementPrivateCtx::Uptr>,
                CreateKeyAgreementPrivateCtx,
                (AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<Signature::Uptrc>,
                CreateSignature,
                (AlgId, ReadOnlyMemRegion, const RestrictedUseObject&, AlgId),
                (noexcept, override));

    MOCK_METHOD(core::Result<Signature::Uptrc>,
                CreateHashDigest,
                (AlgId, ReadOnlyMemRegion),
                (noexcept, override));
    MOCK_METHOD(core::Result<std::size_t>,
                GetProviderID,
                (ara::core::Optional<ReadOnlyMemRegion>, ReadWriteMemRegion),
                (noexcept, override));
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCRYPTOPROVIDERIMPL_HPP_
