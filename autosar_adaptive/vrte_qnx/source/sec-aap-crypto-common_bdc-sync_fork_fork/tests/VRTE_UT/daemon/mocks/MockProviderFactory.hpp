#ifndef MOCK_FACTORY_PROVIDER_HPP_
#define MOCK_FACTORY_PROVIDER_HPP_
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "AraCoreResultHelper.hpp"
#include "providers/Factory.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace test
{
class MockProviderFactory : public Factory
{
public:
    MockProviderFactory()
    {
        ON_CALL(*this, CreateCryptoProvider).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateKeyDerivFunc).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateBlockCipher).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateMac).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateKeyWrapper).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateRng).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateStreamCipher).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateHashFunc).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateAuthCipher).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateSigner).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateVerifier).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateDecryptorPrivate).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateEncryptorPublic).WillByDefault(testing::ReturnNull());

        ON_CALL(*this, CreateKeyEncapsulator).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateKeyDecapsulator).WillByDefault(testing::ReturnNull());

        ON_CALL(*this, CreateSigEncode).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreateMsgRecovery).WillByDefault(testing::ReturnNull());

        ON_CALL(*this, CreateKeyAgree).WillByDefault(testing::ReturnNull());

        ON_CALL(*this, CreateEphemeralKeyStorage).WillByDefault(testing::ReturnNull());
        ON_CALL(*this, CreatePersistentKeyStorage).WillByDefault(testing::ReturnNull());
    }
    ~MockProviderFactory() = default;

    MOCK_METHOD(CryptoProvider::Uptr,
                CreateCryptoProvider,
                (ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(KeyDerivFunc::Uptr,
                CreateKeyDerivFunc,
                (const datastore::kdf::DataWrapper::Sptr&,
                 ksp::IKeyStorageProvider&,
                 ara::crypto::CryptoAlgId),
                (const, override, noexcept));

    MOCK_METHOD(BlockCipher::Uptr,
                CreateBlockCipher,
                (ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(Mac::Uptr,
                CreateMac,
                (ksp::IKeyStorageProvider&, ara::crypto::CryptoAlgId),
                (const, override, noexcept));

    MOCK_METHOD(KeyWrapper::Uptr,
                CreateKeyWrapper,
                (const datastore::keywrapper::DataWrapper::Sptr&, ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(Rng::Uptr,
                CreateRng,
                (ara::crypto::CryptoAlgId algId),
                (const, override, noexcept));

    MOCK_METHOD(StreamCipher::Uptr,
                CreateStreamCipher,
                (ksp::IKeyStorageProvider&, ara::crypto::CryptoAlgId algId),
                (const, override, noexcept));

    MOCK_METHOD(HashFunc::Uptr,
                CreateHashFunc,
                (const datastore::hashfunc::DataWrapper::Sptr&,
                 ksp::IKeyStorageProvider&,
                 ara::crypto::CryptoAlgId),
                (const, override, noexcept));

    MOCK_METHOD(AuthCipher::Uptr,
                CreateAuthCipher,
                (ksp::IKeyStorageProvider&, ara::crypto::CryptoAlgId),
                (const, override, noexcept));

    MOCK_METHOD(Signer::Uptr,
                CreateSigner,
                (ksp::IKeyStorageProvider&, ara::crypto::CryptoAlgId),
                (const, override, noexcept));

    MOCK_METHOD(svc::crypto::providers::Verifier::Uptr,
                CreateVerifier,
                (ksp::IKeyStorageProvider & ksp, ara::crypto::CryptoAlgId),
                (const, override, noexcept));

    MOCK_METHOD(DecryptorPrivate::Uptr,
                CreateDecryptorPrivate,
                (ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(EncryptorPublic::Uptr,
                CreateEncryptorPublic,
                (ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(KeyEncapsulator::Uptr,
                CreateKeyEncapsulator,
                (ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(KeyDecapsulator::Uptr,
                CreateKeyDecapsulator,
                (ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(SigEncode::Uptr,
                CreateSigEncode,
                (ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(MsgRecovery::Uptr,
                CreateMsgRecovery,
                (ksp::IKeyStorageProvider&),
                (const, override, noexcept));

    MOCK_METHOD(KeyAgree::Uptr,
                CreateKeyAgree,
                (ksp::IKeyStorageProvider&, ara::crypto::CryptoAlgId),
                (const, override, noexcept));

    MOCK_METHOD(EphemeralKeyStorage::Uptr,
                CreateEphemeralKeyStorage,
                (),
                (const, override, noexcept));

    MOCK_METHOD(PersistentKeyStorage::Uptr,
                CreatePersistentKeyStorage,
                (),
                (const, override, noexcept));
};
} // namespace test
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
