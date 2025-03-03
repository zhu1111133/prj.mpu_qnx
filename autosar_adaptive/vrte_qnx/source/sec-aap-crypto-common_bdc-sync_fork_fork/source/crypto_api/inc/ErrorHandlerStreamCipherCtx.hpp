/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERSTREAMCIPHERCTX_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERSTREAMCIPHERCTX_HPP_

#include "BlockServiceImpl.hpp"
#include "ErrorHandlerCommon.hpp"
#include "cryobj/secret_seed.h"
#include "cryobj/symmetric_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for StreamCipher
class ErrorHandlerStreamCipher : public ErrorHandlerCommon
{
public:
    /// @brief Constructor
    ErrorHandlerStreamCipher(CryptoAlgId algId, BlockServiceImpl& svc);

    /// @brief Validate call of StreamCipherCtx::Seek()
    /// @error SecurityErrorDomain::Errc::kUnsupported
    /// @error SecurityErrorDomain::Errc::kProcessingNotStarted
    /// @error SecurityErrorDomain::Errc::kBelowBoundary
    /// @error SecurityErrorDomain::Errc::kInvalidArgument
    core::Result<void> ValidateSeek(std::int64_t offset, bool fromBegin) const noexcept;

    /// @brief Validate call of StreamCipherCtx::ProcessBlocks()
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kProcessingNotStarted
    core::Result<core::Vector<core::Byte>>
    ValidateProcessBlocks(ReadOnlyMemRegion in) const noexcept;

    /// @brief Validate call of StreamCipherCtx::ProcessBytes()
    /// @error SecurityErrorDomain::Errc::kProcessingNotStarted
    core::Result<core::Vector<core::Byte>>
    ValidateProcessBytes(ReadOnlyMemRegion in) const noexcept;

    /// @brief Validate call of StreamCipherCtx::FinishBytes()
    /// @error SecurityErrorDomain::Errc::kProcessingNotStarted
    core::Result<core::Vector<core::Byte>> ValidateFinishBytes(ReadOnlyMemRegion in) const noexcept;

    /// @brief Validate call of StreamCipherCtx::SetKey()
    /// @error SecurityErrorDomain::Errc::kIncompatibleObject
    /// @error SecurityErrorDomain::Errc::kInvalidArgument
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    core::Result<void> ValidateSetKey(const SymmetricKey& key, CryptoTransform transform) noexcept;

    /// @brief Validate call of StreamCipherCtx::GetTransformation()
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    core::Result<CryptoTransform> ValidateGetTransformation() const noexcept;

    /// @brief Validate call of StreamCipherCtx::Start()
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kUnsupported
    core::Result<void> ValidateStart(ReadOnlyMemRegion iv) const noexcept;

    /// @brief Validate call of StreamCipherCtx::Start()
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kUnsupported
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    core::Result<void> ValidateStart(const SecretSeed& iv) const noexcept;

    /// Validate inputs passed to the SingleShot method
    core::Result<bool> ValidateSingleShot(ReadOnlyMemRegion dataIn,
                                          core::Optional<ReadOnlyMemRegion> iv, bool isAllowedFlagError) const;

private:
    /// @brief reference to BlockServiceImpl
    BlockServiceImpl& m_BlockService;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
