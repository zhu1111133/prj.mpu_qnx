/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYDECAPSULATOR_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYDECAPSULATOR_HPP_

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

/// Key Encapsulation Mechanism (KEM) interface
class KeyDecapsulator
{
public:
    using Uptr = std::unique_ptr<KeyDecapsulator>;

    virtual ~KeyDecapsulator() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) = 0;

    /// Decapsulate seed
    /// @param[in] in  a buffer with the encapsulated seed
    /// @param[out] objId  the ID of the created crypto object
    /// @param[out] objSize  the size of the created crypto object
    /// @param[out] objUid  the COUID of the created crypto object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc DecapsulateSeed(const ara::crypto::ReadOnlyMemRegion in,
                                                    std::uint32_t& objId,
                                                    size_t& objSize,
                                                    ara::crypto::CryptoObjectUid& objUid) = 0;

    /// Decapsulate the keying data to be used for subsequent processing
    /// @param[in] in  a buffer with the encapsulated key
    /// @param[in] kdfId  the ID of the key derivation function ctx
    /// @param[in] kekAlgId  algorithm ID of the KEK
    /// @param[in] keyingDataAlgId  algorithm ID of the returned symmetric key
    /// @param[in] allowedUsage  the allowed usage scope of the returned symmetric key object
    /// @param[out] objId  the ID of the created crypto object
    /// @param[out] objSize  the size of the created crypto object
    /// @param[out] objUid  the COUID of the created crypto object
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    DecapsulateKey(const ara::crypto::ReadOnlyMemRegion in,
                   const std::uint64_t kdfId,
                   const ara::crypto::CryptoAlgId kekAlgId,
                   const ara::crypto::CryptoAlgId keyingDataAlgId,
                   const ara::crypto::AllowedUsageFlags allowedUsage,
                   std::uint32_t& objId,
                   size_t& objSize,
                   ara::crypto::CryptoObjectUid& objUid) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
