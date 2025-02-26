#include "providers/wolfcrypt_provider/Factory.hpp"

#include "MockAuthCipherProvider.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
CryptoProvider::Uptr
Factory::CreateCryptoProvider(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyDerivFunc::Uptr Factory::CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                               ksp::IKeyStorageProvider& ksp,
                                               ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

BlockCipher::Uptr Factory::CreateBlockCipher(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

Mac::Uptr Factory::CreateMac(ksp::IKeyStorageProvider& ksp,
                             ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

KeyWrapper::Uptr
Factory::CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                          ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

Rng::Uptr Factory::CreateRng(ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

StreamCipher::Uptr Factory::CreateStreamCipher(ksp::IKeyStorageProvider& ksp,
                                               ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

HashFunc::Uptr Factory::CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                       ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

AuthCipher::Uptr Factory::CreateAuthCipher(ksp::IKeyStorageProvider& ksp,
                                           ara::crypto::CryptoAlgId algId) const noexcept
{
    return AuthCipher::Uptr{
        new testing::NiceMock<ara::crypto::daemon::test::MockAuthCipherProvider>};
}

Signer::Uptr Factory::CreateSigner(ksp::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

svc::crypto::providers::Verifier::Uptr
Factory::CreateVerifier(ksp::IKeyStorageProvider& ksp,
                        ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

DecryptorPrivate::Uptr
Factory::CreateDecryptorPrivate(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

EncryptorPublic::Uptr
Factory::CreateEncryptorPublic(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyEncapsulator::Uptr
Factory::CreateKeyEncapsulator(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyDecapsulator::Uptr
Factory::CreateKeyDecapsulator(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

SigEncode::Uptr Factory::CreateSigEncode(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

MsgRecovery::Uptr Factory::CreateMsgRecovery(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyAgree::Uptr Factory::CreateKeyAgree(ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

PersistentKeyStorage::Uptr Factory::CreatePersistentKeyStorage() const noexcept
{
    return nullptr;
}

EphemeralKeyStorage::Uptr Factory::CreateEphemeralKeyStorage() const noexcept
{
    return nullptr;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
