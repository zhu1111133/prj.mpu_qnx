#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_MSGRECOVERYPUBLICCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_MSGRECOVERYPUBLICCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class MsgRecoveryPublicCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    MsgRecoveryPublicCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Process an input block according to the cryptor configuration.
    /// @param[in] in  the input data block
    /// @returns  the output buffer
    core::Result<core::Vector<core::Byte>> msgRecovery(ReadOnlyMemRegion in) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
