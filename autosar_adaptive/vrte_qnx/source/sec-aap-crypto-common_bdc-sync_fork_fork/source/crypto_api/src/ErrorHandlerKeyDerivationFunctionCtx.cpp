/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerKeyDerivationFunctionCtx.hpp"

#include "AlgId.hpp"
#include "ara/core/result.h"
#include "cryobj/symmetric_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{

namespace
{

// clang-format off
// Checks if source key material allowed usage flags are more restrictive than the allowed usage flags provided to Init()
// Src key material must specify what allowed usage flags the keys derived from it can have
//
// E.g.:
// Let's say a src key material that can be used for KDF(i.e. kAllowKdfMaterial) and Encryption(i.e. kAllowDataEncryption)
// and allows only Encryption(i.e. kAllowDerivedDataEncryption) for the keys derived from it is provided to SetSourceKeyMaterial():
//
// srcUsage = (kAllowKdfMaterial | kAllowDataEncryption) | (kAllowDerivedDataEncryption)
//
// And the allowed usage flags passed to Init() contain kAllowDataEncryption and kAllowDataDecryption.
//
// initUsage = (kAllowDataEncryption | kAllowDataDecryption)
//
// Then IsSrcKeyMaterialMoreRestrictiveThanInit(srcUsage, initUsage) == true,
// since initUsage contains more flags than srcUsage allows.
//
// IsSrcKeyMaterialMoreRestrictiveThanInit(srcUsage, initUsage) == false, only if initUsage = kAllowDataEncryption
// clang-format on
inline bool IsSrcKeyMaterialMoreRestrictiveThanInit(AllowedUsageFlags srcKeyUsage,
                                                    AllowedUsageFlags initUsage)
{
    const AllowedUsageFlags initUsageFirst16Bits{initUsage & 0x0000ffefU};
    const AllowedUsageFlags srcKeyUsageLast16Bits{(srcKeyUsage & 0xffef0000U) >> 16U};
    LOG_INFO << "initUsageFirst16Bits" << initUsageFirst16Bits << ", srcKeyUsageLast16Bits"
             << srcKeyUsageLast16Bits;

    return (initUsageFirst16Bits | srcKeyUsageLast16Bits) != srcKeyUsageLast16Bits;
}

} // namespace

core::Result<void>
ErrorHandlerKeyDerivationFunctionCtx::ValidateInit(AllowedUsageFlags initAllowedUsage,
                                                   AllowedUsageFlags sourceKeyMaterialAllowedUsage,
                                                   CryptoAlgId targetAlgId) noexcept
{
    if (IsSrcKeyMaterialMoreRestrictiveThanInit(sourceKeyMaterialAllowedUsage, initAllowedUsage))
    {
        LOG_ERROR << "srcKm allowed usage flags are more restrictive than the allowed usage flags "
                     "provided by this interface";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUsageViolation);
    }

    if ((targetAlgId != KeyAlgId::kAes128) && (targetAlgId != KeyAlgId::kAes192) &&
        (targetAlgId != KeyAlgId::kAes256))
    {
        LOG_ERROR << "Invalid targetAlgId";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kInvalidArgument);
    }

    return {};
}

core::Result<void> ErrorHandlerKeyDerivationFunctionCtx::ValidateSourceKeyMaterial(
    const RestrictedUseObject& sourceKM) noexcept
{
    if ((kAllowKdfMaterial & sourceKM.GetAllowedUsage()) == 0U)
    {
        LOG_ERROR << "srcKm does not have kAllowKdfMaterial set";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUsageViolation);
    }

    return {};
}

core::Result<void>
ErrorHandlerKeyDerivationFunctionCtx::ValidateSalt(std::size_t saltSize) const noexcept
{
    if (IsKeyDerivationFunctionPBKDF2(m_AlgId))
    {
        constexpr size_t kValidSeedSize{16U};
        if (saltSize < kValidSeedSize)
        {
            LOG_ERROR << "invalid salt size";
            return core::Result<void>::FromError(CryptoErrorDomain::Errc::kInvalidInputSize);
        }
    }

    if (IsKeyDerivationFunctionHKDF(m_AlgId) || IsKeyDerivationFunctionAESMP(m_AlgId))
    {
        if (saltSize == 0U)
        {
            LOG_ERROR << "invalid salt size";
            return core::Result<void>::FromError(CryptoErrorDomain::Errc::kInvalidInputSize);
        }
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
