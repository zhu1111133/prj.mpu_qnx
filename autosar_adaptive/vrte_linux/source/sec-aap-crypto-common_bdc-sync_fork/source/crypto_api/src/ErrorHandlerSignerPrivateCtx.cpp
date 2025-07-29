#include "ErrorHandlerSignerPrivateCtx.hpp"
#include "AlgIdFuncs.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerSignerPrivateCtx::ErrorHandlerSignerPrivateCtx(CryptoAlgId algId):
    ErrorHandlerCommon(algId)
{
}

core::Result<void> ErrorHandlerSignerPrivateCtx::ValidateSignPrehashed(const HashFunctionCtx& hash,
                                                                       bool isKeySet) const
{
    if (!hash.GetDigestService()->IsFinished())
    {
        CLOG_ERROR("HashContext not finished");
        return core::Result<void>::FromError(CryptoErrc::kProcessingNotFinished);
    }

    if (!isKeySet)
    {
        CLOG_ERROR("Uninitialized context. Key not set");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    // NOTE: Ignored for now since no algorithm uses the optional context param
    // if (contextSize != SignatureSizeFromAlgId(m_AlgId))
    // {
    //     CLOG_ERROR("kInvalidInputSize");
    //     return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    // }
    if (!IsSignAlgIdCompatibleWithHashAlgId(m_AlgId, hash.GetCryptoPrimitiveId()->GetPrimitiveId()))
    {
        CLOG_ERROR("Incompatible AlgIds");
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerSignerPrivateCtx::ValidateSign(bool emptyValue, bool isKeySet)
{
    if (!isKeySet)
    {
        CLOG_ERROR("Uninitialized context. Key not set");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (emptyValue)
    {
        CLOG_ERROR("Empty value");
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
        CLOG_ERROR("Uninitialized context. Key not set");
        return core::Result<void>::FromError(CryptoErrc::kUninitializedContext);
    }
    if (hashValueSize != DigestSizeFromAlgId(m_AlgId))
    {
        CLOG_ERROR("unexpected hash size: %zu", hashValueSize);
        return core::Result<void>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if (!IsSignAlgIdCompatibleWithHashAlgId(m_AlgId, hashAlgId))
    {
        CLOG_ERROR("Incompatible hash AlgId: %lu", hashAlgId);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    return core::Result<void>::FromValue();
}

core::Result<void> ErrorHandlerSignerPrivateCtx::ValidateSetKey(AllowedUsageFlags keyUsage,
                                                                CryptoAlgId keyAlgId) const
{
    auto res = ValidateSetKeyUsage(keyUsage, kAllowSignature);
    if (res)
    {
        if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyAlgId, m_AlgId))
        {
            CLOG_ERROR("kIncompatibleArguments: incompatible key and ctx algIds");
            return core::Result<void>::FromError(CryptoErrc::kIncompatibleArguments);
        }
    }
    return res;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
