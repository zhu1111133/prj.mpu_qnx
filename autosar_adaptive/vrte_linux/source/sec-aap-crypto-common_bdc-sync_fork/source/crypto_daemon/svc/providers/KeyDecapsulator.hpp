#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYDECAPSULATOR_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYDECAPSULATOR_HPP_

#include <memory>

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "guid.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
class KeyDecapsulator
{
public:
    using Uptr = std::unique_ptr<KeyDecapsulator>;

    KeyDecapsulator() = default;

    virtual ~KeyDecapsulator() = default;

    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyGuid) = 0;

    virtual ara::crypto::CryptoErrc DecapsulateSeed(const std::uint8_t* in,
                                                    const size_t inSize,
                                                    std::uint32_t& oKeyId,
                                                    size_t& outKeySize,
                                                    ara::crypto::Guid& outGeneratorGuid,
                                                    std::uint64_t& outVersionStamp) = 0;

    virtual ara::crypto::CryptoErrc DecapsulateKey(const std::uint8_t* input,
                                                   const size_t inputSize,
                                                   std::uint64_t kdfId,
                                                   ara::crypto::CryptoAlgId kekAlgId,
                                                   ara::crypto::CryptoAlgId keyingDataAlgId,
                                                   ara::crypto::AllowedUsageFlags allowedUsage,
                                                   std::uint32_t& keyId,
                                                   ara::crypto::Guid& keyGeneratorGuid,
                                                   std::uint64_t& keyVersionStamp,
                                                   size_t& keySize) = 0;

protected:
    KeyDecapsulator(const KeyDecapsulator&) = default;
    KeyDecapsulator& operator=(const KeyDecapsulator&) = default;
    KeyDecapsulator(KeyDecapsulator&&) = default;
    KeyDecapsulator& operator=(KeyDecapsulator&&) = default;
};
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SV_PROVIDERS_KEYDECAPSULATOR_H_
