/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerKeyDecapsulatorPrivateCtx.hpp"

#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ExtensionServiceImpl.hpp"
#include "ara/core/result.h"
#include "base_id_types.h"
#include "cryobj/secret_seed.h"
#include "cryobj/symmetric_key.h"
#include "crypto_error_domain.h"
#include <cstddef>

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerKeyDecapsulatorPrivateCtx::ErrorHandlerKeyDecapsulatorPrivateCtx(
    CryptoAlgId algId,
    ExtensionServiceImpl& service):
    ErrorHandlerCommon(algId),
    m_service(service)
{
}

core::Result<SecretSeed::Uptrc> ErrorHandlerKeyDecapsulatorPrivateCtx::ValidateDecapsulateSeed(
    ReadOnlyMemRegion input) const noexcept
{
    const bool isInit{m_service.getServiceData().isKeyAvailable()};
    if (!isInit)
    {
        LOG_ERROR << "Uninitialized Context";
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (input.empty() || (input.size() % 8U != 0U))
    {
        LOG_ERROR << "invalid input size for current alg";
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<SymmetricKey::Uptrc> ErrorHandlerKeyDecapsulatorPrivateCtx::ValidateDecapsulateKey(
    const ReadOnlyMemRegion input,
    const KeyDerivationFunctionCtx& kdf,
    const CryptoAlgId kekAlgId) const noexcept
{
    static_cast<void>(kdf); // static_cast added to avoid SCA warnings (unused_parameter)

    const bool isInit{m_service.getServiceData().isKeyAvailable()};
    if (!isInit)
    {
        LOG_ERROR << "Uninitialized Context";
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (!IsKeyWrappingCtxAlgId(kekAlgId))
    {
        LOG_ERROR << "invalid kekAlgId:" << kekAlgId;
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }

    if (input.empty() || (input.size() % 8U != 0U))
    {
        LOG_ERROR << "invalid input size for current alg";
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<void>
ErrorHandlerKeyDecapsulatorPrivateCtx::ValidateSetKey(const PrivateKey& key) const noexcept
{
    if ((key.GetAllowedUsage() & kAllowKeyImporting) == 0U)
    {
        LOG_ERROR << "provided key misses kAllowKeyImporting flag";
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

} // namespace cryp
} // namespace crypto
} // namespace ara
