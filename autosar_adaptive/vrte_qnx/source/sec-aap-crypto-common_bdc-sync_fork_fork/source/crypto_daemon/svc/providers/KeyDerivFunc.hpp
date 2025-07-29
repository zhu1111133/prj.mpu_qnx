/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYDERIVFUNC_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYDERIVFUNC_HPP_

#include <cstddef>
#include <cstdint>
#include <memory>

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"
#include "ara/crypto/common/uuid.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Key Derivation Function interface
class KeyDerivFunc
{
public:
    using Uptr = std::unique_ptr<KeyDerivFunc>;

    virtual ~KeyDerivFunc() = default;

    /// Initialize this context
    /// @param[in] targetKeyId  ID of the target key
    /// @param[in] targetAlgId  the identifier of the target symmetric crypto algorithm
    /// @param[in] allowedUsage  bit-flags that define a list of allowed transformation types in
    /// which the target key may be used
    /// @param[in] ctxLabel  an optional application specific "context label"
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Init(const ara::crypto::CryptoAlgId targetAlgId,
                                         const std::size_t targetKeySize,
                                         const ara::crypto::AllowedUsageFlags targetAllowedUsage,
                                         const ara::crypto::ReadOnlyMemRegion ctxLabel) = 0;

    /// Add a salt value stored in a (non-secret) ReadOnlyMemRegion
    /// @param[in] salt  a salt value
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc AddSalt(const ara::crypto::ReadOnlyMemRegion salt) = 0;

    /// Add a secret salt value stored in a SecretSeed object
    /// @param[in] seedId  the ID of the seed object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc AddSecretSalt(const std::uint32_t seedId) = 0;

    /// Configure the number of iterations that will be applied by default.
    /// @param[in] iterations  the required number of iterations of the base function
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc ConfigIterations(const std::uint32_t iterations) = 0;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetSourceKeyMaterial(const std::uint32_t keyId) = 0;

    /// Derive a symmetric key from the provided key material and provided context configuration
    /// @param[in] isSession  the "session" attribute for the target key
    /// @param[in] isExportable  the exportability attribute for the target key
    /// @param[out] coid  the unique identifier of the generated key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Derive(const bool isSession,
                                           const bool isExportable,
                                           ara::crypto::cryp::CryptoObject::COIdentifier& coid) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
