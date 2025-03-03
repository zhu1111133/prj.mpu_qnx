/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDECAPSULATORIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDECAPSULATORIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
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
    KeyDecapsulatorImpl(ksp::IKeyStorageProvider& ksp);
    ~KeyDecapsulatorImpl() override;

    KeyDecapsulatorImpl(const KeyDecapsulatorImpl&) = delete;
    KeyDecapsulatorImpl& operator=(const KeyDecapsulatorImpl&) = delete;

    KeyDecapsulatorImpl(KeyDecapsulatorImpl&&) = delete;
    KeyDecapsulatorImpl& operator=(KeyDecapsulatorImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) override;

    ara::crypto::CryptoErrc DecapsulateSeed(const ara::crypto::ReadOnlyMemRegion in,
                                            std::uint32_t& objId,
                                            size_t& objSize,
                                            ara::crypto::CryptoObjectUid& objUid) override;

    ara::crypto::CryptoErrc DecapsulateKey(const ara::crypto::ReadOnlyMemRegion in,
                                           const std::uint64_t kdfId,
                                           const ara::crypto::CryptoAlgId kekAlgId,
                                           const ara::crypto::CryptoAlgId keyingDataAlgId,
                                           const ara::crypto::AllowedUsageFlags allowedUsage,
                                           std::uint32_t& objId,
                                           size_t& objSize,
                                           ara::crypto::CryptoObjectUid& objUid) override;

private:
    ara::crypto::CryptoErrc decapsulateSetMaterial(const ara::crypto::ReadOnlyMemRegion in,
                                                   std::uint32_t& oKeyId);

    ara::crypto::CryptoErrc decapsulateMaterial(const std::uint32_t kekId,
                                                const ara::crypto::CryptoAlgId keyingDataAlgId,
                                                const ara::crypto::AllowedUsageFlags allowedUsage,
                                                std::uint32_t& keyId,
                                                size_t& keySize,
                                                ara::crypto::CryptoObjectUid& couid);

private:
    std::uint32_t mActivePrivKeyId{0U};

    std::vector<std::uint8_t> mEncCipherTxt{};

    DecryptorPrivateImpl mDecryptor;
    ksp::IKeyStorageProvider& mKsp;
};
} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDECAPSULATORIMPL_HPP_
