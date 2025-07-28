/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_RNG_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_RNG_HPP_

#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Random Number Generator interface
class Rng
{
public:
    using Uptr = std::unique_ptr<Rng>;

    virtual ~Rng() = default;

    /// Initialize the context
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Init() = 0;

    /// Deinitialize the context
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Free() = 0;

    /// Check if the global RNG is initialized
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc IsGlobalInitialized() = 0;

    /// Return an allocated buffer with a generated random sequence of the requested size
    /// @param[in] count number of random bytes to generate
    /// @param[out] out output buffer
    /// @param[in] outSize size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Generate(std::uint8_t* out, const size_t outSize) = 0;

    /// Set the internal state of the RNG using the provided seed
    /// @param[in] seed  a memory region with the seed value
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Seed(const ara::crypto::ReadOnlyMemRegion in) = 0;

    /// Set the internal state of the RNG using the provided seed
    /// @param[in] objId  ID of the seed object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Seed(const std::uint32_t objId) = 0;

    /// Set the internal state of the RNG using the provided key
    /// @param[in] objId  ID of the key object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t objId) = 0;

    /// Update the internal state of the RNG by mixing it with the provided additional entropy
    /// @param[in] in  a memory region with the additional entropy value
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc AddEntropy(const ara::crypto::ReadOnlyMemRegion in) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
