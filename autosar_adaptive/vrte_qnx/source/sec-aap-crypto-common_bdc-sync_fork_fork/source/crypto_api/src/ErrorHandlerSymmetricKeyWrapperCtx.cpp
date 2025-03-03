/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerSymmetricKeyWrapperCtx.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerSymmetricKeyWrapperCtx::ErrorHandlerSymmetricKeyWrapperCtx(
    CryptoAlgId algId,
    ExtensionServiceImpl& extensionService):
    ErrorHandlerCommon(algId),
    mExtensionService(extensionService)
{
}

core::Result<void>
ErrorHandlerSymmetricKeyWrapperCtx::ValidateSetKey(const SymmetricKey& key,
                                                   CryptoTransform transform) noexcept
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
        LOG_ERROR << "unsupported transformation:" << static_cast<int>(transform);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    AllowedUsageFlags expectedUsage{kAllowKeyExporting}; // asume kEncrypt

    if (transform == CryptoTransform::kDecrypt)
    {
        expectedUsage = kAllowKeyImporting;
    }

    LOG_DEBUG << "expectedUsage:" << expectedUsage
              << ", key.GetAllowedUsage():" << key.GetAllowedUsage();

    if ((expectedUsage & key.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "usage not allowed";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    mExtensionService.getServiceData().setAllowedFlags(expectedUsage);

    return {};
}

core::Result<core::Vector<core::Byte>> ErrorHandlerSymmetricKeyWrapperCtx::ValidateWrapKeyMaterial(
    const RestrictedUseObject& key) const noexcept
{
    if (!mExtensionService.getServiceData().isKeyAvailable())
    {
        LOG_ERROR << "UninitializedContext: key not set";
        return core::Result<ara::core::Vector<core::Byte>>::FromError(
            CryptoErrc::kUninitializedContext);
    }

    if (key.GetPayloadSize() % api::utils::AES_KEYWRAP_BLOCK_SIZE != 0U)
    {
        LOG_ERROR << "invalid input size, input must be aligned to 8 byte boundary:"
                  << key.GetPayloadSize();
        return core::Result<ara::core::Vector<core::Byte>>::FromError(
            CryptoErrc::kInvalidInputSize);
    }

    LOG_DEBUG << "Key AllowedUsage:" << key.GetAllowedUsage()
              << ", Ctx GetAllowedUsage:" << mExtensionService.GetAllowedUsage();

    if (((key.GetAllowedUsage() & kAllowExport) == 0U) ||
        ((mExtensionService.GetAllowedUsage() & kAllowKeyExporting) == 0U))
    {
        LOG_ERROR << "UsageViolation: kAllowExport not set";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUsageViolation);
    }

    if (key.GetPayloadSize() == 0U)
    {
        LOG_ERROR << "InvalidInputSize: payload size is 0";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<RestrictedUseObject::Uptrc>
ErrorHandlerSymmetricKeyWrapperCtx::ValidateUnwrapKey(ReadOnlyMemRegion wrappedKey,
                                                      CryptoAlgId algId,
                                                      AllowedUsageFlags allowedUsage) const noexcept
{
    static_cast<void>(algId);        // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(allowedUsage); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!mExtensionService.getServiceData().isKeyAvailable())
    {
        LOG_ERROR << "UninitializedContext: key not set";
        return core::Result<RestrictedUseObject::Uptrc>::FromError(
            CryptoErrc::kUninitializedContext);
    }

    if (wrappedKey.size() % api::utils::AES_KEYWRAP_BLOCK_SIZE != 0U)
    {
        LOG_ERROR << "invalid input size, input must be aligned to 8 byte boundary:"
                  << wrappedKey.size();
        return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }

    if ((mExtensionService.GetAllowedUsage() & kAllowKeyImporting) == 0U)
    {
        LOG_ERROR << "UsageViolation: kAllowKeyImporting not set";
        return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kUsageViolation);
    }

    if (wrappedKey.size() == 0U)
    {
        LOG_ERROR << "InvalidInputSize: key size is 0";
        return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<SecretSeed::Uptrc> ErrorHandlerSymmetricKeyWrapperCtx::ValidateUnwrapSeed(
    ReadOnlyMemRegion wrappedSeed,
    CryptoAlgId targetAlgId,
    SecretSeed::Usage allowedUsage) const noexcept
{
    static_cast<void>(targetAlgId);  // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(allowedUsage); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!mExtensionService.getServiceData().isKeyAvailable())
    {
        LOG_ERROR << "UninitializedContext: key not set";
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (wrappedSeed.size() % api::utils::AES_KEYWRAP_BLOCK_SIZE != 0U)
    {
        LOG_ERROR << "invalid input size, input must be aligned to 8 byte boundary"
                  << wrappedSeed.size();
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }

    if (wrappedSeed.size() == 0U)
    {
        LOG_ERROR << "InvalidInputSize: seed size is 0";
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }

    if ((mExtensionService.GetAllowedUsage() & kAllowKeyImporting) == 0U)
    {
        LOG_ERROR << "UsageViolation: kAllowKeyImporting not set";
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kUsageViolation);
    }

    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
