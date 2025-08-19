/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerDecryptorPrivateCtx.hpp"
#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "base_id_types.h"
#include "crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerDecryptorPrivateCtx::ErrorHandlerDecryptorPrivateCtx(CryptoAlgId algId,
                                                                 CryptoServiceImpl& cryptoService):
    ErrorHandlerCommon(algId),
    mCryptoService(cryptoService)
{
}

core::Result<void> ErrorHandlerDecryptorPrivateCtx::ValidateSetKey(std::uint32_t checkUsage,
                                                                   std::uint32_t usage) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = ValidateSetKeyUsage(checkUsage, usage);
    if (!err)
    {
        return err;
    }

    return {};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerDecryptorPrivateCtx::ValidateProcessBlock(bool isInit,
                                                      bool suppressPadding,
                                                      std::size_t inSize) const noexcept
{
    if (!isInit)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUninitializedContext);
    }

    switch (m_AlgId)
    {
    case CtxAlgId::DEC_RSA_2048:
    {
        if (inSize != KeySizeFromAlgId(m_AlgId))
        {
            return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
                CryptoErrc::kInvalidInputSize);
        }
        break;
    }
    case CtxAlgId::DEC_RSA_2048_PKCS1_v1_5:
    {
        if (suppressPadding)
        {
            if (inSize != KeySizeFromAlgId(m_AlgId))
            {
                return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
                    CryptoErrc::kInvalidInputSize);
            }
        }
        else
        {
            if (inSize == 0U)
            {
                return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
                    CryptoErrc::kInvalidInputSize);
            }
        }
        break;
    }
    default:
        break;
    }

    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
