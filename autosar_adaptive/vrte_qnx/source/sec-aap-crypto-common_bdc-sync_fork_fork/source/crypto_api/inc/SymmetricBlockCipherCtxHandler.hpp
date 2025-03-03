/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICBLOCKCIPHERCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICBLOCKCIPHERCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for SymmetricBlockCipherCtx
class SymmetricBlockCipherCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Sends data to the back-end to be encrypted/decrypted
    /// @param in Buffer to be encrypted/decrypted
    core::Result<core::Vector<core::Byte>> ProcessBlocks(ReadOnlyMemRegion in) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
