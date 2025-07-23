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
ErrorHandlerAuthCipher::ErrorHandlerAuthCipher(
    CryptoAlgId algId,
    const std::shared_ptr<DigestServiceImpl>& digestService):
    ErrorHandlerCommon(algId)
{
    m_DigestService = digestService;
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
    if (!m_DigestService->getServiceData().isKeyAvailable())
    {
        CLOG_ERROR("Error: Uninitialized Context");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateUpdateAssociatedData() const
{
    if (!m_DigestService->getServiceData().isStarted())
    {
        CLOG_ERROR("START not called before update processing");
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    if (m_DigestService->getServiceData().isFinished())
    {
        CLOG_ERROR("Error: Invalid Usage Order");
        return core::Result<void>::FromError(CryptoErrc::kInvalidUsageOrder);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateProcessConfidentialData() const
{
    if (!m_DigestService->getServiceData().isStarted())
    {
        CLOG_ERROR("START not called before update processing");
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateProcessConfidentialDataVoid() const
{
    if (!m_DigestService->getServiceData().isStarted())
    {
        CLOG_ERROR("START not called before update processing");
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateGetDigest() const
{
    if (!m_DigestService->getServiceData().isFinished())
    {
        CLOG_ERROR("FINISH not called before finish processing");
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotFinished);
    }
    return {};
}

core::Result<bool> ErrorHandlerAuthCipher::ValidateCheck() const
{
    if (!m_DigestService->getServiceData().isFinished())
    {
        CLOG_ERROR("FINISHED not called before finish processing ");
        return core::Result<bool>::FromError(CryptoErrc::kProcessingNotFinished);
    }
    return {{}};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateSetKey(const SymmetricKey& key,
                                                          CryptoTransform transform) const
{
    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        CLOG_ERROR("kIncompatibleObject: incompatible key(%lu) and ctx(%lu) alg ids",
                   keyPrimitiveId->GetPrimitiveId(),
                   m_AlgId);
        return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
    }

    std::uint32_t checkUsage = kAllowPrototypedOnly;

    if (transform == CryptoTransform::kEncrypt)
    {
        checkUsage = kAllowDataEncryption;
    }
    else if (transform == CryptoTransform::kDecrypt)
    {
        checkUsage = kAllowDataDecryption;
    }
    else
    {
        CLOG_ERROR("invalid crypto transform");
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if ((checkUsage & key.GetAllowedUsage()) == 0U)
    {
        CLOG_ERROR("Usage Violation");
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    m_DigestService->getServiceData().setAllowedFlags(checkUsage);

    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateStartSecretSeed(const SecretSeed& iv) const
{
    if (!m_DigestService->getServiceData().isKeyAvailable())
    {
        CLOG_ERROR("Error: Uninitialized Context");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (isIvNeeded())
    {
        if (iv.GetPayloadSize() == 0U)
        {
            CLOG_ERROR("The provided data is insufficient. IV size: %zu", iv.GetPayloadSize());
            return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }
    else
    {
        if (iv.GetPayloadSize() != 0U)
        {
            CLOG_ERROR("The specified AlgId does not support an IV.");
            return core::Result<void>::FromError(CryptoErrc::kUnsupported);
        }
    }
    if ((m_DigestService->getServiceData().getAllowedFlags() & iv.GetAllowedUsage()) == 0U)
    {
        CLOG_ERROR("The allowed usage flags do not match the transformation direction set.");
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }
    return {};
}

core::Result<void> ErrorHandlerAuthCipher::ValidateStart(ReadOnlyMemRegion iv) const
{
    if (!m_DigestService->getServiceData().isKeyAvailable())
    {
        CLOG_ERROR("Error: Uninitialized Context");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (isIvNeeded())
    {
        if (iv.empty())
        {
            CLOG_ERROR("The provided data is insufficient. IV size: %zu", iv.size());
            return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }
    else
    {
        if (!iv.empty())
        {
            CLOG_ERROR("Error: The specified AlgId does not support an IV.");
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
        CLOG_ERROR("Expected Tag is null.");
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (static_cast<size_t>(api::utils::AES_BLOCK_SIZE_16) != optionalTag->size())
    {
        CLOG_ERROR("Wrong ExpectedTag size. ExpectedTag size: %zu", optionalTag->size());
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
