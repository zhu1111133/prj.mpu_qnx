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
Factory::CreateCryptoProvider(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyDerivFunc::Uptr Factory::CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                               keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

BlockCipher::Uptr Factory::CreateBlockCipher(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

Mac::Uptr Factory::CreateMac(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyWrapper::Uptr
Factory::CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                          keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

Rng::Uptr Factory::CreateRng() const noexcept
{
    return nullptr;
}

StreamCipher::Uptr Factory::CreateStreamCipher(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

HashFunc::Uptr Factory::CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                       keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

AuthCipher::Uptr Factory::CreateAuthCipher(keystore::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId) const noexcept
{
    return AuthCipher::Uptr{
        new testing::NiceMock<ara::crypto::daemon::test::MockAuthCipherProvider>};
}

Signer::Uptr Factory::CreateSigner(keystore::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

svc::crypto::providers::Verifier::Uptr
Factory::CreateVerifier(keystore::IKeyStorageProvider& ksp,
                        ara::crypto::CryptoAlgId algId) const noexcept
{
    return nullptr;
}

DecryptorPrivate::Uptr
Factory::CreateDecryptorPrivate(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

EncryptorPublic::Uptr
Factory::CreateEncryptorPublic(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyEncapsulator::Uptr
Factory::CreateKeyEncapsulator(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyDecapsulator::Uptr
Factory::CreateKeyDecapsulator(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

SigEncode::Uptr Factory::CreateSigEncode(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

MsgRecovery::Uptr Factory::CreateMsgRecovery(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

KeyAgree::Uptr Factory::CreateKeyAgree(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return nullptr;
}

} // namespace wolfssl
} // namespace providers
} // namespace crypto
} // namespace svc
