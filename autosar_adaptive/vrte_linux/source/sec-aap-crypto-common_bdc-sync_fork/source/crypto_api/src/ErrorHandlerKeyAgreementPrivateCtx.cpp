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
ErrorHandlerKeyAgreementPrivateCtx::ErrorHandlerKeyAgreementPrivateCtx(CryptoAlgId algId):
    ErrorHandlerCommon(algId)
{
}

core::Result<SecretSeed::Uptrc>
ErrorHandlerKeyAgreementPrivateCtx::ValidateAgreeSeed(const bool isInit,
                                                      const PublicKey& otherSideKey) const noexcept
{
    if (!isInit)
    {
        CLOG_ERROR("Error : Uninitialized Contex !");
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrorDomain::Errc::kUninitializedContext);
    }

    const auto keyPrimitiveId = otherSideKey.GetCryptoPrimitiveId();

    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        CLOG_ERROR("kIncompatibleObject: incompatible key(%lu) and ctx(%lu) alg ids",
                   keyPrimitiveId->GetPrimitiveId(),
                   m_AlgId);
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
        CLOG_ERROR("Error : Uninitialized Contex !");
        return core::Result<SymmetricKey::Uptrc>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    const auto keyPrimitiveId = otherSideKey.GetCryptoPrimitiveId();

    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        CLOG_ERROR("kIncompatibleObject: incompatible key(%lu) and ctx(%lu) alg ids",
                   keyPrimitiveId->GetPrimitiveId(),
                   m_AlgId);
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }

    return {{}};
}

core::Result<void>
ErrorHandlerKeyAgreementPrivateCtx::ValidateSetKey(const PrivateKey& key) const noexcept
{
    DEF_FUN_LOG

    if ((kAllowKeyAgreement & key.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR("Usage Violation !");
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
    return core::Result<void>::FromValue();

}

} // namespace cryp
} // namespace crypto
} // namespace ara
