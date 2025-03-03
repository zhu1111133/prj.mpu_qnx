/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERBLOCKCIPHERCTX_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERBLOCKCIPHERCTX_HPP_

#include "CryptoServiceImpl.hpp"
#include "ErrorHandlerCommon.hpp"
#include "cryobj/secret_seed.h"
#include "cryobj/symmetric_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for BlockCipherCtx
class ErrorHandlerBlockCipherCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor
    ErrorHandlerBlockCipherCtx(CryptoAlgId algId, CryptoServiceImpl& cryptoService);

    /// @brief Validate call of BlockCipherCtx::SetKey()
    /// @error SecurityErrorDomain::Errc::kIncompatibleObject
    /// @error SecurityErrorDomain::Errc::kInvalidArgument
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    core::Result<void> ValidateSetKey(const SymmetricKey& key, CryptoTransform transform) noexcept;

    /// @brief Validate call of BlockCipherCtx::GetTransformation()
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    core::Result<CryptoTransform> ValidateGetTransformation() const noexcept;

    // @brief Validate call of BlockCipherCtx::ProcessBlocks()
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    core::Result<core::Vector<core::Byte>>
    ValidateProcessBlocks(ReadOnlyMemRegion in) const noexcept;

    // @brief Validate call of BlockCipherCtx::ProcessBlock()
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    core::Result<core::Vector<core::Byte>>
    ValidateProcessBlock(ReadOnlyMemRegion in, bool suppressPadding) const noexcept;

private:
    /// @brief data about type of algId (if true, it uses algId with padding)
    bool hasPaddingSpecified() const;
    /// @brief reference to CryptoServiceImpl
    CryptoServiceImpl& mCryptoService;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
