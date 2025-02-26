/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_CIPHER_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_CIPHER_HPP

#include "ara/core/result.h"
#include "ara/core/span.h"
#include "ksp/IKeyStorageProvider.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
/// @brief Interface for Cipher
class Cipher
{
public:
    /// @brief Constructor
    Cipher() = default;

    /// @brief Destructor
    virtual ~Cipher() = default;

    /// @brief encrypt a plain text information
    /// @param[in] plaintext the message to be encrypted
    /// @param[in] nonce a random number used to make sure a message is unique
    /// @param[in] cp crypto provider
    /// @param[in] ksp key storage provider
    /// @param[in] key the key to be used
    /// @returns a ciphertext
    virtual core::Result<std::vector<std::uint8_t>>
    Encrypt(core::Span<const uint8_t> plaintext,
            core::Span<const uint8_t> nonce,
            ipc::crypto_providers::CryptoProviderId cp,
            svc::crypto::ksp::IKeyStorageProvider& ksp,
            svc::crypto::ksp::ResourceId key) const noexcept = 0;

    /// @brief decrypt information
    /// @param[in] buf the ciphertext to be decrypted
    /// @param[in] nonce  a random number used to make sure a message is unique
    /// @param[in] cp crypto provider
    /// @param[in] ksp key storage provider
    /// @param[in] key the key to be used
    /// @returns a plaintext
    virtual core::Result<std::vector<std::uint8_t>>
    Decrypt(core::Span<const uint8_t> buf,
            core::Span<const uint8_t> nonce,
            ipc::crypto_providers::CryptoProviderId cp,
            svc::crypto::ksp::IKeyStorageProvider& ksp,
            svc::crypto::ksp::ResourceId key) const noexcept = 0;

protected:
    /// @brief Copy-constructor
    Cipher(const Cipher&) = default;

    /// @brief Assignment operator
    Cipher& operator=(const Cipher&) = default;

    /// @brief Move-constructor
    Cipher(Cipher&&) = default;

    /// @brief Move assignment operator
    Cipher& operator=(Cipher&&) = default;
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
