#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_FACTORY_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_FACTORY_HPP_

#include "providers/Factory.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class Factory : public providers::Factory
{
public:
    CryptoProvider::Uptr
    CreateCryptoProvider(ksp::IKeyStorageProvider& ksp) const noexcept override;

    KeyDerivFunc::Uptr CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                          ksp::IKeyStorageProvider& ksp,
                                          ara::crypto::CryptoAlgId algId) const noexcept override;

    BlockCipher::Uptr CreateBlockCipher(ksp::IKeyStorageProvider& ksp) const noexcept override;

    Mac::Uptr CreateMac(ksp::IKeyStorageProvider& ksp,
                        ara::crypto::CryptoAlgId algId) const noexcept override;

    KeyWrapper::Uptr CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                                      ksp::IKeyStorageProvider& ksp) const noexcept override;

    Rng::Uptr CreateRng(ara::crypto::CryptoAlgId algId) const noexcept override;

    StreamCipher::Uptr CreateStreamCipher(ksp::IKeyStorageProvider& ksp,
                                          ara::crypto::CryptoAlgId algId) const noexcept override;

    HashFunc::Uptr CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                  ksp::IKeyStorageProvider& ksp,
                                  ara::crypto::CryptoAlgId algId) const noexcept override;

    AuthCipher::Uptr CreateAuthCipher(ksp::IKeyStorageProvider& ksp,
                                      ara::crypto::CryptoAlgId algId) const noexcept override;

    Signer::Uptr CreateSigner(ksp::IKeyStorageProvider& ksp,
                              ara::crypto::CryptoAlgId algId) const noexcept override;

    Verifier::Uptr CreateVerifier(ksp::IKeyStorageProvider& ksp,
                                  ara::crypto::CryptoAlgId algId) const noexcept override;

    DecryptorPrivate::Uptr
    CreateDecryptorPrivate(ksp::IKeyStorageProvider& ksp) const noexcept override;

    EncryptorPublic::Uptr
    CreateEncryptorPublic(ksp::IKeyStorageProvider& ksp) const noexcept override;

    KeyEncapsulator::Uptr
    CreateKeyEncapsulator(ksp::IKeyStorageProvider& ksp) const noexcept override;

    KeyDecapsulator::Uptr
    CreateKeyDecapsulator(ksp::IKeyStorageProvider& ksp) const noexcept override;

    SigEncode::Uptr CreateSigEncode(ksp::IKeyStorageProvider& ksp) const noexcept override;

    MsgRecovery::Uptr CreateMsgRecovery(ksp::IKeyStorageProvider& ksp) const noexcept override;

    KeyAgree::Uptr CreateKeyAgree(ksp::IKeyStorageProvider& ksp,
                                  ara::crypto::CryptoAlgId algId) const noexcept override;

    PersistentKeyStorage::Uptr CreatePersistentKeyStorage() const noexcept override;

    EphemeralKeyStorage::Uptr CreateEphemeralKeyStorage() const noexcept override;
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SDK_PROVIDERS_FACTORY_HPP_
