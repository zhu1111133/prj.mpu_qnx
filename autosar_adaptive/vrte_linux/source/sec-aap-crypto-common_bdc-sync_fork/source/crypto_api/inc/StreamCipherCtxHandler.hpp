#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_STREAMCIPHERCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_STREAMCIPHERCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class StreamCipherCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    StreamCipherCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Send seek request to the back-end
    /// @param iReqID Request id for the back-end
    /// @param offset Offset from where to begin the seek request
    /// @param fromBegin Flag to start from the beginning or not
    core::Result<void> seek(const ipc::ReqID iReqID, std::int64_t offset, bool fromBegin) const;

    /// @brief Send request to the back-end to encrypt/decrypt the memory block
    /// @param iReqID Request id for the back-end
    /// @param in Memory block to be encrypted/decrypted
    core::Result<core::Vector<core::Byte>> encryptDecrypt(const ipc::ReqID iReqID,
                                                          ReadOnlyMemRegion in) const;

    /// @brief Send request to the back-end to set the IV
    /// @param iReqID Request id for the back-end
    /// @param iv IV material
    core::Result<void> setIV(const ipc::ReqID iReqID, ReadOnlyMemRegion iv) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
