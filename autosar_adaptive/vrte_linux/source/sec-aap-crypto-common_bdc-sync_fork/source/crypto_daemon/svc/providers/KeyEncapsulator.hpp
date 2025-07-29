#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYENCAPSULATOR_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYENCAPSULATOR_HPP_

#include <cstdint>
#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace providers
{
class KeyEncapsulator
{
public:
    using Uptr = std::unique_ptr<KeyEncapsulator>;

    KeyEncapsulator() = default;

    virtual ~KeyEncapsulator() = default;

    virtual ara::crypto::CryptoErrc Encapsulate(const std::size_t size,
                                                std::uint64_t kdfId,
                                                std::uint8_t* out,
                                                std::size_t& outLen) = 0;

    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) = 0;

    virtual ara::crypto::CryptoErrc AddKeyingData(const std::uint32_t keyGuid) = 0;

protected:

    KeyEncapsulator(const KeyEncapsulator&) = default;
    KeyEncapsulator& operator=(const KeyEncapsulator&) = default;
    KeyEncapsulator(KeyEncapsulator&&) = default;
    KeyEncapsulator& operator=(KeyEncapsulator&&) = default;
};
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SV_PROVIDERS_KEYENCAPSULATOR_H_
