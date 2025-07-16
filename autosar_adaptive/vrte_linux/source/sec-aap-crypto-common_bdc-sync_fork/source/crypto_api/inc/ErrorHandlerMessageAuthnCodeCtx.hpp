#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERMESSAGEAUTHNCODE_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERMESSAGEAUTHNCODE_HPP_

#include "DigestServiceImpl.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ara/crypto/cryp/cryobj/secret_seed.h"
#include "ara/crypto/cryp/cryobj/signature.h"
#include "ara/crypto/cryp/cryobj/symmetric_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class ErrorHandlerMessageAuthnCode : public ErrorHandlerCommon
{
public:
    /// @brief Constructor.
    ErrorHandlerMessageAuthnCode(CryptoAlgId algId, DigestServiceImpl& digestSvc);

    /// @brief Validates if the context was propperly initialized.
    /// @param[in] iv
    core::Result<void> ValidateStart(ReadOnlyMemRegion iv) const;

    /// @brief Validates if the context was propperly initialized.
    /// @param[in] iv
    core::Result<void> ValidateStart(const SecretSeed& iv) const;

    /// @brief Validates the option to update the context.
    core::Result<void> ValidateUpdate() const;

    /// @brief Validates the option to finish the calculations.
    core::Result<Signature::Uptrc> ValidateFinish() const;

    /// @brief Validates the option to retrieve the calculated digest.
    core::Result<core::Vector<core::Byte>> ValidateGetDigest() const;

    /// @brief Validates the compatibility of the user key with the usage and type
    /// associated with the context
    /// @param[in] key
    /// @param[in] transform
    core::Result<void> ValidateSetKey(const SymmetricKey& key, CryptoTransform transform) const;

    /// @brief Validates the option to check the calculated digest against an expected "signature" object.
    /// @param[in] expected
    core::Result<bool> ValidateCheck(const Signature& expected) const;

private:
    DigestServiceImpl& mDigestSvc;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
