/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerCommon.hpp"

#include "CryptoLog.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace cryp
{

ErrorHandlerCommon::ErrorHandlerCommon(CryptoAlgId algId): m_AlgId(algId)
{
}

core::Result<void> ErrorHandlerCommon::ValidateSetKeyUsage(AllowedUsageFlags checkUsage,
                                                           AllowedUsageFlags usage) noexcept
{
    LOG_DEBUG << "checkUsage=" << checkUsage << ", usage=" << usage;

    // mark validation as success if kAllowPrototypedOnly is set. validation will be done in daemon.
    if ((checkUsage != kAllowPrototypedOnly) && ((checkUsage & usage) == 0U))
    {
        LOG_ERROR << "Usage Violation";
        return core::Result<void>::FromError(CryptoErrc::kUsageViolation);
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
