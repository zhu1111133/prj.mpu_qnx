/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerStreamCipherCtx.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerStreamCipher::ErrorHandlerStreamCipher(CryptoAlgId algId, BlockServiceImpl& svc):
    ErrorHandlerCommon{algId},
    m_BlockService{svc}
{
}

core::Result<void> ErrorHandlerStreamCipher::ValidateSeek(std::int64_t offset,
                                                          bool fromBegin) const noexcept
{
    static_cast<void>(fromBegin); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!m_BlockService.IsSeekableMode)
    {
        LOG_ERROR << "kUnsupported: seek no allowed for algId:" << m_AlgId;
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    if (!m_BlockService.getServiceData().isStarted() ||
        m_BlockService.getServiceData().isFinished())
    {
        LOG_ERROR << "kProcessingNotStarted: start not called or finish was called";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_BlockService.CheckSeekOffsetBoundary(offset, fromBegin);
    if (!err)
    {
        return err;
    }

    if (offset % static_cast<int64_t>(m_BlockService.GetBlockSize()) != 0)
    {
        LOG_ERROR << "kInvalidArgument: offset not a multiple of block size";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    return {};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerStreamCipher::ValidateProcessBlocks(ReadOnlyMemRegion in) const noexcept
{
    if (m_BlockService.ProcessBytesCalled())
    {
        LOG_ERROR << "kInvalidUsageOrder: ProcessBytes called before this";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidUsageOrder);
    }
    if (in.empty() || (in.size() % m_BlockService.GetBlockSize() != 0U))
    {
        LOG_ERROR << "kInvalidInputSize: input buffer is not multiple of the block size";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
    }
    LOG_DEBUG << "started:" << m_BlockService.getServiceData().isStarted()
              << ", finished:" << m_BlockService.getServiceData().isFinished();
    if (!m_BlockService.getServiceData().isStarted() ||
        m_BlockService.getServiceData().isFinished())
    {
        LOG_ERROR << "kProcessingNotStarted: start not called or finish was called";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerStreamCipher::ValidateProcessBytes(ReadOnlyMemRegion in) const noexcept
{
    static_cast<void>(in);

    if (!m_BlockService.getServiceData().isStarted() ||
        m_BlockService.getServiceData().isFinished())
    {
        LOG_ERROR << "kProcessingNotStarted: start not called or finish was called";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kProcessingNotStarted);
    }

    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerStreamCipher::ValidateFinishBytes(ReadOnlyMemRegion in) const noexcept
{
    static_cast<void>(in);

    if (!m_BlockService.getServiceData().isStarted() ||
        m_BlockService.getServiceData().isFinished())
    {
        LOG_ERROR << "kProcessingNotStarted: start not called or finish was called";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kProcessingNotStarted);
    }

    return {{}};
}

core::Result<void> ErrorHandlerStreamCipher::ValidateSetKey(const SymmetricKey& key,
                                                            CryptoTransform transform) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        LOG_ERROR << "kIncompatibleObject: incompatible key(" << keyPrimitiveId->GetPrimitiveId()
                  << ") and ctx(" << m_AlgId << ") alg ids";
        return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
    }

    if ((transform != CryptoTransform::kEncrypt) && (transform != CryptoTransform::kDecrypt))
    {
        LOG_ERROR << "kInvalidArgument: unsupported transformation:" << static_cast<int>(transform);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    AllowedUsageFlags expectedUsage{kAllowDataEncryption}; // asume kEncrypt

    if (transform == CryptoTransform::kDecrypt)
    {
        expectedUsage = kAllowDataDecryption;
    }

    if ((expectedUsage & key.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "kUsageViolation: usage not allowed";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    m_BlockService.getServiceData().setAllowedFlags(expectedUsage);

    return {};
}

core::Result<CryptoTransform> ErrorHandlerStreamCipher::ValidateGetTransformation() const noexcept
{
    if (!m_BlockService.IsKeyAvailable())
    {
        LOG_ERROR << "kUninitializedContext: ctx not initialized";
        return core::Result<CryptoTransform>::FromError(CryptoErrc::kUninitializedContext);
    }
    return {{}};
}

core::Result<void> ErrorHandlerStreamCipher::ValidateStart(ReadOnlyMemRegion iv) const noexcept
{
    if (!m_BlockService.IsKeyAvailable())
    {
        LOG_ERROR << "kUninitializedContext: key was not set";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (!m_BlockService.IsValidIvSize(iv.size()))
    {
        LOG_ERROR << "kInvalidInputSize: iv size not supported";
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {};
}

core::Result<void> ErrorHandlerStreamCipher::ValidateStart(const SecretSeed& iv) const noexcept
{
    if (!m_BlockService.IsKeyAvailable())
    {
        LOG_ERROR << "kUninitializedContext: key was not set";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (!m_BlockService.IsValidIvSize(iv.GetPayloadSize()))
    {
        LOG_ERROR << "kInvalidInputSize: iv size not supported";
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }

    if ((iv.GetAllowedUsage() & m_BlockService.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "kUsageViolation: usage not allowed";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    return {};
}

core::Result<bool>
ErrorHandlerStreamCipher::ValidateSingleShot(ReadOnlyMemRegion dataIn,
                                             core::Optional<ReadOnlyMemRegion> iv, bool isAllowedFlagError) const
{
    if (isAllowedFlagError)
    {
        LOG_ERROR << "kUsageViolation: key usage is missing kAllowDataEncryption or kAllowDataDecryption";
        return core::Result<bool>::FromError(CryptoErrc::kUsageViolation);
    }

    if (!m_BlockService.IsKeyAvailable())
    {
        LOG_ERROR << "kInvalidUsageOrder: key not available";
        return core::Result<bool>::FromError(CryptoErrc::kInvalidUsageOrder);
    }

    if (m_BlockService.IsIVNeeded)
    {
        if (iv.has_value())
        {
            if (iv->size() != m_BlockService.GetIvSize())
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

    if (dataIn.empty() ||
        (m_BlockService.HasPadding && (dataIn.size() % m_BlockService.GetBlockSize()) != 0U))
    {
        LOG_ERROR << "kInvalidInputSize: input empty or not multiple of 16";
        return core::Result<bool>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
