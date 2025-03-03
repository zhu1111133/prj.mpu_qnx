/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerHashFunctionCtx.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace cryp
{

ErrorHandlerHashFunctionCtx::ErrorHandlerHashFunctionCtx(CryptoAlgId iAlgId,
                                                         DigestServiceImpl& digestService):
    ErrorHandlerCommon(iAlgId),
    m_DigestService(digestService)
{
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateFinish() const
{
    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart(ReadOnlyMemRegion iv) const
{
    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart() const
{
    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateStart(const SecretSeed& iv) const
{
    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateUpdate() const
{
    return {};
}

core::Result<void> ErrorHandlerHashFunctionCtx::ValidateGetDigest() const
{
    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
