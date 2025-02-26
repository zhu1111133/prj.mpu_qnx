#include "ErrorHandlerKeyDecapsulatorPrivateCtx.hpp"
#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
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
ErrorHandlerKeyDecapsulatorPrivateCtx::ErrorHandlerKeyDecapsulatorPrivateCtx(CryptoAlgId algId):
    ErrorHandlerCommon(algId)
{
}

core::Result<SecretSeed::Uptrc> ErrorHandlerKeyDecapsulatorPrivateCtx::ValidateDecapsulateSeed(
    const bool isInit,
    ReadOnlyMemRegion input) noexcept
{
    DEF_FUN_LOG

    if (!isInit)
    {
        LOG_ERROR("Error: Uninitialized Context.");
        return core::Result<SecretSeed::Uptrc>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    if (input.empty() || (input.size() % 8U != 0U))
    {
        LOG_ERROR(
            "Error:  the size of the provided ReadOnlyMemRegion is not supported by the configured "
            "CryptoAlgId of this context.");
        return core::Result<SecretSeed::Uptrc>::FromError(
            CryptoErrorDomain::Errc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<SymmetricKey::Uptrc> ErrorHandlerKeyDecapsulatorPrivateCtx::ValidateDecapsulateKey(
    const bool isInit,
    const ReadOnlyMemRegion input,
    const KeyDerivationFunctionCtx& kdf,
    const CryptoAlgId kekAlgId) noexcept
{
    static_cast<void>(kdf); // static_cast added to avoid SCA warnings (unused_parameter)

    DEF_FUN_LOG

    if (!isInit)
    {
        LOG_ERROR("Error: Uninitialized Context.");
        return core::Result<SymmetricKey::Uptrc>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    if (!IsKeyWrappingCtxAlgId(kekAlgId))
    {
        LOG_ERROR("Error: Decapsulate failed invalid kekAlgId ! ", kekAlgId);
        return core::Result<SymmetricKey::Uptrc>::FromError(
            CryptoErrorDomain::Errc::kInvalidArgument);
    }

    if (input.empty() || (input.size() % 8U != 0U))
    {
        LOG_ERROR(
            "Error: The size of the provided ReadOnlyMemRegion is not supported by the configured "
            "CryptoAlgId of this context.");
        return core::Result<SymmetricKey::Uptrc>::FromError(
            CryptoErrorDomain::Errc::kInvalidInputSize);
    }

    return {{}};
}

core::Result<void>
ErrorHandlerKeyDecapsulatorPrivateCtx::ValidateSetKey(const PrivateKey& key) const noexcept
{
    DEF_FUN_LOG

    if ((key.GetAllowedUsage() & kAllowKeyImporting) == 0U)
    {
        LOG_ERROR(
            "Error:  The allowed usage flag kAllowKeyImporting of the provided PrivateKey is not "
            "set.");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUsageViolation);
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
