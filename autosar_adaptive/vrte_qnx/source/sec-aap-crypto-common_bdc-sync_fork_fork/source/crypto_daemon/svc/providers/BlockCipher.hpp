/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_BLOCKCIPHER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_BLOCKCIPHER_HPP_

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

/// Symmetric Block Cipher interface
class BlockCipher
{
public:
    using Uptr = std::unique_ptr<BlockCipher>;

    virtual ~BlockCipher() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @param[in] transform  the transformation to be performed
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                           const ara::crypto::CryptoTransform transform) = 0;

    /// Process(encrypt/decrypt) blocks
    /// @param[in] in  the input buffer
    /// @param[out] out  the output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                  ara::crypto::ReadWriteMemRegion out) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
