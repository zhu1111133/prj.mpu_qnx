#include "ErrorHandlerSigEncodePrivateCtx.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "base_id_types.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerSigEncodePrivateCtx::ErrorHandlerSigEncodePrivateCtx(CryptoAlgId algId,
                                                                 ExtensionService* extSvc):
    ErrorHandlerCommon(algId),
    mExtSvc{extSvc}
{
}

core::Result<void> ErrorHandlerSigEncodePrivateCtx::ValidateSetKey(const PrivateKey& key) const
{
    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
    {
        CLOG_ERROR("kIncompatibleObject: incompatible key(%lu) and ctx(%lu) alg ids",
                   keyPrimitiveId->GetPrimitiveId(),
                   m_AlgId);
        return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
    }
    auto err = ErrorHandlerCommon::ValidateSetKeyUsage(key.GetAllowedUsage(), kAllowSignature);
    if (!err)
    {
        return err;
    }
    return {};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerSigEncodePrivateCtx::ValidateSignAndEncode(ReadOnlyMemRegion in) const
{
    if (in.empty())
    {
        CLOG_ERROR("invalid input size");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if (!mExtSvc->IsKeyAvailable())
    {
        CLOG_ERROR("Uninitialized context. Key not set");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUninitializedContext);
    }
    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
