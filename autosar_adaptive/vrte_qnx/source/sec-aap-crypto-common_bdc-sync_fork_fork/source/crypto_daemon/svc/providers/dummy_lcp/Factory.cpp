/// @copyright  2017-2023 Robert DENSO Corporation. All rights reserved.

#include "Factory.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_lcp
{
CryptoProvider::Uptr
Factory::CreateCryptoProvider(ksp::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}
// coverity[autosar_cpp14_a8_4_11_violation] -> Stub implementation
KeyDerivFunc::Uptr Factory::CreateKeyDerivFunc(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                               ksp::IKeyStorageProvider& ksp,
                                               ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(dataWrapper);
    static_cast<void>(ksp);
    static_cast<void>(algId);
    return nullptr;
}

BlockCipher::Uptr Factory::CreateBlockCipher(ksp::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

Mac::Uptr Factory::CreateMac(ksp::IKeyStorageProvider& ksp,
                             ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);
    return nullptr;
}
// clang-format off
// coverity[autosar_cpp14_a8_4_11_violation] -> Stub implementation
KeyWrapper::Uptr Factory::CreateKeyWrapper(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                          ksp::IKeyStorageProvider& ksp) const noexcept
{
    // clang-format on
    static_cast<void>(dataWrapper);
    static_cast<void>(ksp);
    return nullptr;
}

Rng::Uptr Factory::CreateRng(ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(algId);
    return nullptr;
}

StreamCipher::Uptr Factory::CreateStreamCipher(ksp::IKeyStorageProvider& ksp,
                                               ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);
    return nullptr;
}

// coverity[autosar_cpp14_a8_4_11_violation] -> Stub implementation
HashFunc::Uptr Factory::CreateHashFunc(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                                       ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(dataWrapper);
    static_cast<void>(ksp);
    static_cast<void>(algId);
    return nullptr;
}

AuthCipher::Uptr Factory::CreateAuthCipher(ksp::IKeyStorageProvider& ksp,
                                           ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);
    return nullptr;
}

Signer::Uptr Factory::CreateSigner(ksp::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);
    return nullptr;
}

svc::crypto::providers::Verifier::Uptr
Factory::CreateVerifier(ksp::IKeyStorageProvider& ksp,
                        ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);
    return nullptr;
}

DecryptorPrivate::Uptr
Factory::CreateDecryptorPrivate(ksp::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

EncryptorPublic::Uptr
Factory::CreateEncryptorPublic(ksp::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

KeyEncapsulator::Uptr
Factory::CreateKeyEncapsulator(ksp::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

KeyDecapsulator::Uptr
Factory::CreateKeyDecapsulator(ksp::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

SigEncode::Uptr Factory::CreateSigEncode(ksp::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

MsgRecovery::Uptr Factory::CreateMsgRecovery(ksp::IKeyStorageProvider& ksp) const noexcept
{
    static_cast<void>(ksp);
    return nullptr;
}

KeyAgree::Uptr Factory::CreateKeyAgree(ksp::IKeyStorageProvider& ksp,
                                       ara::crypto::CryptoAlgId algId) const noexcept
{
    static_cast<void>(ksp);
    static_cast<void>(algId);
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

} // namespace dummy_lcp
} // namespace providers
} // namespace crypto
} // namespace svc
