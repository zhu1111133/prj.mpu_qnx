/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYENCAPSULATOR_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYENCAPSULATOR_HPP_

// IMPORTANT: always keep this header first
#include <wolfssl/options.h>

#include "datastore/DataStore.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/KeyEncapsulator.hpp"
#include "providers/wolfcrypt_provider/EncryptorPublicImpl.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"
#include "providers/wolfcrypt_provider/RngImpl.hpp"
#include "wolfssl/wolfcrypt/rsa.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class KeyEncapsulatorImpl final : public KeyEncapsulator
{
public:
    KeyEncapsulatorImpl(ksp::IKeyStorageProvider& ksp);
    ~KeyEncapsulatorImpl() override;

    KeyEncapsulatorImpl(const KeyEncapsulatorImpl&) = delete;
    KeyEncapsulatorImpl& operator=(const KeyEncapsulatorImpl&) = delete;

    KeyEncapsulatorImpl(KeyEncapsulatorImpl&&) = delete;
    KeyEncapsulatorImpl& operator=(KeyEncapsulatorImpl&&) = delete;

    ara::crypto::CryptoErrc Encapsulate(const std::uint64_t kdfId,
                                        const ara::crypto::CryptoAlgId kekAlgId,
                                        std::uint8_t* out,
                                        std::size_t& outLen) override;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) override;

    ara::crypto::CryptoErrc AddKeyingData(const std::uint32_t keyId) override;

private:
    ara::crypto::CryptoErrc
    encapsulateMaterial(std::uint8_t* out, const std::uint32_t iKeyGuid, size_t& outSize) const;

    ara::crypto::CryptoErrc encapsulateGenerateMaterial(const std::size_t iSize,
                                                        std::uint32_t& outId);

private:
    // generate random integer in the range [0, n-1], n is the modulo of the public key
    ara::crypto::CryptoErrc generateRandomInteger(const std::size_t size, std::uint8_t* out) const;

    EncryptorPublicImpl mEncryptor;

    ksp::IKeyStorageProvider& mKsp;

    std::uint32_t mActivePubKeyId{0U};

    std::vector<std::uint8_t> mEncCipherTxt{};

    std::uint32_t mKeyingDataId{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SVC_PROVIDERS_WOLF_SSL_KEYENCAPSULATOR_HPP_
