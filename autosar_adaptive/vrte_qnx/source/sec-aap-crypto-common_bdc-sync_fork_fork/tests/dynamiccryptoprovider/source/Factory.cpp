#include "Factory.hpp"

#include "AuthCipherImpl.hpp"
#include "BlockCipherImpl.hpp"
#include "CryptoProviderImpl.hpp"
#include "DecryptorPrivateImpl.hpp"
#include "EncryptorPublicImpl.hpp"
#include "EphemeralKeyStorageImpl.hpp"
#include "HashFuncImpl.hpp"
#include "KeyAgreeImpl.hpp"
#include "KeyDecapsulatorImpl.hpp"
#include "KeyDerivFuncImpl.hpp"
#include "KeyEncapsulatorImpl.hpp"
#include "KeyWrapperImpl.hpp"
#include "MacImpl.hpp"
#include "MsgRecoveryImpl.hpp"
#include "PersistentKeyStorageImpl.hpp"
#include "RngImpl.hpp"
#include "SigEncodeImpl.hpp"
#include "SignerImpl.hpp"
#include "StreamCipherImpl.hpp"
#include "VerifierImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
CryptoProvider::Uptr
Factory::CreateCryptoProvider(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<CryptoProviderImpl>(ksp);
}

KeyDerivFunc::Uptr Factory::CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                               ksp::IKeyStorageProvider& ksp,
                                               ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<KeyDerivFuncImpl>(dataWrapper, ksp, algId);
}

BlockCipher::Uptr Factory::CreateBlockCipher(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<BlockCipherImpl>(ksp);
}

Mac::Uptr Factory::CreateMac(ksp::IKeyStorageProvider& ksp,
                             ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<MacImpl>(ksp, algId);
}

KeyWrapper::Uptr
Factory::CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                          ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<KeyWrapperImpl>(dataWrapper, ksp);
}

Rng::Uptr Factory::CreateRng(ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<RngImpl>(algId);
}

StreamCipher::Uptr Factory::CreateStreamCipher(ksp::IKeyStorageProvider& ksp,
                                               ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);
    return nullptr;
}

HashFunc::Uptr Factory::CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                       ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<HashFuncImpl>(dataWrapper, ksp, algId);
}

AuthCipher::Uptr Factory::CreateAuthCipher(ksp::IKeyStorageProvider& ksp,
                                           ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<AuthCipherImpl>(ksp, algId);
}

Signer::Uptr Factory::CreateSigner(ksp::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<SignerImpl>(ksp, algId);
}

Verifier::Uptr Factory::CreateVerifier(ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<VerifierImpl>(ksp, algId);
}

DecryptorPrivate::Uptr
Factory::CreateDecryptorPrivate(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<DecryptorPrivateImpl>(ksp);
}

EncryptorPublic::Uptr
Factory::CreateEncryptorPublic(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<EncryptorPublicImpl>(ksp);
}

KeyEncapsulator::Uptr
Factory::CreateKeyEncapsulator(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<KeyEncapsulatorImpl>(ksp);
}

KeyDecapsulator::Uptr
Factory::CreateKeyDecapsulator(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<KeyDecapsulatorImpl>(ksp);
}

SigEncode::Uptr Factory::CreateSigEncode(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<SigEncodeImpl>(ksp);
}

MsgRecovery::Uptr Factory::CreateMsgRecovery(ksp::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<MsgRecoveryImpl>(ksp);
}

KeyAgree::Uptr Factory::CreateKeyAgree(ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<KeyAgreeImpl>(ksp, algId);
}

PersistentKeyStorage::Uptr Factory::CreatePersistentKeyStorage() const noexcept
{
    return std::make_unique<PersistentKeyStorageImpl>();
}

EphemeralKeyStorage::Uptr Factory::CreateEphemeralKeyStorage() const noexcept
{
    return std::make_unique<EphemeralKeyStorageImpl>();
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
