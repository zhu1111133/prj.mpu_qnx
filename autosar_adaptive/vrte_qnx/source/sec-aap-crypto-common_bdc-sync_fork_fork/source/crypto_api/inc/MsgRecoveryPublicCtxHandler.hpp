/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_MSGRECOVERYPUBLICCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_MSGRECOVERYPUBLICCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for MsgRecoveryPublicCtx
class MsgRecoveryPublicCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Process an input block according to the cryptor configuration.
    /// @param[in] in  the input data block
    /// @returns  the output buffer
    core::Result<core::Vector<core::Byte>> msgRecovery(ReadOnlyMemRegion in) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
