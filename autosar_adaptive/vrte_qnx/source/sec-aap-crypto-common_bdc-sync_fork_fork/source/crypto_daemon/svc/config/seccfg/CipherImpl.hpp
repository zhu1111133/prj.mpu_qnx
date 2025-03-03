/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_CIPHERIMPL_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_CIPHERIMPL_HPP

#include "config/seccfg/Cipher.hpp"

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
class CipherImpl final : public Cipher
{
public:
    core::Result<std::vector<std::uint8_t>>
    Encrypt(core::Span<const uint8_t> plaintext,
            core::Span<const uint8_t> nonce,
            ipc::crypto_providers::CryptoProviderId cp,
            svc::crypto::ksp::IKeyStorageProvider& ksp,
            svc::crypto::ksp::ResourceId key) const noexcept override;

    core::Result<std::vector<std::uint8_t>>
    Decrypt(core::Span<const uint8_t> buf,
            core::Span<const uint8_t> nonce,
            ipc::crypto_providers::CryptoProviderId cp,
            svc::crypto::ksp::IKeyStorageProvider& ksp,
            svc::crypto::ksp::ResourceId key) const noexcept override;
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
