#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_MESSAGEAUTHNCODECTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_MESSAGEAUTHNCODECTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class MessageAuthnCodeCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    MessageAuthnCodeCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Sets the Initialization vector
    /// @param[in] iReqID
    /// @param[in] iv buffer containing the IV
    /// @returns @c True if successful

    core::Result<void> setIV(const ipc::ReqID iReqID, ReadOnlyMemRegion iv) const;

    /// @brief Update the digest calculation context by a new part of the message.
    /// @param[in] iReqID
    /// @param[in] in  a part of the input message that should be processed
    /// @returns @c True if successful

    core::Result<void> update(const ipc::ReqID iReqID, ReadOnlyMemRegion in) const;

    /// @brief Creates a signature
    /// @param[in] iReqID
    /// @param[in] keyId
    /// @param[in] oGuidSize
    /// @param[in] generator
    /// @param[in] version
    /// @returns @c True if successful
    core::Result<void> getSignature(const ipc::ReqID iReqID,
                                    std::uint32_t& keyId,
                                    std::size_t& oGuidSize,
                                    ara::crypto::Guid& generator,
                                    std::uint64_t& version) const;

    /// @brief Get requested part of calculated digest to existing memory buffer.
    /// @param[in] iReqID
    core::Result<core::Vector<core::Byte>> digest(const ipc::ReqID iReqID) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
