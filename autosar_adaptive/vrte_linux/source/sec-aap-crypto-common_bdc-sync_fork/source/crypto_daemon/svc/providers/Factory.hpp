#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_FACTORY_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_FACTORY_HPP_

#include "IpcCommonTypes.hpp"
#include "datastore/HashFunc.hpp"
#include "datastore/Kdf.hpp"
#include "datastore/KeyWrapper.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/AuthCipher.hpp"
#include "providers/BlockCipher.hpp"
#include "providers/CryptoProvider.hpp"
#include "providers/DecryptorPrivate.hpp"
#include "providers/EncryptorPublic.hpp"
#include "providers/HashFunc.hpp"
#include "providers/KeyAgree.hpp"
#include "providers/KeyDecapsulator.hpp"
#include "providers/KeyDerivFunc.hpp"
#include "providers/KeyEncapsulator.hpp"
#include "providers/KeyWrapper.hpp"
#include "providers/Mac.hpp"
#include "providers/MsgRecovery.hpp"
#include "providers/Rng.hpp"
#include "providers/SigEncode.hpp"
#include "providers/Signer.hpp"
#include "providers/StreamCipher.hpp"
#include "providers/Verifier.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
class Factory
{
public:
    Factory() = default;

    virtual ~Factory() = default;

    virtual CryptoProvider::Uptr
    CreateCryptoProvider(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual KeyDerivFunc::Uptr
    CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                       keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual BlockCipher::Uptr
    CreateBlockCipher(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual Mac::Uptr CreateMac(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual KeyWrapper::Uptr
    CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                     keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual Rng::Uptr CreateRng() const noexcept = 0;

    virtual StreamCipher::Uptr
    CreateStreamCipher(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual HashFunc::Uptr CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                          keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual AuthCipher::Uptr CreateAuthCipher(keystore::IKeyStorageProvider& ksp,
                                              ara::crypto::CryptoAlgId algId) const noexcept = 0;

    virtual Signer::Uptr CreateSigner(keystore::IKeyStorageProvider& ksp,
                                      ara::crypto::CryptoAlgId algId) const noexcept = 0;

    virtual svc::crypto::providers::Verifier::Uptr
    CreateVerifier(keystore::IKeyStorageProvider& ksp,
                   ara::crypto::CryptoAlgId algId) const noexcept = 0;

    virtual DecryptorPrivate::Uptr
    CreateDecryptorPrivate(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual EncryptorPublic::Uptr
    CreateEncryptorPublic(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual KeyEncapsulator::Uptr
    CreateKeyEncapsulator(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual KeyDecapsulator::Uptr
    CreateKeyDecapsulator(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual SigEncode::Uptr CreateSigEncode(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual MsgRecovery::Uptr
    CreateMsgRecovery(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

    virtual KeyAgree::Uptr CreateKeyAgree(keystore::IKeyStorageProvider& ksp) const noexcept = 0;

protected:
    Factory(const Factory&) = default;
    Factory& operator=(const Factory&) = default;
    Factory(Factory&&) = default;
    Factory& operator=(Factory&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
