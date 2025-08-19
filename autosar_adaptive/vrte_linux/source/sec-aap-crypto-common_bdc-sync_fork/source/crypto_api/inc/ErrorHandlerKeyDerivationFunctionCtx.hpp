#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKDF_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKDF_HPP_

#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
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
    /// @error CryptoErrorDomain::Errc::kUninitializedContext
    template<typename T>
    core::Result<std::unique_ptr<const T>> static ValidateDeriveKey(
        bool isInit,
        std::size_t saltSize,
        std::uint32_t configIteration) noexcept;

    /// @brief Validate allowed usage for ara::crypto::cry::KeyDerivationFunctionCtx::Init() call
    /// @param initAllowedUsage allowed usage flags
    /// @error CryptoErrorDomain::Errc::kUsageViolation
    static core::Result<void> ValidateInit(AllowedUsageFlags initAllowedUsage,
                                           AllowedUsageFlags sourceKeyMaterialAllowedUsage,
                                           bool isSourceKeyMaterialSet,
                                           CryptoAlgId targetAlgId) noexcept;

    static core::Result<void>
    ValidateSourceKeyMaterial(const RestrictedUseObject& sourceKM) noexcept;
    static core::Result<void> ValidateSalt(std::size_t saltSize) noexcept;

private:
    AllowedUsageFlags m_allowedUsage;
};

template<typename T>
core::Result<std::unique_ptr<const T>>
ErrorHandlerKeyDerivationFunctionCtx::ValidateDeriveKey(bool isInit,
                                                        std::size_t saltSize,
                                                        std::uint32_t configIteration) noexcept
{
    DEF_FUN_LOG
    if (!isInit)
    {
        LOG_ERROR("Error : Uninitialized context. Init() not called ! ");
        return core::Result<std::unique_ptr<const T>>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    if (saltSize == 0U)
    {
        LOG_ERROR("Error : Uninitialized context. AddSalt() not called, salt size :  ", saltSize);
        return core::Result<std::unique_ptr<const T>>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    if (configIteration == 0U)
    {
        LOG_ERROR("Error : Uninitialized context. ConfigIterations not called, iterations : ",
                  configIteration);
        return core::Result<std::unique_ptr<const T>>::FromError(
            CryptoErrorDomain::Errc::kUninitializedContext);
    }

    return {nullptr};
}

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERKDF_HPP_
