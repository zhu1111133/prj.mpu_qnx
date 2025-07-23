/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_VERIFIER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_VERIFIER_HPP_

#include <memory>

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Signature Verification Public key interface
class Verifier
{
public:
    using Uptr = std::unique_ptr<Verifier>;

    virtual ~Verifier() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) = 0;

    /// Verify signature BLOB by a directly provided hash or message value
    /// @param[in] value  the (pre-)hashed or direct message value that should be verified
    /// @param[in] signature  the signature BLOB for the verification
    /// @param[in] context  an optional user supplied "context"
    /// @param[out] result  true if verification was successful, false otherwise
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Verify(ara::crypto::ReadOnlyMemRegion value,
                                           ara::crypto::ReadOnlyMemRegion signature,
                                           ara::crypto::ReadOnlyMemRegion context,
                                           bool& result) const noexcept = 0;

    /// Verify signature by a digest value stored in the hash-function context
    /// @param[in] hashAlgId  hash function algorithm ID
    /// @param[in] hashValue  hash function value (resulting digest without any truncations)
    /// @param[in] signatureId  the signature object for verification
    /// @param[in] context  an optional user supplied "context"
    /// @param[out] result  true if verification was successful, false otherwise
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc VerifyPrehashed(ara::crypto::CryptoAlgId hashAlgId,
                                                    ara::crypto::ReadOnlyMemRegion hashValue,
                                                    std::uint32_t signatureId,
                                                    ara::crypto::ReadOnlyMemRegion context,
                                                    bool& result) const noexcept = 0;
    /// @brief Verify signature by a digest value stored in the hash-function context
    /// @param[in] hashFuncId  hash function to be used for hashing
    /// @param[in] signatureId  the signature object for the verification
    /// @param[in] context  an optional user supplied "context"
    /// @param[out] result  true if verification was successful, false otherwise
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc VerifyPrehashed(std::uint64_t hashFuncId,
                                                    std::uint32_t signatureId,
                                                    ara::crypto::ReadOnlyMemRegion context,
                                                    bool& result) const noexcept = 0;

    /// Verify signature by a digest value stored in the hash-function context
    /// @param[in] hashFn  hash function to be used for hashing
    /// @param[in] signature  the data BLOB to be verified
    /// @param[in] context  an optional user supplied "context"
    /// @param[out] result  true if verification was successful, false otherwise
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc VerifyPrehashed(std::uint64_t hashFuncId,
                                                    ara::crypto::ReadOnlyMemRegion signature,
                                                    ara::crypto::ReadOnlyMemRegion context,
                                                    bool& result) const noexcept = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
