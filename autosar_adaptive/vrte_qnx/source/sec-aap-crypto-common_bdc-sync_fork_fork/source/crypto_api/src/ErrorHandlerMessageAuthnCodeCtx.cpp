/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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
        LOG_ERROR << "kUninitializedContext: key not available";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (!iv.empty() && !mDigestSvc.IsIVNeeded)
    {
        LOG_ERROR << "kUnsupported: Unsupported IV variation";
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    if (!mDigestSvc.IsValidIvSize(iv.size()))
    {
        LOG_ERROR << "kInvalidInputSize: Invalid input size";
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {};
}

core::Result<void> ErrorHandlerMessageAuthnCode::ValidateStart(const SecretSeed& iv) const
{
    const size_t gmacIvSize{12U};

    if (!mDigestSvc.IsKeyAvailable())
    {
        LOG_ERROR << "kUninitializedContext: key not available";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if ((iv.GetPayloadSize() != 0U) && !mDigestSvc.IsIVNeeded)
    {
        LOG_ERROR << "kUnsupported: current algId doesn't need an IV but one was provided";
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    LOG_DEBUG << "iv.GetPayloadSize():" << iv.GetPayloadSize();
    if ((iv.GetPayloadSize() < gmacIvSize) && mDigestSvc.IsIVNeeded)
    {
        LOG_ERROR << "kInvalidInputSize: iv size not supported";
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if ((mDigestSvc.GetAllowedUsage() & iv.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "kUsageViolation: usage not allowed";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }
    return {};
}

core::Result<void> ErrorHandlerMessageAuthnCode::ValidateUpdate() const
{
    if (!mDigestSvc.IsStarted())
    {
        LOG_ERROR << "kProcessingNotStarted: start not called";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {};
}

core::Result<Signature::Uptrc> ErrorHandlerMessageAuthnCode::ValidateFinish() const
{
    if (!mDigestSvc.IsStarted())
    {
        LOG_ERROR << "kProcessingNotStarted: start not called";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kProcessingNotStarted);
    }

    if (!mDigestSvc.getServiceData().isUpdated())
    {
        LOG_ERROR << "kUsageViolation: update not called";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUsageViolation);
    }
    return {{}};
}

core::Result<core::Vector<core::Byte>> ErrorHandlerMessageAuthnCode::ValidateGetDigest() const
{
    if (!mDigestSvc.IsFinished())
    {
        LOG_ERROR << "kProcessingNotFinished: finish not called";
        return core::Result<core::Vector<core::Byte>>::FromError(
            CryptoErrc::kProcessingNotFinished);
    }
    if (0U == (mDigestSvc.GetAllowedUsage() & kAllowSignature))
    {
        LOG_ERROR << "kUsageViolation: usage not allowed";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUsageViolation);
    }
    return {{}};
}

core::Result<void> ErrorHandlerMessageAuthnCode::ValidateSetKey(const SymmetricKey& key,
                                                                CryptoTransform transform) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        LOG_ERROR << "kIncompatibleObject: incompatible key(" << keyPrimitiveId->GetPrimitiveId()
                  << ") and ctx(" << m_AlgId << ") alg ids";
        return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
    }

    if ((transform != CryptoTransform::kMacGenerate) && (transform != CryptoTransform::kMacVerify))
    {
        LOG_ERROR << "kInvalidArgument: unsupported transformation:" << static_cast<int>(transform);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    AllowedUsageFlags expectedUsage{kAllowSignature}; // asume kMacGenerate

    if (transform == CryptoTransform::kMacVerify)
    {
        expectedUsage = kAllowVerification;
    }

    if ((expectedUsage & key.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "kUsageViolation: usage not allowed";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    mDigestSvc.getServiceData().setAllowedFlags(key.GetAllowedUsage());

    return {};
}

core::Result<bool> ErrorHandlerMessageAuthnCode::ValidateCheck(const Signature& expected) const
{
    if (!mDigestSvc.IsFinished())
    {
        LOG_ERROR << "kProcessingNotFinished: finish not called";
        return core::Result<bool>::FromError(CryptoErrc::kProcessingNotFinished);
    }
    if (m_AlgId != expected.GetCryptoPrimitiveId()->GetPrimitiveId())
    {
        LOG_ERROR << "kIncompatibleObject: different primitive ids";
        return core::Result<bool>::FromError(CryptoErrc::kIncompatibleObject);
    }

    return {true};
}

core::Result<bool>
ErrorHandlerMessageAuthnCode::ValidateVerify(std::size_t truncationLength,
                                             ReadOnlyMemRegion expectedMac,
                                             core::Optional<ReadOnlyMemRegion> iv) const
{
    if (!mDigestSvc.IsKeyAvailable())
    {
        LOG_ERROR << "kInvalidUsageOrder: key not available";
        return core::Result<bool>::FromError(CryptoErrc::kInvalidUsageOrder);
    }

    if ((mDigestSvc.GetAllowedUsage() & kAllowVerification) == 0U)
    {
        LOG_INFO << mDigestSvc.GetAllowedUsage();
        LOG_ERROR << "kUsageViolation: key usage is missing kAllowVerification";
        return core::Result<bool>::FromError(CryptoErrc::kUsageViolation);
    }

    if (mDigestSvc.getServiceData().GetTransform() != CryptoTransform::kMacVerify)
    {
        LOG_ERROR << "kUsageViolation: crypto transform is not kMacVerify";
        return core::Result<bool>::FromError(CryptoErrc::kUsageViolation);
    }

    // check truncationLength only if not 0
    // if truncationLength == 0 => MAC is generated but not compared and FALSE is returned
    if (truncationLength != 0U)
    {
        const size_t bytesNeeded = ((truncationLength % 8U) == 0U) ? (truncationLength / 8U) :
                                                                     (truncationLength / 8U) + 1U;
        if (expectedMac.size() != bytesNeeded)
        {
            LOG_ERROR << "kIncompatibleArguments: expectedMac is smaller than truncationLength";
            return core::Result<bool>::FromError(CryptoErrc::kIncompatibleArguments);
        }
    }

    if (mDigestSvc.IsIVNeeded)
    {
        if (iv.has_value())
        {
            if (iv->size() != mDigestSvc.GetIvSize())
            {
                LOG_ERROR << "kInvalidInputSize: iv has invalid size";
                return core::Result<bool>::FromError(CryptoErrc::kInvalidInputSize);
            }
        }
        else
        {
            LOG_ERROR << "kMissingArgument: iv is expected but not provided";
            return core::Result<bool>::FromError(CryptoErrc::kMissingArgument);
        }
    }

    return {};
}

core::Result<std::size_t>
ErrorHandlerMessageAuthnCode::ValidateGenerate(std::size_t truncationLength,
                                               ReadWriteMemRegion out,
                                               core::Optional<ReadOnlyMemRegion> iv) const
{
    if (!mDigestSvc.IsKeyAvailable())
    {
        LOG_ERROR << "kInvalidUsageOrder: key not available";
        return core::Result<std::size_t>::FromError(CryptoErrc::kInvalidUsageOrder);
    }

    if ((mDigestSvc.GetAllowedUsage() & kAllowSignature) == 0U)
    {
        LOG_ERROR << "kUsageViolation: key usage is missing kAllowSignature";
        return core::Result<std::size_t>::FromError(CryptoErrc::kUsageViolation);
    }

    if (mDigestSvc.getServiceData().GetTransform() != CryptoTransform::kMacGenerate)
    {
        LOG_ERROR << "kUsageViolation: crypto transform is not kMacGenerate";
        return core::Result<std::size_t>::FromError(CryptoErrc::kUsageViolation);
    }

    // check truncationLength only if not 0
    // if truncationLength == 0 => MAC is generated but not written to output
    if (truncationLength != 0U)
    {
        const size_t bytesNeeded = ((truncationLength % 8U) == 0U) ? (truncationLength / 8U) :
                                                                     (truncationLength / 8U) + 1U;
        if (out.size() < bytesNeeded)
        {
            LOG_ERROR << "kInsufficientCapacity: out does not have sufficient capacity to hold "
                         "truncationLength";
            return core::Result<std::size_t>::FromError(CryptoErrc::kInsufficientCapacity);
        }
    }

    if (mDigestSvc.IsIVNeeded)
    {
        if (iv.has_value())
        {
            if (iv->size() != mDigestSvc.GetIvSize())
            {
                LOG_ERROR << "kInvalidInputSize: iv has invalid size";
                return core::Result<std::size_t>::FromError(CryptoErrc::kInvalidInputSize);
            }
        }
        else
        {
            LOG_ERROR << "kMissingArgument: iv is expected but not provided";
            return core::Result<std::size_t>::FromError(CryptoErrc::kMissingArgument);
        }
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
