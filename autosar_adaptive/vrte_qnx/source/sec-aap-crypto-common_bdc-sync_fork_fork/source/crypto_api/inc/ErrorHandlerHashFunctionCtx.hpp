/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERHASHFUNCTIONCTX_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERHASHFUNCTIONCTX_HPP_

#include "DigestServiceImpl.hpp"
#include "ErrorHandlerCommon.hpp"
#include "SecretSeedImpl.hpp"
#include "ara/core/result.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for HashFunctionCtx
class ErrorHandlerHashFunctionCtx : public ErrorHandlerCommon
{
public:
    /// @brief ErrorHandlerDecryptorPrivateCtx ctor
    /// @param algId
    /// @param digestService
    ErrorHandlerHashFunctionCtx(CryptoAlgId iAlgId, DigestServiceImpl& digestService);

    /// @brief Validate HashFunctionCtxImpl::Finish. Returns an error if Start and Update were not
    /// done.
    /// @error SecurityErrorDomain::Errc::kProcessingNotStarted
    /// @error SecurityErrorDomain::Errc::kInvalidUsageOrder
    core::Result<void> ValidateFinish() const;

    /// @brief Validate HashFunctionCtxImpl::Start. Returns an error if IV is not empty.
    /// @param[in] iv Initialization Vector (IV) or "nonce" value
    /// @error SecurityErrorDomain::Errc::kUnsupported
    core::Result<void> ValidateStart(ReadOnlyMemRegion iv) const;
    /// @brief Validate HashFunctionCtxImpl::Start.
    core::Result<void> ValidateStart() const;

    /// @brief Validate HashFunctionCtxImpl::Start. Returns an error if secret seed is valid by
    /// checking size.
    /// @param[in] iv secret seed crypto object
    /// @error SecurityErrorDomain::Errc::kUnsupported
    core::Result<void> ValidateStart(const SecretSeed& iv) const;

    /// @brief Validate HashFunctionCtxImpl::Update. Returns an error if Start was not called prior
    /// to Update  .
    /// @error SecurityErrorDomain::Errc::kProcessingNotStarted
    core::Result<void> ValidateUpdate() const;

    /// @brief Validate HashFunctionCtxImpl::GetDigest. Returns an error if Finish was not done.
    /// @error SecurityErrorDomain::Errc::kProcessingNotStarted
    core::Result<void> ValidateGetDigest() const;

    /// Validate HashFunctionCtxImpl::Hash
    core::Result<std::size_t> ValidateHash(std::size_t truncationLength,
                                           ReadWriteMemRegion dataOut,
                                           core::Optional<ReadOnlyMemRegion> iv) const;

private:
    /// @brief shared smart pointer to DigestServiceImpl
    DigestServiceImpl& m_DigestService;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
