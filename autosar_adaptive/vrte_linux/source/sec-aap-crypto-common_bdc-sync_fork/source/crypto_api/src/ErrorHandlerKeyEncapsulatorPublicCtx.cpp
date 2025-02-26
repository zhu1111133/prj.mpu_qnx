#include "ErrorHandlerKeyEncapsulatorPublicCtx.hpp"
#include "AdaptiveCryptoUtils.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "base_id_types.h"
#include "cryobj/crypto_object.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<ara::core::Vector<core::Byte>>
ErrorHandlerKeyEncapsulatorPublicCtx::ValidateEncapsulate(KeyDerivationFunctionCtx& kdf,
                                                          CryptoAlgId kekAlgId,
                                                          bool isKeyingDataAvailable) const noexcept
{
    static_cast<void>(kdf); // static_cast added to avoid SCA warnings (unused_parameter)

    DEF_FUN_LOG

    if ((!mExtensionService.getServiceData().isKeyAvailable()) || (!isKeyingDataAvailable))
    {
        return core::Result<ara::core::Vector<core::Byte>>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    if (!IsKeyWrappingCtxAlgId(kekAlgId))
    {
        LOG_ERROR("Error: Encapsulate failed invalid kekAlgId ! ", kekAlgId);
        return core::Result<ara::core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidArgument);
    }

    return {{}};
}

core::Result<void>
ErrorHandlerKeyEncapsulatorPublicCtx::ValidateSetKey(const PublicKey& key) const noexcept
{
    DEF_FUN_LOG

    if ((key.GetAllowedUsage() & kAllowKeyExporting) == 0U)
    {
        LOG_ERROR(
            "Error:  The allowed usage flag kAllowKeyExporting of the provided PublicKey is not "
            "set.");
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();

    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        CLOG_ERROR("kIncompatibleObject: incompatible key(%lu) and ctx(%lu) alg ids",
                   keyPrimitiveId->GetPrimitiveId(),
                   m_AlgId);
        return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
    }

    return {};
}

core::Result<void> ErrorHandlerKeyEncapsulatorPublicCtx::ValidateAddKeyingData(
    const RestrictedUseObject& keyingData) noexcept
{
    if ((keyingData.GetAllowedUsage() & kAllowExport) == 0U)
    {
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    if (keyingData.GetPayloadSize() == 0U)
    {
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
