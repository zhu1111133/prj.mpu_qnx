/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_DECRYPTORPRIVATE_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_DECRYPTORPRIVATE_HPP_

#include <cstdint>
#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Asymmetric Decryption interface
class DecryptorPrivate
{
public:
    using Uptr = std::unique_ptr<DecryptorPrivate>;

    virtual ~DecryptorPrivate() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) = 0;

    /// Decrypt a block
    /// @param[in] in  the input buffer
    /// @param[out] out  the output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    ProcessBlock(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) = 0;

    /// Decrypt a block without padding
    /// @param[in] in  the input buffer
    /// @param[out] out  the output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                               std::uint8_t* out,
                               size_t& outSize) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
