#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_KEYENCAPSULATOR_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_KEYENCAPSULATOR_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/KeyEncapsulator.hpp"
#include "datastore/DataStore.hpp"
#include "EncryptorPublicImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class KeyEncapsulatorImpl final : public KeyEncapsulator
{
public:
    KeyEncapsulatorImpl(ksp::IKeyStorageProvider& ksp);

    ~KeyEncapsulatorImpl();

    ara::crypto::CryptoErrc Encapsulate(const std::size_t size,
                                        std::uint64_t kdfId,
                                        std::uint8_t* out,
                                        std::size_t& outLen) override;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t iKeyGuid) override;

    ara::crypto::CryptoErrc AddKeyingData(const std::uint32_t keyGuid) override;

private:
    ksp::IKeyStorageProvider& mKsp;
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SDK_PROVIDERS_KEYENCAPSULATOR_HPP_
