/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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
    static_cast<void>(kdf);

    if ((!mExtensionService.getServiceData().isKeyAvailable()) || (!isKeyingDataAvailable))
    {
        return core::Result<ara::core::Vector<core::Byte>>::FromError(
            CryptoErrc::kUninitializedContext);
    }

    if (!IsKeyWrappingCtxAlgId(kekAlgId))
    {
        LOG_ERROR << "invalid kekAlgId:" << kekAlgId;
        return core::Result<ara::core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidArgument);
    }

    return {{}};
}

core::Result<void>
ErrorHandlerKeyEncapsulatorPublicCtx::ValidateSetKey(const PublicKey& key) const noexcept
{
    if ((key.GetAllowedUsage() & kAllowKeyExporting) == 0U)
    {
        LOG_ERROR << "provided key misses kAllowKeyExporting flag";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();

    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        LOG_ERROR << "kIncompatibleObject: incompatible key(" << keyPrimitiveId->GetPrimitiveId()
                  << ") and ctx(" << m_AlgId << ") alg ids";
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
