/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerVerifierPublicCtx.hpp"
#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<void>
ErrorHandlerVerifierPublicCtx::ValidateVerify(bool isInitialized,
                                              const core::Optional<size_t>& valueSize,
                                              size_t signatureSize) const
{
    if (!isInitialized)
    {
        LOG_ERROR << "kUninitializedContext: context is not initialized";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (valueSize.has_value() && (*valueSize == 0U))
    {
        LOG_ERROR << "kInvalidInputSize: value is empty";
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if (signatureSize != SignatureSizeFromAlgId(m_AlgId))
    {
        LOG_ERROR << "kInvalidInputSize: signature has invalid size" << signatureSize
                  << SignatureSizeFromAlgId(m_AlgId);
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    return {};
}

core::Result<void> ErrorHandlerVerifierPublicCtx::ValidateVerifyPreHashed(bool hashFinished,
                                                                          uint64_t hashId) const
{
    if (!hashFinished)
    {
        LOG_ERROR << "kProcessingNotFinished: hash function ctx not finished";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotFinished);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto expectedHashAlg = GetHashAlgFromAlgId(m_AlgId);
    if ((m_AlgId != kAlgIdDefault) && (hashId != expectedHashAlg))
    {
        LOG_ERROR << "kInvalidArgument: invalid hash function ctx hashAldId:" << hashId
                  << "expected hashAlgId" << expectedHashAlg;
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    return {};
}

core::Result<void>
ErrorHandlerVerifierPublicCtx::ValidateVerifyPreHashedValue(CryptoAlgId hashId,
                                                            CryptoAlgId signatureId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto expectedHashAlgId = GetHashAlgFromAlgId(m_AlgId);
    if ((hashId != kAlgIdDefault) && (hashId != expectedHashAlgId))
    {
        LOG_ERROR << "kIncompatibleArguments: hashAlgId(" << hashId << ") != expectedHashAlgId("
                  << expectedHashAlgId << ")";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if ((m_AlgId != signatureId) ||
        ((m_AlgId != kAlgIdDefault) && ((((hashId != GetHashAlgFromAlgId(m_AlgId)) &&
                                          (hashId != GetHashAlgFromAlgId(signatureId))) ||
                                         (signatureId != m_AlgId)))))
    {
        LOG_ERROR << "kIncompatibleObject: invalid signature or hash algId";
        return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
    }

    return {};
}

core::Result<void> ErrorHandlerVerifierPublicCtx::ValidateSetKey(const PublicKey& key) const

{
    if ((key.GetAllowedUsage() & kAllowVerification) == 0U)
    {
        LOG_ERROR << "kUsageViolation: key doesn't allow verification";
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
