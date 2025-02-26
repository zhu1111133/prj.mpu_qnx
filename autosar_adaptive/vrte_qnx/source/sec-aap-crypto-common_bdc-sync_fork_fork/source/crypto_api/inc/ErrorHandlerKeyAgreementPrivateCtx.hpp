/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLUDE_ERRORHANDLERKEYAGREEMENTPRIVATECTX
#define ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLUDE_ERRORHANDLERKEYAGREEMENTPRIVATECTX

#include "ErrorHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/crypto/cryp/cryobj/private_key.h"
#include "cryobj/private_key.h"
#include "cryobj/secret_seed.h"
#include "cryobj/symmetric_key.h"
#include <cstdint>

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for KeyAgreementPrivateCtx
class ErrorHandlerKeyAgreementPrivateCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor
    using ErrorHandlerCommon::ErrorHandlerCommon;

    /// @brief Validate call of KeyAgreementPrivateCtx::AgreeSeed()
    /// @param isInit
    /// @param algId
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    /// @error SecurityErrorDomain::Errc::kIncompatibleObject
    core::Result<SecretSeed::Uptrc> ValidateAgreeSeed(const bool isInit,
                                                      const PublicKey& otherSideKey) const noexcept;

    /// @brief Validate call of KeyAgreementPrivateCtx::AgreeKey()
    /// @param isInit
    /// @param algId
    /// @error SecurityErrorDomain::Errc::kUninitializedContext
    /// @error SecurityErrorDomain::Errc::kIncompatibleObject
    core::Result<SymmetricKey::Uptrc>
    ValidateAgreeKey(const bool isInit, const PublicKey& otherSideKey) const noexcept;

    /// @brief Validate call of KeyAgreementPrivateCtx::SetKey()
    /// @param private key
    /// @error SecurityErrorDomain::Errc::kUsageViolation
    core::Result<void> ValidateSetKey(const PrivateKey& key) const noexcept;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLUDE_ERRORHANDLERKEYAGREEMENTPRIVATECTX
