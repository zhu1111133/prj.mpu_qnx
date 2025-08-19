#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_FACTORY_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_FACTORY_HPP_

#include "providers/Factory.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class Factory final : public providers::Factory
{
public:
    CryptoProvider::Uptr
    CreateCryptoProvider(keystore::IKeyStorageProvider& ksp) const noexcept override;

    KeyDerivFunc::Uptr
    CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                       keystore::IKeyStorageProvider& ksp) const noexcept override;

    BlockCipher::Uptr CreateBlockCipher(keystore::IKeyStorageProvider& ksp) const noexcept override;

    Mac::Uptr CreateMac(keystore::IKeyStorageProvider& ksp) const noexcept override;

    KeyWrapper::Uptr CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                                      keystore::IKeyStorageProvider& ksp) const noexcept override;

    Rng::Uptr CreateRng() const noexcept override;

    StreamCipher::Uptr
    CreateStreamCipher(keystore::IKeyStorageProvider& ksp) const noexcept override;

    HashFunc::Uptr CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                  keystore::IKeyStorageProvider& ksp) const noexcept override;

    AuthCipher::Uptr CreateAuthCipher(keystore::IKeyStorageProvider& ksp,
                                      ara::crypto::CryptoAlgId algId) const noexcept override;

    Signer::Uptr CreateSigner(keystore::IKeyStorageProvider& ksp,
                              ara::crypto::CryptoAlgId algId) const noexcept override;

    svc::crypto::providers::Verifier::Uptr
    CreateVerifier(keystore::IKeyStorageProvider& ksp,
                   ara::crypto::CryptoAlgId algId) const noexcept override;

    DecryptorPrivate::Uptr
    CreateDecryptorPrivate(keystore::IKeyStorageProvider& ksp) const noexcept override;

    EncryptorPublic::Uptr
    CreateEncryptorPublic(keystore::IKeyStorageProvider& ksp) const noexcept override;

    KeyEncapsulator::Uptr
    CreateKeyEncapsulator(keystore::IKeyStorageProvider& ksp) const noexcept override;

    KeyDecapsulator::Uptr
    CreateKeyDecapsulator(keystore::IKeyStorageProvider& ksp) const noexcept override;

    SigEncode::Uptr CreateSigEncode(keystore::IKeyStorageProvider& ksp) const noexcept override;

    MsgRecovery::Uptr CreateMsgRecovery(keystore::IKeyStorageProvider& ksp) const noexcept override;

    KeyAgree::Uptr CreateKeyAgree(keystore::IKeyStorageProvider& ksp) const noexcept override;
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
