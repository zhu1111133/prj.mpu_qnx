#include "Factory.hpp"

#include "providers/wolfcrypt_provider/AuthCipherImpl.hpp"
#include "providers/wolfcrypt_provider/BlockCipherImpl.hpp"
#include "providers/wolfcrypt_provider/CryptoProviderImpl.hpp"
#include "providers/wolfcrypt_provider/DecryptorPrivateImpl.hpp"
#include "providers/wolfcrypt_provider/EncryptorPublicImpl.hpp"
#include "providers/wolfcrypt_provider/HashFuncImpl.hpp"
#include "providers/wolfcrypt_provider/KeyAgreeImpl.hpp"
#include "providers/wolfcrypt_provider/KeyDecapsulatorImpl.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"
#include "providers/wolfcrypt_provider/KeyEncapsulatorImpl.hpp"
#include "providers/wolfcrypt_provider/KeyWrapperImpl.hpp"
#include "providers/wolfcrypt_provider/MacImpl.hpp"
#include "providers/wolfcrypt_provider/MsgRecoveryImpl.hpp"
#include "providers/wolfcrypt_provider/RngImpl.hpp"
#include "providers/wolfcrypt_provider/SigEncodeImpl.hpp"
#include "providers/wolfcrypt_provider/SignerImpl.hpp"
#include "providers/wolfcrypt_provider/StreamCipherImpl.hpp"
#include "providers/wolfcrypt_provider/VerifierImpl.hpp"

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
    return std::make_unique<CryptoProviderImpl>(ksp);
}

KeyDerivFunc::Uptr Factory::CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                               keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<KeyDerivFuncImpl>(dataWrapper, ksp);
}

BlockCipher::Uptr Factory::CreateBlockCipher(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<BlockCipherImpl>(ksp);
}

Mac::Uptr Factory::CreateMac(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<MacImpl>(ksp);
}

KeyWrapper::Uptr
Factory::CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                          keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<KeyWrapperImpl>(dataWrapper, ksp);
}

Rng::Uptr Factory::CreateRng() const noexcept
{
    return std::make_unique<RngImpl>();
}

StreamCipher::Uptr Factory::CreateStreamCipher(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<StreamCipherImpl>(ksp);
}

HashFunc::Uptr Factory::CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                       keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<HashFuncImpl>(dataWrapper, ksp);
}

AuthCipher::Uptr Factory::CreateAuthCipher(keystore::IKeyStorageProvider& ksp,
                                           ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<AuthCipherImpl>(ksp, algId);
}

Signer::Uptr Factory::CreateSigner(keystore::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<SignerImpl>(ksp, algId);
}

svc::crypto::providers::Verifier::Uptr
Factory::CreateVerifier(keystore::IKeyStorageProvider& ksp,
                        ara::crypto::CryptoAlgId algId) const noexcept
{
    return std::make_unique<svc::crypto::providers::wolfcrypt_provider::VerifierImpl>(ksp, algId);
}

DecryptorPrivate::Uptr
Factory::CreateDecryptorPrivate(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<DecryptorPrivateImpl>(ksp);
}

EncryptorPublic::Uptr
Factory::CreateEncryptorPublic(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<EncryptorPublicImpl>(ksp);
}

KeyEncapsulator::Uptr
Factory::CreateKeyEncapsulator(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<KeyEncapsulatorImpl>(ksp);
}

KeyDecapsulator::Uptr
Factory::CreateKeyDecapsulator(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<KeyDecapsulatorImpl>(ksp);
}

SigEncode::Uptr Factory::CreateSigEncode(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<SigEncodeImpl>(ksp);
}

MsgRecovery::Uptr Factory::CreateMsgRecovery(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<MsgRecoveryImpl>(ksp);
}

KeyAgree::Uptr Factory::CreateKeyAgree(keystore::IKeyStorageProvider& ksp) const noexcept
{
    return std::make_unique<KeyAgreeImpl>(ksp);
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
