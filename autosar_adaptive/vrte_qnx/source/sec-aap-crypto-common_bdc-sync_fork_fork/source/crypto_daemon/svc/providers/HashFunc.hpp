/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_HASHFUNC_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_HASHFUNC_HPP_

#include <cstddef>
#include <cstdint>
#include <memory>

#include <ara/core/result.h>
#include <ara/crypto/common/crypto_error_domain.h>
#include <ara/crypto/common/mem_region.h>

namespace svc
{
namespace crypto
{
namespace providers
{
/// Hash function interface
class HashFunc
{
public:
    using Uptr = std::unique_ptr<HashFunc>;

    virtual ~HashFunc() = default;

    /// Initialize the context for a new data stream processing
    /// @param[in] in  the input buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion in) = 0;

    /// Initialize the context for a new data stream processing
    /// @param[in] id  the ID of the seed object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Start(const std::uint32_t id) = 0;

    /// Update the digest calculation context by a new part of the message
    /// @param[in] in  the input buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Update(const ara::crypto::ReadOnlyMemRegion in) = 0;

    /// Update the digest calculation context by a new part of the message
    /// @param[in] id  the ID of the crypto object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Update(const std::uint32_t id) = 0;

    /// Finish the digest calculation
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Finish() = 0;

    /// Get the calculated digest
    /// @param[out] out  the output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) = 0;

    /// Compare the calculated digest against an expected value
    /// @param[in] in  the input buffer
    /// @param[out] result  the result of the comparison
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result) = 0;

    /// Calculate hash digest in a single call
    /// @param[in] dataIn  The message to hash
    /// @param[in] truncationLength  Number of left-most bits to copy
    /// @param[out] dataOut  Output buffer to hold the processed data
    /// @param[in] iv  Optional initialization vector
    /// @returns the number of Bytes written to the output buffer
    virtual ara::core::Result<std::size_t>
    Hash(ara::crypto::ReadOnlyMemRegion dataIn,
         std::size_t truncationLength,
         ara::crypto::ReadWriteMemRegion dataOut,
         ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
