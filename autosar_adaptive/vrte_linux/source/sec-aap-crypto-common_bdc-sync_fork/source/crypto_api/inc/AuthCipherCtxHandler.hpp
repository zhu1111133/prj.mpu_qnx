#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_AUTHCIPHERCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_AUTHCIPHERCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/core/optional.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class AuthCipherCtxHandler final : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    AuthCipherCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Encrypt the message from input
    /// @param[in] in the input buffer containing the full message
    /// @returns an output buffer of the digest
    core::Result<core::Vector<core::Byte>> Encrypt(ReadOnlyMemRegion in) const;

    /// @brief Encrypt the message from input
    /// @param[in] inOut the input buffer containing the full message and out for digest
    core::Result<void> Encrypt(ReadWriteMemRegion inOut) const;

    /// @brief Decrypt the message from input
    /// @param[in] in the input buffer containing the full message
    /// @param[in] expectedTag pointer to expected tag
    /// @returns an output buffer
    core::Result<core::Vector<core::Byte>> Decrypt(ReadOnlyMemRegion in,
                                                   ReadOnlyMemRegion expectedTag) const;

    /// @brief Decrypt the message from input
    /// @param[inOut] in the input buffer containing the full message
    /// @param[expectedTag] pointer to expected tag
    core::Result<void> Decrypt(ReadWriteMemRegion inOut, ReadOnlyMemRegion expectedTag) const;

    /// @brief Retrieve the calculated digest.
    /// @returns an output buffer of digest
    core::Result<core::Vector<core::Byte>> GetDigest() const;

    /// @brief Initialize the context for a new data processing or generation (depending from the
    /// primitive).
    /// @param[in] iv optional Initialization Vector (IV) or "nonce" value
    /// @returns @c true if no failure in service
    core::Result<void> Start(ReadOnlyMemRegion iv) const;

    /// @brief Update the digest calculation by a new chunk of associated data.
    /// @param[in] in  a part of the input message that should be processed
    /// @returns @c true if no failure in service
    core::Result<void> Update(ReadOnlyMemRegion in) const;

    /// @brief Update the digest calculation by the specified RestrictedUseObject.
    /// @param[in] in  a part of the input message that should be processed
    /// @returns @c true if no failure in service
    core::Result<void> Update(std::uint8_t in) const;

private:
    /// @brief Handle request to crypto service
    /// @param[in] reqId  Request id
    /// @param[in] in  input buffer containing the message
    /// @returns @c true if no failure in service
    core::Result<void> handleRequest(const ipc::ReqID reqId, ReadOnlyMemRegion in) const;

    /// @brief Handle request to crypto service
    /// @param[in] reqId  Request id
    /// @param[in] in  an ID
    /// @returns @c true if no failure in service
    core::Result<void>
    handleRequest(const ipc::ReqID reqId, std::uint8_t in, ReadOnlyMemRegion expectedTag);

    /// @brief Encrypt/Decrypt request to crypto service
    /// @param[in] reqId  Request id
    /// @param[in] in  the input buffer containing the full message
    /// @param[in] expectedTag  expected tag(empty for encrypt)
    /// @returns an output buffer of the digest
    core::Result<core::Vector<core::Byte>>
    processRequest(ipc::ReqID reqId,
                   ReadOnlyMemRegion in,
                   core::Optional<ReadOnlyMemRegion> expectedTag) const;

    /// @brief Encrypt/Decrypt request to crypto service
    /// @param[in] reqId  Request id
    /// @param[in] inOut  the input buffer containing the full message and output digest
    /// @param[in] expectedTag  expected tag(empty for encrypt)
    core::Result<void> processRequest(ipc::ReqID reqId,
                                      ReadWriteMemRegion inOut,
                                      core::Optional<ReadOnlyMemRegion> expectedTag) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
