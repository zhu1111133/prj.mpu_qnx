#include "MockAuthCipherProvider.hpp"
#include "MockBlockCipherProvider.hpp"
#include "MockCryptoProvider.hpp"
#include "MockDecryptorPrivateProvider.hpp"
#include "MockEncryptorPublicProvider.hpp"
#include "MockHashFuncProvider.hpp"
#include "MockKeyAgreeProvider.hpp"
#include "MockKeyDecapsulatorProvider.hpp"
#include "MockKeyDerivFuncProvider.hpp"
#include "MockKeyEncapsulatorProvider.hpp"
#include "MockKeyWrapperProvider.hpp"
#include "MockMacProvider.hpp"
#include "MockMsgRecoveryProvider.hpp"
#include "MockRngProvider.hpp"
#include "MockSigEncodeProvider.hpp"
#include "MockSignerProvider.hpp"
#include "MockStreamCipherProvider.hpp"
#include "MockVerifierProvider.hpp"
#include "providers/wolfcrypt_provider/Factory.hpp"
#include <memory>
#include <type_traits>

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
    return std::make_unique<ara::crypto::daemon::test::MockCryptoProvider>();
}

KeyDerivFunc::Uptr Factory::CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                               ksp::IKeyStorageProvider& ksp,
                                               ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockKeyDerivFuncProvider>();
}

BlockCipher::Uptr Factory::CreateBlockCipher(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockBlockCipherProvider>();
}

Mac::Uptr Factory::CreateMac(ksp::IKeyStorageProvider& ksp,
                             ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockMacProvider>();
}

KeyWrapper::Uptr
Factory::CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                          ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockKeyWrapperProvider>();
}

Rng::Uptr Factory::CreateRng(ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockRngProvider>();
}

StreamCipher::Uptr Factory::CreateStreamCipher(ksp::IKeyStorageProvider& ksp,
                                               ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockStreamCipherProvider>();
}

HashFunc::Uptr Factory::CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                       ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockHashFuncProvider>();
}

AuthCipher::Uptr Factory::CreateAuthCipher(ksp::IKeyStorageProvider& ksp,
                                           ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockAuthCipherProvider>();
}

Signer::Uptr Factory::CreateSigner(ksp::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockSignerProvider>();
}

svc::crypto::providers::Verifier::Uptr
Factory::CreateVerifier(ksp::IKeyStorageProvider& ksp,
                        ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockVerifierProvider>();
}

DecryptorPrivate::Uptr
Factory::CreateDecryptorPrivate(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockDecryptorPrivateProvider>();
}

EncryptorPublic::Uptr
Factory::CreateEncryptorPublic(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockEncryptorPublicProvider>();
}

KeyEncapsulator::Uptr
Factory::CreateKeyEncapsulator(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockKeyEncapsulatorProvider>();
}

KeyDecapsulator::Uptr
Factory::CreateKeyDecapsulator(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockKeyDecapsulatorProvider>();
}

SigEncode::Uptr Factory::CreateSigEncode(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockSigEncodeProvider>();
}

MsgRecovery::Uptr Factory::CreateMsgRecovery(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockMsgRecoveryProvider>();
}

KeyAgree::Uptr Factory::CreateKeyAgree(ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<ara::crypto::daemon::test::MockKeyAgreeProvider>();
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
