/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYWRAPPER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYWRAPPER_HPP_

#include <memory>
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/crypto_object_uid.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Symmetric Key Wrap interface
class KeyWrapper
{
public:
    using Uptr = std::unique_ptr<KeyWrapper>;

    virtual ~KeyWrapper() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) = 0;

    /// Execute the "key wrap" operation for the provided key material
    /// @param[in] keyId  the ID of the key
    /// @param[out] out  the output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    WrapKeyMaterial(const std::uint32_t keyId, std::uint8_t* out, size_t& outSize) = 0;

    /// Execute the "key unwrap" operation for provided BLOB and produce a SecretSeed object
    /// @param[in] in  a memory region that contains the wrapped seed
    /// @param[in] algId  the target symmetric algorithm identifier
    /// @param[in] allowedUsage  allowed usage scope of the target seed
    /// @param[out] couid  the COUID of the seed
    /// @param[out] seedId  the ID of the created seed
    /// @param[out] seedSize  the actual size of the seed
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc UnwrapSeed(const ara::crypto::ReadOnlyMemRegion in,
                                               const ara::crypto::CryptoAlgId algId,
                                               const ara::crypto::AllowedUsageFlags allowedUsage,
                                               ara::crypto::CryptoObjectUid& couid,
                                               std::uint32_t& seedId,
                                               std::size_t& seedSize) = 0;

    /// Execute the "key unwrap" operation for provided BLOB and produce a Key object
    /// @param[in] in  a memory region that contains the wrapped key
    /// @param[in] algId  the target symmetric algorithm identifier
    /// @param[in] allowedUsage  allowed usage scope of the target key
    /// @param[out] couid  the COUID of the key
    /// @param[out] keyId  the ID of the created key
    /// @param[out] keySize  the actual size of the key
    /// @param[out] publicKeyId  the ID of the created public key(if found)
    /// @param[out] publicKeySize  the actual size of the public key(if found)
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc UnwrapKey(const ara::crypto::ReadOnlyMemRegion in,
                                              const ara::crypto::CryptoAlgId algId,
                                              const ara::crypto::AllowedUsageFlags allowedUsage,
                                              ara::crypto::CryptoObjectUid& couid,
                                              std::uint32_t& keyId,
                                              std::size_t& keySize) = 0;

    /// Execute the "key wrap" operation for provided data BLOB
    /// @param[in] in  a memory region that contains the data to be wrapped
    /// @param[out] out  the output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    WrapData(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) = 0;

    /// Execute the "key unwrap" operation for provided data BLOB
    /// @param[in] in  a memory region that contains the wrapped data
    /// @param[out] out  the output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    UnwrapData(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
