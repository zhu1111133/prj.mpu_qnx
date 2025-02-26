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
        expectedUsage = kAllowKeyExporting;
    }
    else if (transform == CryptoTransform::kDecrypt)
    {
        expectedUsage = kAllowKeyImporting;
    }
    else
    {
        CLOG_ERROR("kInvalidArgument: unsupported transformation: %d", static_cast<int>(transform));
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    CLOG_INFO("expectedUsage: %d", expectedUsage);
    CLOG_INFO("key.GetAllowedUsage(): %d", key.GetAllowedUsage());

    if ((expectedUsage & key.GetAllowedUsage()) == 0U)
    {
        CLOG_ERROR("kUsageViolation: usage not allowed");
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
        return core::Result<ara::core::Vector<core::Byte>>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    if (((key.GetAllowedUsage() & kAllowExport) == 0U) ||
        ((mExtensionService.GetAllowedUsage() & kAllowKeyExporting) == 0U))
    {
        CLOG_ERROR(" Key AllowedUsage %d", key.GetAllowedUsage());
        CLOG_ERROR(" Ctx GetAllowedUsage %d", mExtensionService.GetAllowedUsage());
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUsageViolation);
    }

    if (key.GetPayloadSize() == 0U)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<RestrictedUseObject::Uptrc>
ErrorHandlerSymmetricKeyWrapperCtx::ValidateUnwrapKey(ReadOnlyMemRegion wrappedKey,
                                                      CryptoAlgId algId,
                                                      AllowedUsageFlags allowedUsage) const noexcept
{
    static_cast<void>(algId); // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(allowedUsage); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!mExtensionService.getServiceData().isKeyAvailable())
    {
        return core::Result<RestrictedUseObject::Uptrc>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    if ((mExtensionService.GetAllowedUsage() & kAllowKeyImporting) == 0U)
    {
        return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kUsageViolation);
    }

    if (wrappedKey.size() == 0U)
    {
        return core::Result<RestrictedUseObject::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<SecretSeed::Uptrc> ErrorHandlerSymmetricKeyWrapperCtx::ValidateUnwrapSeed(
    ReadOnlyMemRegion wrappedSeed,
    CryptoAlgId targetAlgId,
    SecretSeed::Usage allowedUsage) const noexcept
{
    static_cast<void>(targetAlgId); // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(allowedUsage); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!mExtensionService.getServiceData().isKeyAvailable())
    {
        return core::Result<SecretSeed::Uptrc>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    if (wrappedSeed.size() == 0U)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }

    if ((mExtensionService.GetAllowedUsage() & kAllowKeyImporting) == 0U)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kUsageViolation);
    }

    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
