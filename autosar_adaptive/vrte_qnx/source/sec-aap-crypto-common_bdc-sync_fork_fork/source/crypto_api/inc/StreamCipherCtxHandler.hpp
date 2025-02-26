/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_STREAMCIPHERCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_STREAMCIPHERCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for StreamCipherCtX
class StreamCipherCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Send seek request to the back-end
    /// @param offset Offset from where to begin the seek request
    /// @param fromBegin Flag to start from the beginning or not
    core::Result<void> Seek(std::int64_t offset, bool fromBegin) const;

    /// @brief Send request to the back-end to encrypt/decrypt the memory block
    /// @param in Memory block to be encrypted/decrypted
    /// @param isFinish boolean to diferentiate between ProcessBlocks and Finish call
    core::Result<core::Vector<core::Byte>> ProcessBlocks(ReadOnlyMemRegion in, bool isFinish = false) const;

    /// @brief Send request to the back-end to set the IV
    /// @param iv IV material
    core::Result<void> Start(ReadOnlyMemRegion iv) const;

    /// @brief Single shot call used for encryption/decryption
    /// @param in input data to be decrypted
    /// @param out output buffer used to store the plain text/cipher text
    /// @param iV The initialization vector.Used as empty if nothing is provided.
    core::Result<std::size_t> ProcessSingleShot(ReadOnlyMemRegion dataIn,
                                                ReadWriteMemRegion dataOut,
                                                core::Optional<ReadOnlyMemRegion> iv) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
