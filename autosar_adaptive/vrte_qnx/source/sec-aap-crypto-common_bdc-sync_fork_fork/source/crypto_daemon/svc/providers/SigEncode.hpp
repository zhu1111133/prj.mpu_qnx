/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_SIGENCODE_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_SIGENCODE_HPP_

#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Interface for asymmetric signature calculation and short message encoding (RSA-like).
class SigEncode
{
public:
    using Uptr = std::unique_ptr<SigEncode>;

    virtual ~SigEncode() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t id) = 0;

    /// Sign and encode the given input
    /// @param[in] in  input buffer
    /// @param[out] out  output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    SignAndEncode(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
