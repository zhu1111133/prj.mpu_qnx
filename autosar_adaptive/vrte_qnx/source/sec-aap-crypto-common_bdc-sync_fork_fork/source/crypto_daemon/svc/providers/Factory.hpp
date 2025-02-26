/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
#include "providers/EphemeralKeyStorage.hpp"
#include "providers/HashFunc.hpp"
#include "providers/KeyAgree.hpp"
#include "providers/KeyDecapsulator.hpp"
#include "providers/KeyDerivFunc.hpp"
#include "providers/KeyEncapsulator.hpp"
#include "providers/KeyWrapper.hpp"
#include "providers/Mac.hpp"
#include "providers/MsgRecovery.hpp"
#include "providers/PersistentKeyStorage.hpp"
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

/// Provides methods for creating instances of all possible interfaces implemented by the provider
class Factory
{
public:
    virtual ~Factory() = default;

    /// Create a CryptoProvider instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual CryptoProvider::Uptr
    CreateCryptoProvider(ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a KeyDerivFunc instance
    /// @param[in] dataWrapper pointer to the DataWrapper where to store shared data
    /// @param[in] ksp KeyStorageProvider instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual KeyDerivFunc::Uptr
    CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                       ksp::IKeyStorageProvider& ksp,
                       ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a BlockCipher instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual BlockCipher::Uptr
    CreateBlockCipher(ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a Mac instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual Mac::Uptr CreateMac(ksp::IKeyStorageProvider& ksp,
                                ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a KeyWrapper instance
    /// @param[in] dataWrapper pointer to the DataWrapper where to store shared data
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual KeyWrapper::Uptr
    CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                     ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a Rng instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual Rng::Uptr CreateRng(ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a StreamCipher instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual StreamCipher::Uptr
    CreateStreamCipher(ksp::IKeyStorageProvider& ksp,
                       ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a HashFunc instance
    /// @param[in] dataWrapper pointer to the DataWrapper where to store shared data
    /// @param[in] ksp KeyStorageProvider instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual HashFunc::Uptr CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                          ksp::IKeyStorageProvider& ksp,
                                          ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a AuthCipher instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual AuthCipher::Uptr CreateAuthCipher(ksp::IKeyStorageProvider& ksp,
                                              ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a Signer instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual Signer::Uptr CreateSigner(ksp::IKeyStorageProvider& ksp,
                                      ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a Verifier instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual Verifier::Uptr CreateVerifier(ksp::IKeyStorageProvider& ksp,
                                          ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a DecryptorPrivate instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual DecryptorPrivate::Uptr
    CreateDecryptorPrivate(ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a EncryptorPublic instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual EncryptorPublic::Uptr
    CreateEncryptorPublic(ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a KeyEncapsulator instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual KeyEncapsulator::Uptr
    CreateKeyEncapsulator(ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a KeyDecapsulator instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual KeyDecapsulator::Uptr
    CreateKeyDecapsulator(ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a SigEncode instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual SigEncode::Uptr CreateSigEncode(ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a MsgRecovery instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @returns valid instance or nullptr in case of error
    virtual MsgRecovery::Uptr
    CreateMsgRecovery(ksp::IKeyStorageProvider& ksp) const noexcept = 0;

    /// Create a KeyAgree instance
    /// @param[in] ksp KeyStorageProvider instance
    /// @param[in] algId the algorithm ID of this context
    /// @returns valid instance or nullptr in case of error
    virtual KeyAgree::Uptr CreateKeyAgree(ksp::IKeyStorageProvider& ksp,
                                          ara::crypto::CryptoAlgId algId) const noexcept = 0;

    /// Create a PersistentKeyStorage instance
    /// @returns valid instance or nullptr in case of error
    virtual PersistentKeyStorage::Uptr CreatePersistentKeyStorage() const noexcept = 0;

    /// Create a EphemeralKeyStorage instance
    /// @returns valid instance or nullptr in case of error
    virtual EphemeralKeyStorage::Uptr CreateEphemeralKeyStorage() const noexcept = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
