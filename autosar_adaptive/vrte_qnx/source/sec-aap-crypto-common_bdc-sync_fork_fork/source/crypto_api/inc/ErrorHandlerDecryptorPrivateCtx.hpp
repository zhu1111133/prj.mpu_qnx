/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLUDE_ERRORHANDLERDECRYPTORPRIVATECTX
#define ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLUDE_ERRORHANDLERDECRYPTORPRIVATECTX

#include "CryptoServiceImpl.hpp"
#include "ErrorHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for DecryptorPrivateCtx
class ErrorHandlerDecryptorPrivateCtx : public ErrorHandlerCommon
{
public:
    /// @brief ErrorHandlerDecryptorPrivateCtx ctor
    /// @param algId
    ErrorHandlerDecryptorPrivateCtx(CryptoAlgId algId, CryptoServiceImpl& cryptoService);

    /// @brief Validate DecryptorPrivateCtx::SetKey. Returns an error or an empty Result
    /// @param checkUsage Usage flags to check against
    /// @param usage The key's usage flags
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    /// @error SecurityErrorDomain::Errc::kIncompatibleObject
    static core::Result<void> ValidateSetKey(std::uint32_t checkUsage, std::uint32_t usage) noexcept;

    /// @brief Validate DecryptorPrivateCtx::ProcessBlock. Returns an error or an empty Result
    /// @param isInit Flag to check if the ctx is initialized
    /// @param inSize Size of input buffer
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// SecurityErrorDomain::Errc::kUninitializedContext
    core::Result<core::Vector<core::Byte>>
    ValidateProcessBlock(bool isInit, bool suppressPadding, std::size_t inSize) const noexcept;

private:
    /// @brief reference to CryptoServiceImpl
    CryptoServiceImpl& mCryptoService;
};
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLUDE_ERRORHANDLERDECRYPTORPRIVATECTX
