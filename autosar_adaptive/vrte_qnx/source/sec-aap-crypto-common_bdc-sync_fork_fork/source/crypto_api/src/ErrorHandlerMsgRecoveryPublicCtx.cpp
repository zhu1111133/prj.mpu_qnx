/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = ValidateSetKeyUsage(key.GetAllowedUsage(), mExtensionSvc.GetAllowedUsage());
    if (res)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
        if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), m_AlgId))
        {
            LOG_ERROR << "kIncompatibleObject: incompatible key("
                      << keyPrimitiveId->GetPrimitiveId() << ") and ctx(" << m_AlgId << ") alg ids";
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
        LOG_ERROR << "kUninitializedContext: key not set";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (sigSz != SignatureSizeFromAlgId(m_AlgId))
    {
        LOG_ERROR << "kInvalidInputSize: signature data is incomplete";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
    }
    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
