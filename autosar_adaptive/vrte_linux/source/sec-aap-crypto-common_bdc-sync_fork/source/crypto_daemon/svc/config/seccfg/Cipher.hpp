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
class Cipher
{
public:
    Cipher() = default;

    virtual ~Cipher() = default;

    virtual core::Result<std::vector<std::uint8_t>>
    Encrypt(core::Span<const uint8_t> plaintext,
            core::Span<const uint8_t> nonce,
            ipc::crypto_providers::CryptoProviderId cp,
            svc::crypto::keystore::IKeyStorageProvider& ksp,
            svc::crypto::keystore::ResourceId key) const noexcept = 0;

    virtual core::Result<std::vector<std::uint8_t>>
    Decrypt(core::Span<const uint8_t> buf,
            core::Span<const uint8_t> nonce,
            ipc::crypto_providers::CryptoProviderId cp,
            svc::crypto::keystore::IKeyStorageProvider& ksp,
            svc::crypto::keystore::ResourceId key) const noexcept = 0;

protected:
    Cipher(const Cipher&) = default;
    Cipher& operator=(const Cipher&) = default;
    Cipher(Cipher&&) = default;
    Cipher& operator=(Cipher&&) = default;
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
