/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_AUTHCIPHER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_AUTHCIPHER_HPP_

#include <cstdint>
#include <memory>

#include "ara/core/optional.h"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace providers
{
/// Authenticated Cipher interface
class AuthCipher
{
public:
    using Uptr = std::unique_ptr<AuthCipher>;

    virtual ~AuthCipher() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @param[in] transform  the transformation to be performed
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                           const ara::crypto::CryptoTransform transform) = 0;

    /// Encrypt the given input and return the result
    /// @param[in] in  the input buffer
    /// @param[out] out  the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Encrypt(const ara::crypto::ReadOnlyMemRegion in,
                                            ara::crypto::ReadWriteMemRegion out) = 0;

    /// Decrypt the given input and return the result
    /// @param[in] in  the input buffer
    /// @param[in] authTag  the auth tag buffer
    /// @param[out] out  the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Decrypt(const ara::crypto::ReadOnlyMemRegion in,
                                            const ara::crypto::ReadOnlyMemRegion authTag,
                                            ara::crypto::ReadWriteMemRegion out) = 0;

    /// Initialize the context with a new IV(Initialization Vector)
    /// @param[in] iv  the IV buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion iv) = 0;

    /// Initialize the context with a new IV(Initialization Vector)
    /// @param[in] objId  the ID of the IV CryptoObject
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Start(const std::uint32_t objId) = 0;

    /// Update the digest calculation by a new chunk of associated data
    /// @param[in] in  the input buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    UpdateAssociatedData(const ara::crypto::ReadOnlyMemRegion in) = 0;

    /// Update the digest calculation by a new chunk of associated data taken from a CryptoObject
    /// @param[in] objId  the ID of the CryptoObject
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc UpdateAssociatedData(const std::uint32_t objId) = 0;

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
    CompareTag(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result) = 0;

    /// @brief Single shot call used for decryption
    /// @param associatedData optional associated data
    /// @param iv The initialization vector.Used as empty if nothing is provided.
    /// @param inOut output buffer used to store the plain text
    /// @param authTag The digest tag
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    SingleShotDecrypt(const ara::crypto::ReadOnlyMemRegion associatedData,
                      const ara::crypto::ReadOnlyMemRegion iv,
                      const ara::crypto::ReadWriteMemRegion inOut,
                      const ara::crypto::ReadOnlyMemRegion authTag) = 0;

    /// @brief Single shot call used for encryption
    /// @param associatedData optional associated data
    /// @param iv The initialization vector.Used as empty if nothing is provided.
    /// @param inOut output buffer used to store the cipher text
    /// @param authTag Buffer to store the digest tag
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    SingleShotEncrypt(const ara::crypto::ReadOnlyMemRegion associatedData,
                      const ara::crypto::ReadOnlyMemRegion iv,
                      const ara::crypto::ReadWriteMemRegion inOut,
                      const ara::crypto::ReadWriteMemRegion authTag) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
