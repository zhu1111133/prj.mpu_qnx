/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_MESSAGEAUTHNCODECTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_MESSAGEAUTHNCODECTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for MessageAuthnCodeCtx
class MessageAuthnCodeCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    using CryptoHandlerCommon ::CryptoHandlerCommon;

    /// @brief Sets the Initialization vector
    /// @param[in] reqID
    /// @param[in] iv buffer containing the IV
    /// @returns @c True if successful

    core::Result<void> setIV(const ipc::ReqID reqID, ReadOnlyMemRegion iv) const;

    /// @brief Update the digest calculation context by a new part of the message.
    /// @param[in] reqID
    /// @param[in] in  a part of the input message that should be processed
    /// @returns @c True if successful

    core::Result<void> update(const ipc::ReqID reqID, ReadOnlyMemRegion in) const;

    /// @brief Creates a signature
    /// @param[in] reqID
    /// @param[in] outSize
    /// @param[in] outCoid
    /// @returns @c True if successful
    core::Result<void> getSignature(const ipc::ReqID reqID,
                                    std::size_t& outSize,
                                    CryptoObject::COIdentifier& outCoid) const;

    /// @brief Get requested part of calculated digest to existing memory buffer.
    /// @param[in] offset
    core::Result<core::Vector<core::Byte>> digest(size_t offset) const;

    /// Verify MAC
    core::Result<bool> Verify(ReadOnlyMemRegion dataIn,
                              std::size_t truncationLength,
                              ReadOnlyMemRegion expectedMAC,
                              core::Optional<ReadOnlyMemRegion> iv) const noexcept;

    /// Generate MAC
    core::Result<std::size_t> Generate(ReadOnlyMemRegion dataIn,
                                       std::size_t truncationLength,
                                       ReadWriteMemRegion out,
                                       core::Optional<ReadOnlyMemRegion> iv) const noexcept;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
