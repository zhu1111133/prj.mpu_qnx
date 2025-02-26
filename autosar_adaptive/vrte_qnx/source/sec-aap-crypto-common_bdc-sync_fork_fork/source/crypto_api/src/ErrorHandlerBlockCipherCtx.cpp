/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerBlockCipherCtx.hpp"

#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerBlockCipherCtx::ErrorHandlerBlockCipherCtx(CryptoAlgId algId,
                                                       CryptoServiceImpl& cryptoService):
    ErrorHandlerCommon(algId),
    mCryptoService(cryptoService)
{
}

core::Result<void> ErrorHandlerBlockCipherCtx::ValidateSetKey(const SymmetricKey& key,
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
        LOG_ERROR << "Invalid crypto transform : " << static_cast<int>(transform);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    std::uint32_t expectedUsage{kAllowDataEncryption};

    if (transform == CryptoTransform::kDecrypt)
    {
        expectedUsage = kAllowDataDecryption;
    }

    if ((expectedUsage & key.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "kUsageViolation: usage not allowed: expectedUsage =" << expectedUsage
                  << ", key.GetAllowedUsage() =" << key.GetAllowedUsage();
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    mCryptoService.getServiceData().setAllowedFlags(expectedUsage);

    return {};
}

core::Result<CryptoTransform> ErrorHandlerBlockCipherCtx::ValidateGetTransformation() const noexcept
{
    if (!mCryptoService.getServiceData().isKeyAvailable())
    {
        return core::Result<CryptoTransform>::FromError(CryptoErrc::kUninitializedContext);
    }

    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerBlockCipherCtx::ValidateProcessBlocks(ReadOnlyMemRegion in) const noexcept
{
    if (!mCryptoService.getServiceData().isKeyAvailable())
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (in.empty() || ((in.size() % mCryptoService.GetBlockSize()) != 0U))
    {
        LOG_ERROR << "kInvalidInputSize: input buffer is not a multiple of the block size";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerBlockCipherCtx::ValidateProcessBlock(ReadOnlyMemRegion in,
                                                 bool suppressPadding) const noexcept
{
    if (!mCryptoService.getServiceData().isKeyAvailable())
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (suppressPadding || !hasPaddingSpecified())
    {
        if (in.size() != mCryptoService.GetBlockSize())
        {
            LOG_ERROR << "kInvalidInputSize: input buffer is not equal to the block-size";
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }

    if (!suppressPadding)
    {
        if (in.size() > mCryptoService.GetBlockSize())
        {
            LOG_ERROR << "kInvalidInputSize: input buffer is > block-size";
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }
        if (in.empty())
        {
            LOG_ERROR << "kInvalidInputSize: input buffer is empty";
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }

    return {{}};
}

bool ErrorHandlerBlockCipherCtx::hasPaddingSpecified() const
{
    if ((m_AlgId == CtxAlgId::ECB_AES_128_PKCS7) || (m_AlgId == CtxAlgId::ECB_AES_192_PKCS7) ||
        (m_AlgId == CtxAlgId::ECB_AES_256_PKCS7))
    {
        return true;
    }

    return false;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
