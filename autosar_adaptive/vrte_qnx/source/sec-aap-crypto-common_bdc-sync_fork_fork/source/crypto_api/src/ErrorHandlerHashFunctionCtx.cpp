/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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
ErrorHandlerHashFunctionCtx::ErrorHandlerHashFunctionCtx(CryptoAlgId iAlgId,
                                                         DigestServiceImpl& digestService):
    ErrorHandlerCommon(iAlgId),
    m_DigestService(digestService)
{
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateFinish() const
{
    if (!m_DigestService.getServiceData().isStarted())
    {
        LOG_ERROR << "Processing Not Started";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }

    if (!m_DigestService.getServiceData().isUpdated())
    {
        LOG_ERROR << "Update not called";
        return core::Result<void>::FromError(CryptoErrc::kInvalidUsageOrder);
    }

    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart(ReadOnlyMemRegion iv) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto expectedIvSize = m_DigestService.GetIvSize();

    if ((expectedIvSize == 0U) && (iv.size() != 0U))
    {
        LOG_ERROR << "current alg does not support IV";
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }

    if (expectedIvSize != iv.size())
    {
        LOG_ERROR << "invalid IV size for current alg";
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart() const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto expectedIvSize = m_DigestService.GetIvSize();

    if (expectedIvSize != 0U)
    {
        LOG_ERROR << "no argument expected";
        return core::Result<void>::FromError(CryptoErrc::kMissingArgument);
    }

    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart(const SecretSeed& iv) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto expectedIvSize = m_DigestService.GetIvSize();
    if ((expectedIvSize == 0U) && (iv.GetPayloadSize() != 0U))
    {
        LOG_ERROR << "current alg does not support IV";
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }

    if (expectedIvSize != iv.GetPayloadSize())
    {
        LOG_ERROR << "invalid IV size for current alg";
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateUpdate() const
{
    if (!m_DigestService.getServiceData().isStarted())
    {
        LOG_ERROR << "Processing Not Started";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }

    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateGetDigest() const
{
    if (!m_DigestService.getServiceData().isFinished())
    {
        LOG_ERROR << "Processing Not Finished";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotFinished);
    }
    return {};
}

core::Result<std::size_t>
ErrorHandlerHashFunctionCtx::ValidateHash(std::size_t truncationLength,
                                          ReadWriteMemRegion dataOut,
                                          core::Optional<ReadOnlyMemRegion> iv) const
{
    // check truncationLength only if not 0
    // if truncationLength == 0 => digest is generated but not written to output
    if (truncationLength != 0U)
    {
        const size_t bytesNeeded = ((truncationLength % 8U) == 0U) ? (truncationLength / 8U) :
                                                                     (truncationLength / 8U) + 1U;
        if (dataOut.size() < bytesNeeded)
        {
            LOG_ERROR << "kInsufficientCapacity: dataOut does not have sufficient capacity to hold "
                         "truncationLength";
            return core::Result<std::size_t>::FromError(CryptoErrc::kInsufficientCapacity);
        }
    }

    if (m_DigestService.IsIVNeeded)
    {
        if (!iv.has_value())
        {
            LOG_ERROR << "kMissingArgument: iv is expected but not provided";
            return core::Result<std::size_t>::FromError(CryptoErrc::kMissingArgument);
        }
        if (iv->size() != m_DigestService.GetIvSize())
        {
            LOG_ERROR << "kInvalidInputSize: iv has invalid size";
            return core::Result<std::size_t>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }
    else
    {
        if (iv.has_value())
        {
            LOG_ERROR << "kUnsupported: alg does not need an iv";
            return core::Result<std::size_t>::FromError(CryptoErrc::kUnsupported);
        }
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
