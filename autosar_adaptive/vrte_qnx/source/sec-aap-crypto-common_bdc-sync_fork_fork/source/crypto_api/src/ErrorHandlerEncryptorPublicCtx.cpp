/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerEncryptorPublicCtx.hpp"
#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "base_id_types.h"
#include "crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
ErrorHandlerEncryptorPublicCtx::ErrorHandlerEncryptorPublicCtx(CryptoAlgId algId,
                                                               CryptoServiceImpl& cryptoService):
    ErrorHandlerCommon(algId),
    mCryptoService(cryptoService)
{
}

ara::core::Result<void>
ErrorHandlerEncryptorPublicCtx::ValidateSetKey(std::uint32_t checkUsage,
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
ara::core::Result<ara::core::Vector<ara::core::Byte>>
ErrorHandlerEncryptorPublicCtx::ValidateProcessBlock(bool isInit,
                                                     bool suppressPadding,
                                                     std::size_t inSize) noexcept
{
    static_cast<void>(suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!isInit)
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kUninitializedContext);
    }

    if (inSize == 0U)
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kInvalidInputSize);
    }

    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
