/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERSIGNERPRIVATECTX_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERSIGNERPRIVATECTX_HPP_

#include "DigestServiceImpl.hpp"
#include "ErrorHandlerCommon.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "SecretSeedImpl.hpp"
#include "ara/core/result.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for SignerPrivateCtx
class ErrorHandlerSignerPrivateCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor
    using ErrorHandlerCommon::ErrorHandlerCommon;

    /// @brief Validate call of SignerPrivateCtx::SignPrehashed()
    /// @param hash
    /// @param isKeySet
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kProcessingNotFinished
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    /// @error SecurityErrorDomain::Errc::kInvalidArgument

    core::Result<void> ValidateSignPrehashed(const HashFunctionCtx& hash, bool isKeySet) const;

    /// @brief Validate call of SignerPrivateCtx::Sign()
    /// @param emptyValue
    /// @param isKeySet
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    static core::Result<void> ValidateSign(bool emptyValue, bool isKeySet);

    /// @brief Validate call of SignerPrivateCtx::SignPrehashedValue()
    /// @param hashAlgId
    /// @param hashValueSize
    /// @param isKeySet
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kProcessingNotFinished
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    /// @error SecurityErrorDomain::Errc::kInvalidArgument
    core::Result<void>
    ValidateSignPrehashedValue(CryptoAlgId hashAlgId, size_t hashValueSize, bool isKeySet) const;

    /// @brief Validate call of SignerPrivateCtx::SetKey()
    /// @param keyUsage
    /// @param keyAlgId
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    /// @error SecurityErrorDomain::Errc::kIncompatibleArguments
    core::Result<void> ValidateSetKey(AllowedUsageFlags keyUsage, CryptoAlgId keyAlgId) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
