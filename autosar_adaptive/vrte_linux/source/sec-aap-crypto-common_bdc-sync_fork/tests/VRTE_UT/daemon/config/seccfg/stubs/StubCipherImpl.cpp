#include "ara/crypto/common/crypto_error_domain.h"
#include "config/seccfg/CipherImpl.hpp"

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
core::Result<std::vector<std::uint8_t>>
CipherImpl::Encrypt(core::Span<const uint8_t> plaintext,
                    core::Span<const uint8_t> nonce,
                    ipc::crypto_providers::CryptoProviderId cp,
                    svc::crypto::keystore::IKeyStorageProvider& ksp,
                    svc::crypto::keystore::ResourceId key) const noexcept
{
    return core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kInvalidArgument);
}

core::Result<std::vector<std::uint8_t>>
CipherImpl::Decrypt(core::Span<const uint8_t> buf,
                    core::Span<const uint8_t> nonce,
                    ipc::crypto_providers::CryptoProviderId cp,
                    svc::crypto::keystore::IKeyStorageProvider& ksp,
                    svc::crypto::keystore::ResourceId key) const noexcept
{
    return core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kInvalidArgument);
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
