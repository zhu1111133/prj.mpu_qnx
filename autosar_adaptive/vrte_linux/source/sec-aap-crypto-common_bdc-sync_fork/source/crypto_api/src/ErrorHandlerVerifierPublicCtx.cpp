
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
ErrorHandlerVerifierPublicCtx::ErrorHandlerVerifierPublicCtx(CryptoAlgId algId):
    ErrorHandlerCommon(algId)
{
}

core::Result<void>
ErrorHandlerVerifierPublicCtx::ValidateVerify(bool isInitialized,
                                              const core::Optional<size_t>& valueSize,
                                              size_t signatureSize) const
{
    if (!isInitialized)
    {
        CLOG_ERROR("kUninitializedContext: context is not initialized");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (valueSize.has_value() && (*valueSize == 0U))
    {
        CLOG_ERROR("kInvalidInputSize: value is empty");
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if (signatureSize != SignatureSizeFromAlgId(m_AlgId))
    {
        CLOG_ERROR("kInvalidInputSize: signature has invalid size %zu %zu",
                   signatureSize,
                   SignatureSizeFromAlgId(m_AlgId));
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    return {};
}

core::Result<void> ErrorHandlerVerifierPublicCtx::ValidateVerifyPreHashed(bool hashFinished,
                                                                          uint64_t hashId) const
{
    const auto expectedHashAlg = GetHashAlgFromAlgId(m_AlgId);

    if (!hashFinished)
    {
        CLOG_ERROR("kProcessingNotFinished: hash function ctx not finished");
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kProcessingNotFinished, 0));
    }
    if ((m_AlgId != kAlgIdDefault) && (hashId != expectedHashAlg))
    {
        CLOG_ERROR(
            "kInvalidArgument: invalid hash function ctx hashAldId: %lu expected hashAlgId = %lu",
            hashId,
            expectedHashAlg);
        return core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kInvalidArgument, 0));
    }
    return core::Result<void>::FromValue();
}

core::Result<void>
ErrorHandlerVerifierPublicCtx::ValidateVerifyPreHashedValue(CryptoAlgId hashId,
                                                            CryptoAlgId signatureId) const
{
    const auto expectedHashAlgId = GetHashAlgFromAlgId(m_AlgId);
    if ((hashId != kAlgIdDefault) && (hashId != expectedHashAlgId))
    {
        CLOG_ERROR("kIncompatibleArguments: hashAlgId(%lu) != expectedHashAlgId(%lu)",
                   hashId,
                   expectedHashAlgId);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if ((m_AlgId != signatureId) ||
        ((m_AlgId != kAlgIdDefault) && ((((hashId != GetHashAlgFromAlgId(m_AlgId)) &&
                                          (hashId != GetHashAlgFromAlgId(signatureId))) ||
                                         (signatureId != m_AlgId)))))
    {
        CLOG_ERROR("kIncompatibleObject: invalid signature or hash algId");
        return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
    }

    return {};
}

core::Result<void> ErrorHandlerVerifierPublicCtx::ValidateSetKey(const PublicKey& key) const

{
    if ((key.GetAllowedUsage() & kAllowVerification) == 0U)
    {
        CLOG_ERROR("kUsageViolation: key doesn't allow verification");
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

} // namespace cryp
} // namespace crypto
} // namespace ara
