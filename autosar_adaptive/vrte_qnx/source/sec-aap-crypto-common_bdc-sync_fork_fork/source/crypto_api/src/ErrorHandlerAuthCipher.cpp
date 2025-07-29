/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerAuthCipher.hpp"

#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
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

ErrorHandlerAuthCipher::ErrorHandlerAuthCipher(CryptoAlgId algId, DigestServiceImpl& digestService):
    ErrorHandlerCommon{algId},
    m_DigestService{digestService}
{
}

bool ErrorHandlerAuthCipher::isIvNeeded() const
{
    if ((m_AlgId == CtxAlgId::GCM_AES_128) || (m_AlgId == CtxAlgId::GCM_AES_192) ||
        (m_AlgId == CtxAlgId::GCM_AES_256))
    {
        return true;
    }

    return false;
}

core::Result<void> ErrorHandlerAuthCipher::ValidateGetTransformation() const
{
    if (!m_DigestService.getServiceData().isKeyAvailable())
    {
        LOG_ERROR << "Uninitialized Context";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateUpdateAssociatedData() const
{
    if (!m_DigestService.getServiceData().isStarted())
    {
        LOG_ERROR << "START not called before update processing";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    if (m_DigestService.getServiceData().isFinished())
    {
        LOG_ERROR << "Invalid Usage Order";
        return core::Result<void>::FromError(CryptoErrc::kInvalidUsageOrder);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateProcessConfidentialData() const
{
    if (!m_DigestService.getServiceData().isStarted())
    {
        LOG_ERROR << "START not called before update processing";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateProcessConfidentialDataVoid() const
{
    if (!m_DigestService.getServiceData().isStarted())
    {
        LOG_ERROR << "START not called before update processing";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateGetDigest() const
{
    if (!m_DigestService.getServiceData().isFinished())
    {
        LOG_ERROR << "FINISH not called before finish processing";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotFinished);
    }
    return {};
}

core::Result<bool> ErrorHandlerAuthCipher::ValidateCheck() const
{
    if (!m_DigestService.getServiceData().isFinished())
    {
        LOG_ERROR << "FINISH not called before finish processing";
        return core::Result<bool>::FromError(CryptoErrc::kProcessingNotFinished);
    }
    return {{}};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateSetKey(const SymmetricKey& key,
                                                          CryptoTransform transform) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        LOG_ERROR << "incompatible key(" << keyPrimitiveId->GetPrimitiveId() << ") and ctx("
                  << m_AlgId << ") alg ids";
        return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
    }

    if ((transform != CryptoTransform::kEncrypt) && (transform != CryptoTransform::kDecrypt))
    {
        LOG_ERROR << "Invalid crypto transform : " << static_cast<int>(transform);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    std::uint32_t checkUsage{kAllowDataEncryption};

    if (transform == CryptoTransform::kDecrypt)
    {
        checkUsage = kAllowDataDecryption;
    }

    if ((checkUsage & key.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "Usage Violation";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    m_DigestService.getServiceData().setAllowedFlags(checkUsage);
    m_DigestService.getServiceData().SetTransform(transform);

    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateStartSecretSeed(const SecretSeed& iv) const
{
    if (!m_DigestService.getServiceData().isKeyAvailable())
    {
        LOG_ERROR << "Uninitialized Context";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (isIvNeeded())
    {
        if (iv.GetPayloadSize() == 0U)
        {
            LOG_ERROR << "The provided data is insufficient, size:" << iv.GetPayloadSize();
            return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }
    else
    {
        if (iv.GetPayloadSize() != 0U)
        {
            LOG_ERROR << "The specified AlgId does not support an IV";
            return core::Result<void>::FromError(CryptoErrc::kUnsupported);
        }
    }
    if ((m_DigestService.getServiceData().getAllowedFlags() & iv.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "The allowed usage flags do not match the transformation direction set";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateStart(ReadOnlyMemRegion iv) const
{
    if (!m_DigestService.getServiceData().isKeyAvailable())
    {
        LOG_ERROR << "Uninitialized Context";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (isIvNeeded())
    {
        if (iv.empty())
        {
            LOG_ERROR << "The provided data is insufficient, size:" << iv.size();
            return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }
    else
    {
        if (!iv.empty())
        {
            LOG_ERROR << "The specified AlgId does not support an IV";
            return core::Result<void>::FromError(CryptoErrc::kUnsupported);
        }
    }
    return {};
}

core::Result<void>
ErrorHandlerAuthCipher::ValidateExpectedTag(core::Optional<ReadOnlyMemRegion> optionalTag)
{
    if (!optionalTag.has_value())
    {
        LOG_ERROR << "Expected Tag is null";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (static_cast<size_t>(api::utils::AES_BLOCK_SIZE_16) != optionalTag->size())
    {
        LOG_ERROR << "Wrong ExpectedTag size, size:" << optionalTag->size();
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    return {};
}

// RULECHECKER_comment(1, 6, check_max_parameters, "cannot reduced parameters", true)
core::Result<std::size_t>
ErrorHandlerAuthCipher::ValidateProcessSingleShot(ReadOnlyMemRegion dataIn,
                                                  ReadWriteMemRegion dataOut,
                                                  ReadWriteMemRegion macInOut,
                                                  core::Optional<ReadOnlyMemRegion> iv) noexcept
{
    if (!m_DigestService.getServiceData().isKeyAvailable())
    {
        LOG_ERROR << "Uninitialized Context";
        return core::Result<size_t>::FromError(CryptoErrc::kInvalidUsageOrder);
    }

    if (dataOut.size() < dataIn.size())
    {
        LOG_ERROR << "kInsufficientCapacity: dataOut does not have sufficient capacity to hold the "
                     "processed data";
        return core::Result<std::size_t>::FromError(CryptoErrc::kInsufficientCapacity);
    }

    if (m_DigestService.getServiceData().GetTransform() == CryptoTransform::kEncrypt)
    {
        if (macInOut.size() < m_DigestService.GetDigestSize())
        {
            LOG_ERROR
                << "kInsufficientCapacity: macInOut does not have sufficient capacity to hold "
                   "the computed MAC";
            return core::Result<std::size_t>::FromError(CryptoErrc::kInsufficientCapacity);
        }
    }
    else
    {
        if (macInOut.size() != m_DigestService.GetDigestSize())
        {
            LOG_ERROR << "kInvalidInputSize: macInOut has invalid size";
            return core::Result<std::size_t>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }

    if (isIvNeeded() && !iv.has_value())
    {
        LOG_ERROR << "kMissingArgument: iv is expected but not provided";
        return core::Result<std::size_t>::FromError(CryptoErrc::kMissingArgument);
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
