/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERMSGRECOVERYPUBLICCTX_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERMSGRECOVERYPUBLICCTX_HPP_

#include "ErrorHandlerCommon.hpp"
#include "ExtensionServiceImpl.hpp"
#include "SecretSeedImpl.hpp"
#include "ara/core/result.h"
#include "cryobj/public_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for MsgRecoveryPublicCtx
class ErrorHandlerMsgRecoveryPublicCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor
    ErrorHandlerMsgRecoveryPublicCtx(CryptoAlgId algId, const ExtensionServiceImpl& extensionSvc);

    /// @brief Validates the option to set a key to be used by the context.
    /// @param[in] key to be checked
    core::Result<void> ValidateSetKey(const PublicKey& key) const;

    /// @brief Validates the option of processing the input block.
    core::Result<core::Vector<core::Byte>> ValidateDecodeAndVerify(std::size_t sigSz) const;

private:
    /// @brief reference to ExtensionServiceImpl
    const ExtensionServiceImpl& mExtensionSvc;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
