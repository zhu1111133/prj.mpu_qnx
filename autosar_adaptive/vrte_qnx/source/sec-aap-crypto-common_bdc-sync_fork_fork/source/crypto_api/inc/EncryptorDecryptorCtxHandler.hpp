/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ENCRYPTORDECRYPTORCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ENCRYPTORDECRYPTORCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests needed in Asymmetric Encryption - Decryption Context interface.
class EncryptorDecryptorCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief EncryptorDecryptorCtxHandler ctor
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Sends the input buffer to the back-end to be encrypted/decrypted
    /// @param[in] in Input buffer
    /// @param[in] withPadding apply padding or not
    /// @returns encrypted/decrypted buffer
    core::Result<core::Vector<core::Byte>> ProcessBlock(ReadOnlyMemRegion in,
                                                        bool withPadding) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
