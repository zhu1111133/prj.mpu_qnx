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
class HashFunctionCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief HashFunctionCtxHandler ctor
    /// @param[in] conn
    HashFunctionCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Initialize the context and is sending the IV.
    /// @param[in] iv  Initialization Vector (IV) or "nonce" value
    /// @param[in] shaAlg  hash algorithm ID
    core::Result<void> hashInit(ReadOnlyMemRegion iv, CryptoAlgId shaAlg) const;

    /// @brief Initialize the context and is sending the Seed handle ID.
    /// @param[in] inId  handle ID of Secret Seed
    /// @param[in] shaAlg  hash algorithm ID
    core::Result<void> hashInitWithSeed(std::uint32_t inId, CryptoAlgId shaAlg) const;

    /// @brief Sends crypto object ID to update digest calculation.
    /// @param[in] keyId crypto object ID
    core::Result<void> hashUpdateWithKey(std::uint32_t keyId) const;

    /// @brief Sends hash update for the input message
    /// @param[in] in a byte value that is a part of input message
    core::Result<void> hashUpdate(ReadOnlyMemRegion in) const;

    /// @brief Sends finish of the message hash.
    core::Result<void> hashFinish() const;

    /// @brief Request the digest form crypto service
    /// @returns an output buffer of digest
    core::Result<core::Vector<core::Byte>> hashDigest(std::size_t offset) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
