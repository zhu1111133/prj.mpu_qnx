/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERAUTHCIPHER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERAUTHCIPHER_HPP_

#include "DigestServiceImpl.hpp"
#include "ErrorHandlerCommon.hpp"
#include "SecretSeedImpl.hpp"
#include "ara/core/result.h"
#include "ara/crypto/cryp/cryobj/symmetric_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ErrorHandler for AuthCipherCtx
class ErrorHandlerAuthCipher : public ErrorHandlerCommon
{
public:
    /// @brief Constructor.
    ErrorHandlerAuthCipher(CryptoAlgId algId, DigestServiceImpl& digestService);

    /// @brief Validate if the key has been set for transformation.
    core::Result<void> ValidateSetKey(const SymmetricKey& key, CryptoTransform transform) const;

    /// @brief Validate if the key has been set for transformation.
    core::Result<void> ValidateGetTransformation() const;

    /// @brief Check if digest service started but not finished to allow update of associated data.
    core::Result<void> ValidateUpdateAssociatedData() const;

    /// @brief Check if digest service is not started and size if aligned to 16 block size.
    /// @param[in] size  size of the key
    core::Result<void> ValidateProcessConfidentialData() const;

    /// @brief Check if digest service is not started and size if aligned to 16 block size.
    /// @param[in] size  size of the key
    core::Result<void> ValidateProcessConfidentialDataVoid() const;

    /// @brief Check if the digest calculation was not finished.
    core::Result<void> ValidateGetDigest() const;

    /// @brief Check if the digest calculation was not finished.
    core::Result<bool> ValidateCheck() const;

    /// @brief Check if key is set and validate allowed usage flags.
    /// @param[in] iv  secret seed
    core::Result<void> ValidateStartSecretSeed(const SecretSeed& iv) const;

    /// @brief Verify if start was done.
    core::Result<void> ValidateStart(ReadOnlyMemRegion iv) const;

    /// @brief Verifies the expected tag size
    static core::Result<void> ValidateExpectedTag(core::Optional<ReadOnlyMemRegion> optionalTag);

    /// @brief Verifies ProcessSingleShot arguments
    core::Result<std::size_t>
    ValidateProcessSingleShot(ReadOnlyMemRegion dataIn,
                              ReadWriteMemRegion dataOut,
                              ReadWriteMemRegion macInOut,
                              core::Optional<ReadOnlyMemRegion> iv) noexcept;

private:
    /// @brief Verify if algId used needs an IV
    bool isIvNeeded() const;

    /// @brief reference to DigestServiceImpl
    DigestServiceImpl& m_DigestService;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
