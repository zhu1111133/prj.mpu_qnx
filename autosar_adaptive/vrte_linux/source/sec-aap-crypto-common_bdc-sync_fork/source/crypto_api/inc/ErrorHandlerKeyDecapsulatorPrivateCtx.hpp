#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDECAPSULATORPRIVATECTXERRORHANDLER
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDECAPSULATORPRIVATECTXERRORHANDLER

#include "AlgId.hpp"
#include "ErrorHandlerCommon.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "ara/core/result.h"
#include "ara/crypto/cryp/cryobj/private_key.h"
#include "cryobj/secret_seed.h"
#include "cryobj/symmetric_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class ErrorHandlerKeyDecapsulatorPrivateCtx : public ErrorHandlerCommon
{
public:
    /// @brief Constructor.
    explicit ErrorHandlerKeyDecapsulatorPrivateCtx(CryptoAlgId algId);

    /// @brief Validates the option to decapsulate a Seed
    /// @param[in] isInit the state of the context
    static core::Result<SecretSeed::Uptrc> ValidateDecapsulateSeed(const bool isInit,
                                                            ReadOnlyMemRegion input) noexcept;

    /// @brief Validates the option to decapsulate a Key Encryption Key (KEK).
    /// @param[in] isInit the state of the context
    /// @param[in] inSize the size of the buffer
    /// @param[in] encSize the encoded size
    /// @param[in] kekAlgId the KeK algirithm ID
    core::Result<SymmetricKey::Uptrc>
    static ValidateDecapsulateKey(const bool isInit,
                           const ReadOnlyMemRegion input,
                           const KeyDerivationFunctionCtx& kdf,
                           const CryptoAlgId kekAlgId) noexcept;
    core::Result<void> ValidateSetKey(const PrivateKey& key) const noexcept;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDECAPSULATORPRIVATECTXERRORHANDLER
