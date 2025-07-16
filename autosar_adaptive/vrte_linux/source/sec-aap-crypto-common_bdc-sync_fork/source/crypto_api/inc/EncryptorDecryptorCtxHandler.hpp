#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ENCRYPTORDECRYPTORCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ENCRYPTORDECRYPTORCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class EncryptorDecryptorCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief EncryptorDecryptorCtxHandler ctor
    /// @param[in] conn
    EncryptorDecryptorCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Sends the input buffer to the back-end to be encrypted/decrypted
    /// @param[in] iReqID IPC request ID
    /// @param[in] in Input buffer
    /// @param[in] withPadding apply padding or not
    /// @returns encrypted/decrypted buffer
    core::Result<core::Vector<core::Byte>>
    encDec(const ipc::ReqID iReqID, ReadOnlyMemRegion in, bool withPadding) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
