/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYENCAPSULATOR_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYENCAPSULATOR_HPP_

#include <cstdint>
#include <memory>

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Key Encapsulation Mechanism (KEM) interface
class KeyEncapsulator
{
public:
    using Uptr = std::unique_ptr<KeyEncapsulator>;

    virtual ~KeyEncapsulator() = default;

    /// Encapsulate the last set keying-data
    /// @param[in] kdfId  ID of a KDF, which should be used for the target KEK production
    /// @param[in] kekAlgId  an algorithm ID of the target KEK
    /// @param[out] out  the output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns the encapsulated data as a byte-vector
    virtual ara::crypto::CryptoErrc Encapsulate(const std::uint64_t kdfId,
                                                const ara::crypto::CryptoAlgId kekAlgId,
                                                std::uint8_t* out,
                                                std::size_t& outLen) = 0;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    /// @returns the encapsulated data as a byte-vector
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) = 0;

    /// Add the content to be encapsulated (payload).
    /// @param[in] keyId  the ID of the crypto object which contains the payload
    /// @returns the encapsulated data as a byte-vector
    virtual ara::crypto::CryptoErrc AddKeyingData(const std::uint32_t keyId) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SV_PROVIDERS_KEYENCAPSULATOR_H_
