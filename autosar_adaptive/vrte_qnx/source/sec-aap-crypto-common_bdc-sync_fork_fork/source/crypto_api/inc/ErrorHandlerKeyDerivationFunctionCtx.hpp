/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKDF_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKDF_HPP_

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ExtensionServiceImpl.hpp"
#include "ara/core/result.h"
#include "base_id_types.h"
#include "cryobj/secret_seed.h"
#include "cryobj/symmetric_key.h"
#include "crypto_error_domain.h"
#include <cstdint>
#include <memory>

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for KeyDerivationFunctionCtx
class ErrorHandlerKeyDerivationFunctionCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor
    ErrorHandlerKeyDerivationFunctionCtx(CryptoAlgId algId, AllowedUsageFlags allowedUsage):
        ErrorHandlerCommon(algId),
        m_allowedUsage(allowedUsage)
    {
    }

    /// @brief Validate ara::crypto::cry::KeyDerivationFunctionCtx::DeriveKey() call
    /// @param isInit flag that indicates if ctx is initialized
    /// @error CryptoErrc::kUninitializedContext
    template<typename T>
    core::Result<std::unique_ptr<const T>>
    ValidateDeriveKey(bool isInit,
                      std::size_t saltSize,
                      std::uint32_t configIteration) const noexcept;

    /// @brief Validate allowed usage for ara::crypto::cry::KeyDerivationFunctionCtx::Init() call
    /// @param initAllowedUsage allowed usage flags
    /// @error CryptoErrc::kUsageViolation
    static core::Result<void> ValidateInit(AllowedUsageFlags initAllowedUsage,
                                           AllowedUsageFlags sourceKeyMaterialAllowedUsage,
                                           CryptoAlgId targetAlgId) noexcept;

    /// @brief Validate ara::crypto::cry::KeyDerivationFunctionCtx::ValidateSourceKeyMaterial() call
    static core::Result<void>
    ValidateSourceKeyMaterial(const RestrictedUseObject& sourceKM) noexcept;

    core::Result<void> ValidateSalt(std::size_t saltSize) const noexcept;

private:
    /// @brief KeyDerivationFunctionCtx::m_allowedUsage member variable
    AllowedUsageFlags m_allowedUsage{};
};

template<typename T>
core::Result<std::unique_ptr<const T>> ErrorHandlerKeyDerivationFunctionCtx::ValidateDeriveKey(
    bool isInit,
    std::size_t saltSize,
    std::uint32_t configIteration) const noexcept
{
    if (!isInit)
    {
        LOG_ERROR << "Uninitialized context. Init() not called!";
        return core::Result<std::unique_ptr<const T>>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (saltSize == 0U)
    {
        LOG_ERROR << "Uninitialized context. AddSalt() not called, salt size:" << saltSize;
        return core::Result<std::unique_ptr<const T>>::FromError(CryptoErrc::kUninitializedContext);
    }

    if (IsKeyDerivationFunctionPBKDF2(m_AlgId))
    {
        if (configIteration == 0U)
        {
            LOG_ERROR << "Uninitialized context. ConfigIterations not called, iterations:"
                      << configIteration;
            return core::Result<std::unique_ptr<const T>>::FromError(
                CryptoErrc::kUninitializedContext);
        }
    }

    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKDF_HPP_
