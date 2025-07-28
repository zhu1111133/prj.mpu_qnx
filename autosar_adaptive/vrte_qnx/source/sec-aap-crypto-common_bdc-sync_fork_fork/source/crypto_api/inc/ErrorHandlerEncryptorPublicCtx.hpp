/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_API_INLCUDE_ERRORHANDLERENCRYPTORPUBLICCTX
#define ADAPTIVE_CRYPTO_LIBS_SRC_API_INLCUDE_ERRORHANDLERENCRYPTORPUBLICCTX

#include "CryptoServiceImpl.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ara/core/vector.h"
#include "base_id_types.h"
#include <cstdint>

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for EncryptorPublicCtx
class ErrorHandlerEncryptorPublicCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor.
    ErrorHandlerEncryptorPublicCtx(CryptoAlgId algId, CryptoServiceImpl& cryptoService);

    /// @brief Validate EncryptorPublicCtx::SetKey. Returns an error or an empty Result
    /// @param checkUsage Usage flags to check against
    /// @param usage The key's usage flags
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    static ara::core::Result<void> ValidateSetKey(std::uint32_t checkUsage,
                                           std::uint32_t usage) noexcept;

    /// @brief Validate EncryptorPublicCtx::ProcessBlock. Returns an error or an empty Result
    /// @param isInit Flag to check if the ctx is initialized
    /// @param inSize Size of input buffer
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// SecurityErrorDomain::Errc::kUninitializedContext
    ara::core::Result<ara::core::Vector<ara::core::Byte>>
    static ValidateProcessBlock(bool isInit, bool suppressPadding, std::size_t inSize) noexcept;

private:
    /// @brief reference to CryptoServiceImpl
    CryptoServiceImpl& mCryptoService;
};
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_API_INLCUDE_ERRORHANDLERENCRYPTORPUBLICCTX
