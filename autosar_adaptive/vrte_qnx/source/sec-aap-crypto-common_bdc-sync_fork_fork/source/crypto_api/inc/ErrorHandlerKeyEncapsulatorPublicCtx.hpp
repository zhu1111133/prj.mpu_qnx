/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKEYENCAPSULATORPUBLICTX
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKEYENCAPSULATORPUBLICTX

#include "ErrorHandlerCommon.hpp"
#include "ExtensionServiceImpl.hpp"
#include "ara/core/result.h"
#include "key_encapsulator_public_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for KeyEncapsulatorPublicCtx
class ErrorHandlerKeyEncapsulatorPublicCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor.
    ErrorHandlerKeyEncapsulatorPublicCtx(CryptoAlgId algId, ExtensionServiceImpl& extensionService):
        ErrorHandlerCommon(algId),
        mExtensionService(extensionService)
    {
    }

    /// @brief Validates the option to encapsulate a Key Encryption Key (KEK).
    /// @param[in] kdf The KeyDerivationFunctionCtx
    /// @param[in] kekAlgId The key encryption key algorithm ID
    /// @param[in] isKeyingDataAvailable KeyingData availability
    core::Result<ara::core::Vector<core::Byte>>
    ValidateEncapsulate(KeyDerivationFunctionCtx& kdf,
                        CryptoAlgId kekAlgId,
                        bool isKeyingDataAvailable) const noexcept;

    /// @brief Validates the option to set a key to be used by the context.
    /// @param[in] checkUsage The valid usage of a transormation
    /// @param[in] usage The usage associated with the key
    /// @param[in] type The type of the key
    // core::Result<void> ValidateSetKey(std::uint32_t checkUsage,
    //                                   std::uint32_t usage,
    //                                   CryptoObjectType type) const noexcept;
    core::Result<void> ValidateSetKey(const PublicKey& key) const noexcept;

    /// @brief Validate KeyEncapsulatorPublicCtx::AddKeyingData. Returns an error or an empty Result
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    /// SecurityErrorDomain::Errc::kInvalidInputSize
    static core::Result<void> ValidateAddKeyingData(const RestrictedUseObject& keyingData) noexcept;

private:
    /// @brief reference to ExtensionServiceImpl
    ExtensionServiceImpl& mExtensionService;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKEYENCAPSULATORPUBLICTX
