/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERVERIFIERPUBLICCTX_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERVERIFIERPUBLICCTX_HPP_

#include "ErrorHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/crypto/cryp/cryobj/public_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for VerifierPublicCtx
class ErrorHandlerVerifierPublicCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor
    using ErrorHandlerCommon::ErrorHandlerCommon;

    /// @brief Validate call of VerifierPublicCtx::Verify()
    /// @param isInitialized
    /// @param value
    /// @param signature
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    core::Result<void> ValidateVerify(bool isInitialized,
                                      const core::Optional<size_t>& valueSize,
                                      size_t signatureSize) const;

    /// @brief Validate call of VerifierPublicCtx::VerifyPreHashed()
    /// @param hashFinished
    /// @param hashdId
    /// @error SecurityErrorDomain::Errc::kProcessingNotFinished
    /// @error SecurityErrorDomain::Errc::kInvalidArgument
    core::Result<void> ValidateVerifyPreHashed(bool hashFinished, std::uint64_t hashId) const;

    /// @brief Validate call of VerifierPublicCtx::VerifyPreHashedValue()
    /// @param hashId
    /// @param signatureId
    /// @error SecurityErrorDomain::Errc::kIncompatibleObject
    /// @error SecurityErrorDomain::Errc::kIncompatibleArguments
    core::Result<void> ValidateVerifyPreHashedValue(CryptoAlgId hashId, CryptoAlgId signatureId) const;

    /// @brief Validate call of VerifierPublicCtx::SetKey()
    /// @param isKeySet
    /// @errror SecurityErrorDomain::Errc::kRuntimeFault
    core::Result<void> ValidateSetKey(const PublicKey& key) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
