/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerKeyAgreementPrivateCtx.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/crypto/cryp/cryobj/private_key.h"
#include "cryobj/secret_seed.h"
#include "cryobj/symmetric_key.h"
#include "crypto_error_domain.h"
#include <cstdint>
#include <memory>

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<SecretSeed::Uptrc>
ErrorHandlerKeyAgreementPrivateCtx::ValidateAgreeSeed(const bool isInit,
                                                      const PublicKey& otherSideKey) const noexcept
{
    if (!isInit)
    {
        LOG_ERROR << "Uninitialized Context";
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kUninitializedContext);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyPrimitiveId = otherSideKey.GetCryptoPrimitiveId();

    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        LOG_ERROR << "kIncompatibleObject: incompatible key(" << keyPrimitiveId->GetPrimitiveId()
                  << ") and ctx(" << m_AlgId << ") alg ids";
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }

    return {{}};
}

core::Result<SymmetricKey::Uptrc>
ErrorHandlerKeyAgreementPrivateCtx::ValidateAgreeKey(const bool isInit,
                                                     const PublicKey& otherSideKey) const noexcept
{
    if (!isInit)
    {
        LOG_ERROR << "Uninitialized Context";
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kUninitializedContext);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyPrimitiveId = otherSideKey.GetCryptoPrimitiveId();

    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        LOG_ERROR << "kIncompatibleObject: incompatible key(" << keyPrimitiveId->GetPrimitiveId()
                  << ") and ctx(" << m_AlgId << ") alg ids";
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }

    return {{}};
}

core::Result<void>
ErrorHandlerKeyAgreementPrivateCtx::ValidateSetKey(const PrivateKey& key) const noexcept
{
    if ((kAllowKeyAgreement & key.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "Usage Violation";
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
