/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_SIGNER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_SIGNER_HPP_

#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Signature Private key interface
class Signer
{
public:
    using Uptr = std::unique_ptr<Signer>;

    virtual ~Signer() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) = 0;

    /// Sign a directly provided hash or message value
    /// @param[in] value  the (pre-)hashed or direct message value that should be signed
    /// @param[out] out  output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    Sign(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) = 0;

    /// Sign a provided digest value stored in the hash-function context
    /// @param[in] hashFuncId  the ID of the hash function context
    /// @param[out] signatureCoid  the unique id of the signature
    /// @param[out] signatureSize  the size of the signature
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    SignPreHashed(const std::uint64_t hashFuncId,
                  ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                  size_t& signatureSize) = 0;

    /// Sign a directly provided digest value and create the Signature object
    /// @param[in] in  the hash value
    /// @param[out] signatureCoid  the unique id of the signature
    /// @param[out] signatureSize  the size of the signature
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    SignPreHashedWithValue(const ara::crypto::ReadOnlyMemRegion in,
                           ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                           size_t& signatureSize) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
