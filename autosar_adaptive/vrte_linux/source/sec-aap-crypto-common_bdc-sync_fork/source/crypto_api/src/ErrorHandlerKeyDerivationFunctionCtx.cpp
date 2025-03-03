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
constexpr size_t kValidSeedSize = 16U;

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
    const auto initUsageFirst16Bits = (initUsage & 0x0000ffefU);
    const auto srcKeyUsageLast16Bits = (srcKeyUsage & 0xffef0000U) >> 16U;
    CLOG_INFO("initUsageFirst16Bits %x, srcKeyUsageLast16Bits : %x ",
              initUsageFirst16Bits,
              srcKeyUsageLast16Bits);
    return (initUsageFirst16Bits | srcKeyUsageLast16Bits) != srcKeyUsageLast16Bits;
}

} // namespace

core::Result<void>
ErrorHandlerKeyDerivationFunctionCtx::ValidateInit(AllowedUsageFlags initAllowedUsage,
                                                   AllowedUsageFlags sourceKeyMaterialAllowedUsage,
                                                   bool isSourceKeyMaterialSet,
                                                   CryptoAlgId targetAlgId) noexcept
{
    static_cast<void>(
        isSourceKeyMaterialSet); // static_cast added to avoid SCA warnings (unused_parameter)

    if (IsSrcKeyMaterialMoreRestrictiveThanInit(sourceKeyMaterialAllowedUsage, initAllowedUsage))
    {
        CLOG_ERROR(
            "Source key material and its allowed usage flags are more restrictive than the allowed "
            "usage flags provided by this interface !");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUsageViolation);
    }

    if ((targetAlgId != KeyAlgId::kAes128) && (targetAlgId != KeyAlgId::kAes192) &&
        (targetAlgId != KeyAlgId::kAes256))
    {
        CLOG_ERROR("Error : Invalid targetAlgId ! ");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kInvalidArgument);
    }

    return {};
}

core::Result<void> ErrorHandlerKeyDerivationFunctionCtx::ValidateSourceKeyMaterial(
    const RestrictedUseObject& sourceKM) noexcept
{
    if ((kAllowKdfMaterial & sourceKM.GetAllowedUsage()) == 0U)
    {
        CLOG_ERROR(
            "Error : The allowed usage flag kAllowKdfMaterial of the provided RestrictedUseObject "
            "is not set! ");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUsageViolation);
    }

    return {};
}

core::Result<void> ErrorHandlerKeyDerivationFunctionCtx::ValidateSalt(std::size_t saltSize) noexcept
{
    if (saltSize < kValidSeedSize)
    {
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kInvalidInputSize);
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
