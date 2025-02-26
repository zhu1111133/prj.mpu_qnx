/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_STREAMCIPHER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_STREAMCIPHER_HPP_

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
/// Stream Cipher interface
class StreamCipher
{
public:
    using Uptr = std::unique_ptr<StreamCipher>;

    virtual ~StreamCipher() = default;

    /// Set a key to this context
    /// @param[in] keyId  the ID of the key
    /// @param[in] transform  the transformation to be performed
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                           const ara::crypto::CryptoTransform transform) = 0;

    /// Initialize the context for a new data stream processing
    /// @param[in] iv  the Initialization Vector (IV)
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion iv) = 0;

    /// Initialize the context for a new data stream processing
    /// @param[in] objId  the ID of the crypto object which holds the IV
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Start(const std::uint32_t objId) = 0;

    /// Set the position of the next byte within the stream of the encryption/decryption
    /// @param[in] offset  the offset value in bytes, relative to begin or current position in the
    /// stream
    /// @param[in] fromBegin  the starting point within the stream: from begin (if true) or from
    /// current position (if false)
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc Seek(const std::int64_t offset, const bool fromBegin) = 0;

    /// Process parts of the message aligned to the block-size boundary
    /// @param[in] in  input buffer
    /// @param[out] out  output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                  ara::crypto::ReadWriteMemRegion out) = 0;

    /// @brief Single shot call used for encryption/decryption
    /// @param dataIn input buffer used to store the data to be transformed (plain text/cipher text)
    /// @param inOut output buffer used to store the plain text/cipher text
    /// @param iv The initialization vector.Used as empty if nothing is provided.
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc
    ProcessSingleShot(const ara::crypto::ReadWriteMemRegion dataOut,
                      const ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) = 0;

    /// Process the message aligned to the block-size boundary
    /// @param[in] in  input buffer
    /// @param[out] out  output buffer
    /// @returns an error code indicating success(kNoError) or failure
    virtual ara::crypto::CryptoErrc FinishBlock(const ara::crypto::ReadOnlyMemRegion in,
                                                ara::crypto::ReadWriteMemRegion out) = 0;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
