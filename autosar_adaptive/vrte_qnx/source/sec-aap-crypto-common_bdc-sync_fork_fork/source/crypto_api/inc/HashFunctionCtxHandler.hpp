/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_HASHFUNCTIONCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_HASHFUNCTIONCTXHANDLER_HPP_

#include "crypto_context.h"

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief Hash Function Context Handler component handles requests to backend
/// for methods used in HashFnctionCtx.
class HashFunctionCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief HashFunctionCtxHandler ctor
    /// @param[in] conn
    using CryptoHandlerCommon ::CryptoHandlerCommon;

    /// @brief Initialize the context and is sending the IV.
    /// @param[in] iv  Initialization Vector (IV) or "nonce" value
    core::Result<void> Start(ReadOnlyMemRegion iv) const;

    /// @brief Initialize the context and is sending the Seed handle ID.
    /// @param[in] inId  handle ID of Secret Seed
    core::Result<void> StartWithSeed(std::uint32_t inId) const;

    /// @brief Sends crypto object ID to update digest calculation.
    /// @param[in] keyId crypto object ID
    core::Result<void> UpdateWithKey(std::uint32_t keyId) const;

    /// @brief Sends hash update for the input message
    /// @param[in] in a byte value that is a part of input message
    core::Result<void> Update(ReadOnlyMemRegion in) const;

    /// @brief Sends finish of the message hash.
    core::Result<void> Finish() const;

    /// @brief Request the digest form crypto service
    /// @returns an output buffer of digest
    core::Result<core::Vector<core::Byte>> GetDigest(std::size_t offset) const;

    /// @brief Request the digest form crypto service
    /// @param[out] output digest buffer
    /// @returns number of bytes written to output
    core::Result<std::size_t> GetDigest(ReadWriteMemRegion output, std::size_t offset) const;

    /// @brief Initialize context, send the has to update and receives the digest from service
    /// @param[in] dataIn  a byte value that is a part of input message
    /// @param[in] truncationLength  Number of left-most bits to copy
    /// @param[out] dataOut an output buffer for storing the digest
    /// @param[in] iv  an optional Initialization Vector (IV) or "nonce" value
    ara::core::Result<std::size_t> Hash(ReadOnlyMemRegion dataIn,
                                        std::size_t truncationLength,
                                        ReadWriteMemRegion dataOut,
                                        core::Optional<ReadOnlyMemRegion> iv) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
