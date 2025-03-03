#include "Factory.hpp"

#include "providers/DecryptorPrivate.hpp"
#include "providers/dummy_cp/BlockCipherImpl.hpp"
#include "providers/dummy_cp/CryptoProviderImpl.hpp"
#include "providers/dummy_cp/DecryptorPrivateImpl.hpp"
#include "providers/dummy_cp/EncryptorPublicImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_cp
{
CryptoProvider::Uptr
Factory::CreateCryptoProvider(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<CryptoProviderImpl>(ksp);
}

KeyDerivFunc::Uptr Factory::CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                               keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(dataWrapper);
    static_cast<void>(ksp);
    return nullptr;
}

BlockCipher::Uptr Factory::CreateBlockCipher(keystore::IKeyStorageProvider& ksp) const noexcept
{
        static_cast<void>(ksp);
    return std::make_unique<BlockCipherImpl>(ksp);
}

Mac::Uptr Factory::CreateMac(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

KeyWrapper::Uptr
Factory::CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                          keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(dataWrapper);
    static_cast<void>(ksp);
    return nullptr;
}

Rng::Uptr Factory::CreateRng() const noexcept
{
    return nullptr;
}

StreamCipher::Uptr Factory::CreateStreamCipher(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);    
    return nullptr;
}

HashFunc::Uptr Factory::CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                       keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(dataWrapper);
    static_cast<void>(ksp);    
    return nullptr;
}

AuthCipher::Uptr Factory::CreateAuthCipher(keystore::IKeyStorageProvider& ksp,
                                           ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);    
    return nullptr;
}

Signer::Uptr Factory::CreateSigner(keystore::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);     
    return nullptr;
}

svc::crypto::providers::Verifier::Uptr
Factory::CreateVerifier(keystore::IKeyStorageProvider& ksp,
                        ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);     
    return nullptr;
}

DecryptorPrivate::Uptr
Factory::CreateDecryptorPrivate(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return std::make_unique<DecryptorPrivateImpl>(ksp);
}

EncryptorPublic::Uptr
Factory::CreateEncryptorPublic(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp); 
    return std::make_unique<EncryptorPublicImpl>(ksp);
}

KeyEncapsulator::Uptr
Factory::CreateKeyEncapsulator(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

KeyDecapsulator::Uptr
Factory::CreateKeyDecapsulator(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

SigEncode::Uptr Factory::CreateSigEncode(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

MsgRecovery::Uptr Factory::CreateMsgRecovery(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

KeyAgree::Uptr Factory::CreateKeyAgree(keystore::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc
