#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_RNG_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_RNG_HPP_

#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace providers
{
class Rng
{
public:
    using Uptr = std::unique_ptr<Rng>;

    Rng() = default;

    virtual ~Rng() = default;

    virtual ara::crypto::CryptoErrc Init() = 0;
    virtual ara::crypto::CryptoErrc IsGlobalInitialized() = 0;

    virtual ara::crypto::CryptoErrc
    Generate(std::uint8_t* out, size_t outSize, std::uint64_t iAlgId) = 0;

    virtual ara::crypto::CryptoErrc Free() = 0;
    virtual ara::crypto::CryptoErrc Seed(const std::uint8_t* in, const size_t inSize) = 0;
    virtual ara::crypto::CryptoErrc Seed(const std::uint32_t iSeedGuid) = 0;
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t iKeyGuid) = 0;
    virtual ara::crypto::CryptoErrc AddEntropy(const std::uint8_t* in, const size_t inSize) = 0;

protected:
    Rng(const Rng&) = default;
    Rng& operator=(const Rng&) = default;
    Rng(Rng&&) = default;
    Rng& operator=(Rng&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
