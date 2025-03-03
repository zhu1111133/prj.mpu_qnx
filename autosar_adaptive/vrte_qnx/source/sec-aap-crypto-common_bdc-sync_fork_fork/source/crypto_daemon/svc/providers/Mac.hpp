/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_MAC_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_MAC_HPP_

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include <memory>

namespace svc
{
namespace crypto
{
namespace providers
{
/// Message Authentication Code interface
class Mac
{
public:
    using Uptr = std::unique_ptr<Mac>;

    virtual ~Mac() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @param[in] transform  the transformation to be performed
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t id,
                                           const ara::crypto::CryptoTransform transform) = 0;

    /// Initialize the context with a new IV(Initialization Vector)
    /// @param[in] iv  the IV buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion in) = 0;

    /// Initialize the context with a new IV(Initialization Vector)
    /// @param[in] objId  the ID of the IV CryptoObject
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Start(const std::uint32_t objId) = 0;

    /// Update the digest calculation by a new chunk of the message
    /// @param[in] in  the input buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Update(const ara::crypto::ReadOnlyMemRegion in) = 0;

    /// Update the digest calculation by a new chunk of the message taken from a CryptoObject
    /// @param[in] objId  the ID of the CryptoObject
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Update(const std::uint32_t objId) = 0;

    /// Finish the digest calculation and optionally produce the "signature" object
    /// @param[in] makeSignature  whether to produce the signature object or not
    /// @param[out] outSize  size of the signature
    /// @param[out] outCoid  the unique identifier of the signature
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    Finish(bool makeSignature,
           size_t& outSize,
           ara::crypto::cryp::CryptoObject::COIdentifier& outCoid) = 0;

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

    /// Executes one-shot MAC verification
    /// @param[in] dataIn The message to verify
    /// @param[in] truncationLength Number of left-most bits to compare
    /// @param[in] expectedMAC The expected MAC value of length @c truncationLength
    /// @param[in] iv Optional initialization vector
    /// @returns TRUE if MAC verification passed, otherwise FALSE
    virtual ara::core::Result<bool>
    Verify(ara::crypto::ReadOnlyMemRegion dataIn,
           std::size_t truncationLength,
           ara::crypto::ReadOnlyMemRegion expectedMAC,
           ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept = 0;

    /// Executes one-shot MAC generation
    /// @param[in] dataIn The message to authenticate
    /// @param[in] truncationLength Number of left-most bits to copy
    /// @param[out] out Output buffer to hold the first truncationLength bits of the computed MAC
    /// @param[in] iv Optional initialization vector
    /// @returns the number of Bytes written to the output buffer
    virtual ara::core::Result<std::size_t>
    Generate(ara::crypto::ReadOnlyMemRegion dataIn,
             std::size_t truncationLength,
             ara::crypto::ReadWriteMemRegion out,
             ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
