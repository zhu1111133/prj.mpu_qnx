/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYAGREE_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYAGREE_HPP_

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

/// Key Agreement interface
class KeyAgree
{
public:
    using Uptr = std::unique_ptr<KeyAgree>;

    virtual ~KeyAgree() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) = 0;

    /// Produce a common symmetric key via execution of the key-agreement algorithm between this
    /// private key and a public key of another side.
    /// @param[in] targetAlgId  identifier of the target symmetric algorithm
    /// @param[in] kdfAlgId  identifier of the KDF algorithm
    /// @param[in] allowedUsage  the allowed usage scope of the target key
    /// @param[in] salt  an optional salt value
    /// @param[in] otherKeyId  the public key of the other side of the Key-Agreement
    /// @param[in] kdfId  the ID of the Key Derivation Function ctx
    /// @param[out] coid  the unique identifier of the generated key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    AgreeKeyWithKdf(const ara::crypto::CryptoAlgId targetAlgId,
                    const ara::crypto::CryptoAlgId kdfAlgId,
                    const ara::crypto::AllowedUsageFlags allowedUsage,
                    const ara::crypto::ReadOnlyMemRegion salt,
                    const std::uint32_t otherKeyId,
                    const std::uint64_t kdfId,
                    ara::crypto::cryp::CryptoObject::COIdentifier& coid) = 0;

    /// Produce a common symmetric key via execution of the key-agreement algorithm between this
    /// private key and a public key of another side.
    /// @param[in] targetAlgId  identifier of the target symmetric algorithm
    /// @param[in] allowedUsage  the allowed usage scope of the target key
    /// @param[in] salt  an optional salt value
    /// @param[in] otherKeyId  the public key of the other side of the Key-Agreement
    /// @param[out] coid  the unique identifier of the generated key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    AgreeKey(const ara::crypto::CryptoAlgId targetAlgId,
             const ara::crypto::AllowedUsageFlags allowedUsage,
             const ara::crypto::ReadOnlyMemRegion salt,
             const std::uint32_t otherKeyId,
             ara::crypto::cryp::CryptoObject::COIdentifier& coid) = 0;

    /// Produce a common secret seed via execution of the key-agreement algorithm between this
    /// private key and a public key of another side.
    /// @param[in] otherKeyId  the public key of the other side of the Key-Agreement
    /// @param[in] seedAllowedUsage  the allowed usage scope of the target seed
    /// @param[out] seedId  the ID of the generated seed object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc AgreeSeed(const std::uint32_t otherKeyId,
                                              const ara::crypto::AllowedUsageFlags seedAllowedUsage,
                                              std::uint32_t& seedId) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
