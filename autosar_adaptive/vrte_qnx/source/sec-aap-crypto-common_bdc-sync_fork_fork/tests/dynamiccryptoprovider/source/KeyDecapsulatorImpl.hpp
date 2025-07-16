#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_KEYDECAPSULATORIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_KEYDECAPSULATORIMPL_HPP_

#include "DecryptorPrivateImpl.hpp"
#include "KeyDerivFuncImpl.hpp"
#include "datastore/DataStore.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/KeyDecapsulator.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class KeyDecapsulatorImpl final : public KeyDecapsulator
{
public:
    KeyDecapsulatorImpl(ksp::IKeyStorageProvider& ksp);
    ~KeyDecapsulatorImpl();

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) override;

    ara::crypto::CryptoErrc DecapsulateSeed(const ara::crypto::ReadOnlyMemRegion in,
                                            std::uint32_t& keyId,
                                            size_t& keySize,
                                            ara::crypto::CryptoObjectUid& couid) override;

    ara::crypto::CryptoErrc DecapsulateKey(const ara::crypto::ReadOnlyMemRegion in,
                                           const std::uint64_t kdfId,
                                           const ara::crypto::CryptoAlgId kekAlgId,
                                           const ara::crypto::CryptoAlgId keyingDataAlgId,
                                           const ara::crypto::AllowedUsageFlags allowedUsage,
                                           std::uint32_t& keyId,
                                           size_t& keySize,
                                           ara::crypto::CryptoObjectUid& couid) override;

private:
    ksp::IKeyStorageProvider& mKsp;
};
} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SDK_PROVIDERS_KEYDECAPSULATORIMPL_HPP_
