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
        CLOG_ERROR("kUnsupported: seek no allowed for algId=%lu", m_AlgId);
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    if (!m_BlockService.getServiceData().isStarted() ||
        m_BlockService.getServiceData().isFinished())
    {
        CLOG_ERROR("kProcessingNotStarted: start not called or finish was called");
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    if (m_BlockService.CurrentSeekOffset() + offset < 0)
    {
        CLOG_ERROR("kBelowBoundary: incorrect offset value");
        return core::Result<void>::FromError(CryptoErrc::kBelowBoundary);
    }
    if (offset % static_cast<int64_t>(m_BlockService.GetBlockSize()) != 0)
    {
        CLOG_ERROR("kInvalidArgument: offset not a multiple of block size");
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    return {};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerStreamCipher::ValidateProcessBlocks(ReadOnlyMemRegion in) const noexcept
{
    if (m_BlockService.ProcessBytesCalled())
    {
        CLOG_ERROR("kInvalidUsageOrder: ProcessBytes called before this");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidUsageOrder);
    }
    if (in.empty() || (in.size() % m_BlockService.GetBlockSize() != 0U))
    {
        CLOG_ERROR("kInvalidInputSize: input buffer is not multiple of the block size");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
    }
    CLOG_ERROR("started=%d, finished=%d",
               static_cast<int>(m_BlockService.getServiceData().isStarted()),
               static_cast<int>(m_BlockService.getServiceData().isFinished()));
    if (!m_BlockService.getServiceData().isStarted() ||
        m_BlockService.getServiceData().isFinished())
    {
        CLOG_ERROR("kProcessingNotStarted: start not called or finish was called");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerStreamCipher::ValidateProcessBytes(ReadOnlyMemRegion in) const noexcept
{
    static_cast<void>(in); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!m_BlockService.getServiceData().isStarted() ||
        m_BlockService.getServiceData().isFinished())
    {
        CLOG_ERROR("kProcessingNotStarted: start not called or finish was called");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerStreamCipher::ValidateFinishBytes(ReadOnlyMemRegion in) const noexcept
{
    static_cast<void>(in); // static_cast added to avoid SCA warnings (unused_parameter)
    
    if (!m_BlockService.getServiceData().isStarted() ||
        m_BlockService.getServiceData().isFinished())
    {
        CLOG_ERROR("kProcessingNotStarted: start not called or finish was called");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kProcessingNotStarted);
    }
    return {{}};
}

core::Result<void> ErrorHandlerStreamCipher::ValidateSetKey(const SymmetricKey& key,
                                                            CryptoTransform transform) noexcept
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

    if (transform == CryptoTransform::kEncrypt)
    {
        expectedUsage = kAllowDataEncryption;
    }
    else if (transform == CryptoTransform::kDecrypt)
    {
        expectedUsage = kAllowDataDecryption;
    }
    else
    {
        CLOG_ERROR("kInvalidArgument: unsupported transformation: %d", static_cast<int>(transform));
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if ((expectedUsage & key.GetAllowedUsage()) == 0U)
    {
        CLOG_ERROR("kUsageViolation: usage not allowed");
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }
    m_BlockService.getServiceData().setAllowedFlags(expectedUsage);
    return {};
}

core::Result<CryptoTransform> ErrorHandlerStreamCipher::ValidateGetTransformation() const noexcept
{
    if (!m_BlockService.IsKeyAvailable())
    {
        CLOG_ERROR("kUninitializedContext: ctx not initialized");
        return core::Result<CryptoTransform>::FromError(CryptoErrc::kUninitializedContext);
    }
    return {{}};
}

core::Result<void> ErrorHandlerStreamCipher::ValidateStart(ReadOnlyMemRegion iv) const noexcept
{
    if (!m_BlockService.IsKeyAvailable())
    {
        CLOG_ERROR("kUninitializedContext: key was not set");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (!m_BlockService.IsValidIvSize(iv.size()))
    {
        CLOG_ERROR("kInvalidInputSize: iv size not supported");
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if (!iv.empty() && !m_BlockService.IsIVNeeded)
    {
        CLOG_ERROR("kUnsupported: current algId doesn't need an IV but one was provided");
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    return {};
}

core::Result<void> ErrorHandlerStreamCipher::ValidateStart(const SecretSeed& iv) const noexcept
{
    if (!m_BlockService.IsKeyAvailable())
    {
        CLOG_ERROR("kUninitializedContext: key was not set");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (!m_BlockService.IsValidIvSize(iv.GetPayloadSize()))
    {
        CLOG_ERROR("kInvalidInputSize: iv size not supported");
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if ((iv.GetPayloadSize() != 0U) && !m_BlockService.IsIVNeeded)
    {
        CLOG_ERROR("kUnsupported: current algId doesn't need an IV but one was provided");
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    if ((iv.GetAllowedUsage() & m_BlockService.GetAllowedUsage()) == 0U)
    {
        CLOG_ERROR("kUsageViolation: usage not allowed");
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }
    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
