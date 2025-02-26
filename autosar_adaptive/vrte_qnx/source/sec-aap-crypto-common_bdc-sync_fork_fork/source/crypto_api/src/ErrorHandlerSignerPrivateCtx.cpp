/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerSignerPrivateCtx.hpp"
#include "AlgIdFuncs.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

core::Result<void> ErrorHandlerSignerPrivateCtx::ValidateSignPrehashed(const HashFunctionCtx& hash,
                                                                       bool isKeySet) const
{
    if (!hash.GetDigestService()->IsFinished())
    {
        LOG_ERROR << "HashContext not finished";
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotFinished);
    }

    if (!isKeySet)
    {
        LOG_ERROR << "Uninitialized context. Key not set";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    // NOTE: Ignored for now since no algorithm uses the optional context param
    // if (contextSize != SignatureSizeFromAlgId(m_AlgId))
    // {
    //     LOG_ERROR <<"kInvalidInputSize";
    //     return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    // }
    if (!IsSignAlgIdCompatibleWithHashAlgId(m_AlgId, hash.GetCryptoPrimitiveId()->GetPrimitiveId()))
    {
        LOG_ERROR << "Incompatible AlgIds";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerSignerPrivateCtx::ValidateSign(bool emptyValue, bool isKeySet)
{
    if (!isKeySet)
    {
        LOG_ERROR << "Uninitialized context. Key not set";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (emptyValue)
    {
        LOG_ERROR << "Empty value";
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }

    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerSignerPrivateCtx::ValidateSignPrehashedValue(CryptoAlgId hashAlgId,
                                                                            size_t hashValueSize,
                                                                            bool isKeySet) const
{
    if (!isKeySet)
    {
        LOG_ERROR << "Uninitialized context. Key not set";
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (hashValueSize != DigestSizeFromAlgId(m_AlgId))
    {
        LOG_ERROR << "unexpected hash size:" << hashValueSize;
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if (!IsSignAlgIdCompatibleWithHashAlgId(m_AlgId, hashAlgId))
    {
        LOG_ERROR << "Incompatible hash AlgId:" << hashAlgId;
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerSignerPrivateCtx::ValidateSetKey(AllowedUsageFlags keyUsage,
                                                                CryptoAlgId keyAlgId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = ValidateSetKeyUsage(keyUsage, kAllowSignature);
    if (res)
    {
        if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyAlgId, m_AlgId))
        {
            LOG_ERROR << "kIncompatibleArguments: incompatible key and ctx algIds";
            return core::Result<void>::FromError(CryptoErrc::kIncompatibleArguments);
        }
    }
    return res;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
