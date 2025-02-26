/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERSIGENCODEPRIVATECTX_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERSIGENCODEPRIVATECTX_HPP_

#include "ErrorHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/crypto/cryp/cryobj/private_key.h"
#include "base_id_types.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for SigEncodePrivateCtx
class ErrorHandlerSigEncodePrivateCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor.
    ErrorHandlerSigEncodePrivateCtx(CryptoAlgId algId, ExtensionService& extSvc);

    /// @brief Validates the fair usage of key and key type in regards to the context.
    /// @param[in] key
    core::Result<void> ValidateSetKey(const PrivateKey& key) const;

    /// @brief Validates the SignAndEncode
    /// @param[in] in input buffer
    core::Result<core::Vector<core::Byte>> ValidateSignAndEncode(ReadOnlyMemRegion in) const;

private:
    /// @brief pointer to ExtensionServiceImpl
    ExtensionService& mExtSvc;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
