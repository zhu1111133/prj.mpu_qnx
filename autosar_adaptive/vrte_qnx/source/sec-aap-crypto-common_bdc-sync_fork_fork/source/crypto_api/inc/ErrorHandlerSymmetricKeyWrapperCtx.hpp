/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERSYMMETRICKEYWRAPPER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERSYMMETRICKEYWRAPPER_HPP_

#include "ErrorHandlerCommon.hpp"
#include "ExtensionServiceImpl.hpp"
#include "ara/crypto/cryp/cryobj/secret_seed.h"
#include "ara/crypto/cryp/cryobj/symmetric_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for SymmetricKeyWrapperCtx
class ErrorHandlerSymmetricKeyWrapperCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor
    ErrorHandlerSymmetricKeyWrapperCtx(CryptoAlgId algId, ExtensionServiceImpl& extensionService);

    /// @brief Validate ara::crypto::cry::SymmetricKeyWrapperCtx::SetKey() call
    /// @param key
    /// @param transform
    /// @error SecurityErrorDomain::Errc::kInvalidArgument
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    core::Result<void> ValidateSetKey(const SymmetricKey& key, CryptoTransform transform) noexcept;

    /// @brief Validate ara::crypto::cryp::SymetricKeyWrapperCtx::WrapKeyMaterial() call
    /// @param key
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    core::Result<core::Vector<core::Byte>>
    ValidateWrapKeyMaterial(const RestrictedUseObject& key) const noexcept;

    /// @brief Validate ara::crypto::cryp::SymetricKeyWrapperCtx::UnwrapKey() call
    /// @param wrappedKey
    /// @param algId
    /// @param allowedUsage
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    core::Result<RestrictedUseObject::Uptrc>
    ValidateUnwrapKey(ReadOnlyMemRegion wrappedKey,
                      CryptoAlgId algId,
                      AllowedUsageFlags allowedUsage) const noexcept;

    /// @brief Validate ara::crypto::cryp::SymetricKeyWrapperCtx::UnwrapSeed() call
    /// @param wrappedSeed
    /// @param targetAlgId
    /// @param allowedUsage
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    /// @error SecurityErrorDomain::Errc::kInvalidInputSize
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    core::Result<SecretSeed::Uptrc>
    ValidateUnwrapSeed(ReadOnlyMemRegion wrappedSeed,
                       CryptoAlgId targetAlgId,
                       SecretSeed::Usage allowedUsage) const noexcept;

private:
    /// @brief reference to ExtensionServiceImpl
    ExtensionServiceImpl& mExtensionService;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
