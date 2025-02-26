#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICBLOCKCIPHERCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICBLOCKCIPHERCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class SymmetricBlockCipherCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    SymmetricBlockCipherCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Sends data to the back-end to be encrypted/decrypted
    /// @param iReqID Request id for encryption/decryption
    /// @param in Buffer to be encrypted/decrypted
    core::Result<core::Vector<core::Byte>> encryptDecrypt(const ipc::ReqID iReqID,
                                                          ReadOnlyMemRegion in) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
