
#include "ErrorHandlerHashFunctionCtx.hpp"
#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
static const core::ErrorDomain::SupportDataType kSecErrSupportDataType{0};

ErrorHandlerHashFunctionCtx::ErrorHandlerHashFunctionCtx(
    CryptoAlgId iAlgId,
    const std::shared_ptr<DigestServiceImpl>& digestService):
    ErrorHandlerCommon(iAlgId)
{
    m_DigestService = digestService;
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateFinish() const
{
    DEF_FUN_LOG

    if (!m_DigestService->getServiceData().isStarted())
    {
        LOG_ERROR("Error: Processing Not Started");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kProcessingNotStarted, kSecErrSupportDataType));
    }

    if (!m_DigestService->getServiceData().isUpdated())
    {
        LOG_ERROR("Error: Support Data Type");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kInvalidUsageOrder, kSecErrSupportDataType));
    }

    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart(ReadOnlyMemRegion iv) const
{
    DEF_FUN_LOG

    const auto expectedIvSize = m_DigestService->GetIvSize();

    if ((expectedIvSize == 0U) && (iv.size() != 0U))
    {
        LOG_ERROR("Error: Unsupported ");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kUnsupported, kSecErrSupportDataType));
    }

    if (expectedIvSize != iv.size())
    {
        LOG_ERROR("Error: Invalid input size");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kInvalidInputSize, kSecErrSupportDataType));
    }

    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart() const
{
    DEF_FUN_LOG

    const auto expectedIvSize = m_DigestService->GetIvSize();

    if (expectedIvSize != 0U)
    {
        LOG_ERROR("Error: Missing argument");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kMissingArgument, kSecErrSupportDataType));
    }

    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart(const SecretSeed& iv) const
{
    DEF_FUN_LOG

    const auto expectedIvSize = m_DigestService->GetIvSize();
    if ((expectedIvSize == 0U) && (iv.GetPayloadSize() != 0U))
    {
        LOG_ERROR("Error: Unsupported ");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kUnsupported, kSecErrSupportDataType));
    }

    if (expectedIvSize != iv.GetPayloadSize())
    {
        LOG_ERROR("Error: Invalid input size");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kInvalidInputSize, kSecErrSupportDataType));
    }

    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateUpdate() const
{
    DEF_FUN_LOG

    if (!m_DigestService->getServiceData().isStarted())
    {
        LOG_ERROR("Error: Processing Not Started ");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kProcessingNotStarted, kSecErrSupportDataType));
    }

    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateGetDigest() const
{
    DEF_FUN_LOG

    if (!m_DigestService->getServiceData().isFinished())
    {
        LOG_ERROR("Error: Processing Not Finished");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kProcessingNotFinished, kSecErrSupportDataType));
    }

    return core::Result<void>::FromValue();
}

} // namespace cryp
} // namespace crypto
} // namespace ara
