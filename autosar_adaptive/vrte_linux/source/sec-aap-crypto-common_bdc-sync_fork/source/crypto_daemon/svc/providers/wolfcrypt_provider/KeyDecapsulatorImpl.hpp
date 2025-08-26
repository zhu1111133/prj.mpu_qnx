#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDECAPSULATORIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDECAPSULATORIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include "datastore/DataStore.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/KeyDecapsulator.hpp"
#include "providers/wolfcrypt_provider/DecryptorPrivateImpl.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class KeyDecapsulatorImpl final : public KeyDecapsulator
{
public:
    KeyDecapsulatorImpl(keystore::IKeyStorageProvider& ksp);
    ~KeyDecapsulatorImpl() override;

    KeyDecapsulatorImpl(const KeyDecapsulatorImpl&) = delete;
    KeyDecapsulatorImpl& operator=(const KeyDecapsulatorImpl&) = delete;

    KeyDecapsulatorImpl(KeyDecapsulatorImpl&&) = delete;
    KeyDecapsulatorImpl& operator=(KeyDecapsulatorImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyGuid) override;

    ara::crypto::CryptoErrc DecapsulateSeed(const std::uint8_t* in,
                                            const size_t inSize,
                                            std::uint32_t& oKeyId,
                                            size_t& outKeySize,
                                            ara::crypto::Guid& outGeneratorGuid,
                                            std::uint64_t& outVersionStamp) override;

    ara::crypto::CryptoErrc DecapsulateKey(const std::uint8_t* input,
                                           const size_t inputSize,
                                           std::uint64_t kdfId,
                                           ara::crypto::CryptoAlgId kekAlgId,
                                           ara::crypto::CryptoAlgId keyingDataAlgId,
                                           ara::crypto::AllowedUsageFlags allowedUsage,
                                           std::uint32_t& keyId,
                                           ara::crypto::Guid& keyGeneratorGuid,
                                           std::uint64_t& keyVersionStamp,
                                           size_t& keySize) override;

private:
    ara::crypto::CryptoErrc
    decapsulateSetMaterial(const std::uint8_t* in, const size_t inSize, std::uint32_t& oKeyId);

    ara::crypto::CryptoErrc decapsulateMaterial(const std::uint32_t kekId,
                                                const ara::crypto::CryptoAlgId keyingDataAlgId,
                                                const ara::crypto::AllowedUsageFlags allowedUsage,
                                                std::uint32_t& keyId,
                                                ara::crypto::Guid& keyGeneratorGuid,
                                                std::uint64_t& keyVersionStamp,
                                                size_t& keySize);

private:
    std::uint32_t mActivePrivKeyId{0U};

    std::vector<std::uint8_t> mEncCipherTxt{};

    DecryptorPrivateImpl mDecryptor;
    keystore::IKeyStorageProvider& mKsp;
};
} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDECAPSULATORIMPL_HPP_
