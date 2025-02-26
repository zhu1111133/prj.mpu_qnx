#include "ErrorHandlerMessageAuthnCodeCtx.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerMessageAuthnCode::ErrorHandlerMessageAuthnCode(CryptoAlgId algId,
                                                           DigestServiceImpl& digestSvc):
    ErrorHandlerCommon{algId},
    mDigestSvc{digestSvc}
{
}

core::Result<void> ErrorHandlerMessageAuthnCode::ValidateStart(ReadOnlyMemRegion iv) const
{
    if (!mDigestSvc.IsKeyAvailable())
    {
        CLOG_ERROR("kUninitializedContext: key not available");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (!iv.empty() && !mDigestSvc.IsIVNeeded)
    {
        CLOG_ERROR("kUnsupported: Unsupported IV variation");
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    if (!mDigestSvc.IsValidIvSize(iv.size()))
    {
        CLOG_ERROR("kInvalidInputSize: Invalid input size");
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {};
}

core::Result<void> ErrorHandlerMessageAuthnCode::ValidateStart(const SecretSeed& iv) const
{
    if (!mDigestSvc.IsKeyAvailable())
    {
        CLOG_ERROR("kUninitializedContext: key not available");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if ((iv.GetPayloadSize() != 0U) && !mDigestSvc.IsIVNeeded)
    {
        CLOG_ERROR("kUnsupported: current algId doesn't need an IV but one was provided");
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    CLOG_INFO("iv.GetPayloadSize() = %lu", iv.GetPayloadSize());
    if ((iv.GetPayloadSize() < api::utils::GMAC_IV_SIZE) && mDigestSvc.IsIVNeeded)
    {
        CLOG_ERROR("kInvalidInputSize: iv size not supported");
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if ((mDigestSvc.GetAllowedUsage() & iv.GetAllowedUsage()) == 0U)
    {
        CLOG_ERROR("kUsageViolation: usage not allowed");
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }
    return {};
}

core::Result<void> ErrorHandlerMessageAuthnCode::ValidateUpdate() const
{
    if (!mDigestSvc.IsStarted())
    {
        CLOG_ERROR("kProcessingNotStarted: start not called");
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {};
}

core::Result<Signature::Uptrc> ErrorHandlerMessageAuthnCode::ValidateFinish() const
{
    if (!mDigestSvc.IsStarted())
    {
        CLOG_ERROR("kProcessingNotStarted: start not called");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kProcessingNotStarted);
    }

    if (!mDigestSvc.getServiceData().isUpdated())
    {
        CLOG_ERROR("kUsageViolation: update not called");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUsageViolation);
    }
    return {{}};
}

core::Result<core::Vector<core::Byte>> ErrorHandlerMessageAuthnCode::ValidateGetDigest() const
{
    if (!mDigestSvc.IsFinished())
    {
        CLOG_ERROR("kProcessingNotFinished: finish not called");
        return core::Result<core::Vector<core::Byte>>::FromError(
            CryptoErrc::kProcessingNotFinished);
    }

    if (0U == (mDigestSvc.GetAllowedUsage() & kAllowSignature))
    {
        CLOG_ERROR("kUsageViolation: usage not allowed");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUsageViolation);
    }
    return {{}};
}

core::Result<void> ErrorHandlerMessageAuthnCode::ValidateSetKey(const SymmetricKey& key,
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

    AllowedUsageFlags expectedUsage;

    if (transform == CryptoTransform::kMacGenerate)
    {
        expectedUsage = kAllowSignature;
    }
    else if (transform == CryptoTransform::kMacVerify)
    {
        expectedUsage = kAllowVerification;
    }
    else
    {
        CLOG_ERROR("kInvalidArgument: unsupported transformation: %d", static_cast<int>(transform));
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    mDigestSvc.getServiceData().setAllowedFlags(expectedUsage);

    if ((expectedUsage & key.GetAllowedUsage()) == 0U)
    {
        CLOG_ERROR("kUsageViolation: usage not allowed");
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    return {};
}

core::Result<bool> ErrorHandlerMessageAuthnCode::ValidateCheck(const Signature& expected) const
{
    if (!mDigestSvc.IsFinished())
    {
        CLOG_ERROR("kProcessingNotFinished: finish not called");
        return core::Result<bool>::FromError(CryptoErrc::kProcessingNotFinished);
    }
    if (m_AlgId != expected.GetCryptoPrimitiveId()->GetPrimitiveId())
    {
        CLOG_ERROR("kIncompatibleObject: different primitive ids");
        return core::Result<bool>::FromError(CryptoErrc::kIncompatibleObject);
    }

    return {true};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
