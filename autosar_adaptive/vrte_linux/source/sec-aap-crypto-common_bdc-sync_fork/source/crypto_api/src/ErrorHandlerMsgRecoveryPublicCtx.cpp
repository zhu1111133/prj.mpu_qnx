#include "ErrorHandlerMsgRecoveryPublicCtx.hpp"
#include "AlgIdFuncs.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerMsgRecoveryPublicCtx::ErrorHandlerMsgRecoveryPublicCtx(
    CryptoAlgId algId,
    const ExtensionServiceImpl& extensionSvc):
    ErrorHandlerCommon{algId},
    mExtensionSvc{extensionSvc}
{
}

core::Result<void> ErrorHandlerMsgRecoveryPublicCtx::ValidateSetKey(const PublicKey& key) const
{
    auto res = ValidateSetKeyUsage(key.GetAllowedUsage(), mExtensionSvc.GetAllowedUsage());
    if (res)
    {
        const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
        if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
        {
            CLOG_ERROR("kIncompatibleObject: incompatible key(%lu) and ctx(%lu) alg ids",
                       keyPrimitiveId->GetPrimitiveId(),
                       m_AlgId);
            return core::Result<void>::FromError(CryptoErrc::kIncompatibleObject);
        }
    }
    return res;
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerMsgRecoveryPublicCtx::ValidateDecodeAndVerify(std::size_t sigSz) const
{
    if (!mExtensionSvc.IsKeyAvailable())
    {
        CLOG_ERROR("kUninitializedContext: key not set");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (sigSz != SignatureSizeFromAlgId(m_AlgId))
    {
        CLOG_ERROR("kInvalidInputSize: signature data is incomplete");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
    }
    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
