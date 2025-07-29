/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_MSGRECOVERY_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_MSGRECOVERY_HPP_

#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"

namespace svc
{
namespace crypto
{
namespace providers
{

/// Interface for asymmetric recovery of a short message and its signature verification (RSA-like).
class MsgRecovery
{
public:
    using Uptr = std::unique_ptr<MsgRecovery>;

    virtual ~MsgRecovery() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t id) = 0;

    /// Decode and verify the given input
    /// @param[in] in  input buffer
    /// @param[out] out  output buffer
    /// @param[in, out] outSize  the size of the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc DecodeAndVerify(const ara::crypto::ReadOnlyMemRegion in,
                                                    std::uint8_t* out,
                                                    size_t& outSize) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
