#ifndef DAEMON_CONFIG_SECCFG_MOCKCIPHER_HPP
#define DAEMON_CONFIG_SECCFG_MOCKCIPHER_HPP

#include <gmock/gmock.h>

#include "config/seccfg/Cipher.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;

class MockCipher : public config::seccfg::Cipher
{
public:
    MockCipher()
    {
        ON_CALL(*this, Encrypt)
            .WillByDefault(Return(core::Result<std::vector<std::uint8_t>>::FromValue()));
        ON_CALL(*this, Decrypt)
            .WillByDefault(Return(core::Result<std::vector<std::uint8_t>>::FromValue()));
    }

    MOCK_METHOD(core::Result<std::vector<std::uint8_t>>,
                Encrypt,
                (core::Span<const uint8_t> plaintext,
                 core::Span<const uint8_t> nonce,
                 ipc::crypto_providers::CryptoProviderId cp,
                 svc::crypto::keystore::IKeyStorageProvider& ksp,
                 svc::crypto::keystore::ResourceId key),
                (const, noexcept, override));

    MOCK_METHOD(core::Result<std::vector<std::uint8_t>>,
                Decrypt,
                (core::Span<const uint8_t> buf,
                 core::Span<const uint8_t> nonce,
                 ipc::crypto_providers::CryptoProviderId cp,
                 svc::crypto::keystore::IKeyStorageProvider& ksp,
                 svc::crypto::keystore::ResourceId key),
                (const, noexcept, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
