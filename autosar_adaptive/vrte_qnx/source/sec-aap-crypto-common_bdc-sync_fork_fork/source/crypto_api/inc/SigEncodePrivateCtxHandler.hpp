/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SIGENCODEPRIVATECTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SIGENCODEPRIVATECTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for SigEncodePrivateCtx
class SigEncodePrivateCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    using CryptoHandlerCommon ::CryptoHandlerCommon;
    /// @brif Sign and encode an input block.
    /// @param[in] in The input buffer
    /// @returns the output buffer
    core::Result<core::Vector<core::Byte>> sigEncode(ReadOnlyMemRegion in) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
