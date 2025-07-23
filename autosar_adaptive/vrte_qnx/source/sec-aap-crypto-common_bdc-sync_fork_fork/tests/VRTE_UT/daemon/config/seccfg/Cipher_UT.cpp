#include <gtest/gtest.h>

#include "MockAuthCipherProvider.hpp"
#include "MockKeyStorageProvider.hpp"
#include "config/seccfg/CipherImpl.hpp"
#include "providers/Entrypoint.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

using namespace svc::crypto;

TEST(DaemonConfigSeccfgCipher, Encrypt)
{
    config::seccfg::CipherImpl cipher;

    NiceMock<MockKeyStorageProvider> ksp;
    const std::vector<uint8_t> plaintext{1, 2, 3};
    const std::vector<uint8_t> nonce{1, 2, 3};
    const ResourceId keyId{42};

    // unsupported crypto provider
    {
        auto ciphertext = cipher.Encrypt(plaintext,
                                         nonce,
                                         ipc::crypto_providers::PROVIDER_NOT_DEFINED,
                                         ksp,
                                         keyId);
        ASSERT_FALSE(ciphertext);
    }

    // cipher SetKey fails
    {
        auto ciphertext = cipher.Encrypt(plaintext,
                                         nonce,
                                         ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                         ksp,
                                         MockAuthCipherProvider::kInvalidKeyId);
        ASSERT_FALSE(ciphertext);
    }

    // cipher Start fails
    {
        const std::vector<uint8_t> emptyNonce;
        auto ciphertext = cipher.Encrypt(plaintext,
                                         emptyNonce,
                                         ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                         ksp,
                                         keyId);
        ASSERT_FALSE(ciphertext);
    }

    // cipher Encrypt fails
    {
        const std::vector<uint8_t> emptyPlaintext;
        auto ciphertext = cipher.Encrypt(emptyPlaintext,
                                         nonce,
                                         ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                         ksp,
                                         keyId);
        ASSERT_FALSE(ciphertext);
    }

    // ok
    {
        auto ciphertext =
            cipher.Encrypt(plaintext, nonce, ipc::crypto_providers::WOLFCRYPT_PROVIDER, ksp, keyId);
        ASSERT_TRUE(ciphertext) << ciphertext.Error().Message();
    }
}

TEST(DaemonConfigSeccfgCipher, Decrypt)
{
    config::seccfg::CipherImpl cipher;

    NiceMock<MockKeyStorageProvider> ksp;
    const std::vector<uint8_t> smallBuf(5, 42); // size=5
    const std::vector<uint8_t> buf(32, 42);
    const std::vector<uint8_t> nonce(12, 42);
    const ResourceId keyId{42};

    // small input buffer
    {
        auto plaintext =
            cipher.Decrypt(smallBuf, nonce, ipc::crypto_providers::WOLFCRYPT_PROVIDER, ksp, keyId);
        ASSERT_FALSE(plaintext);
    }

    // cipher SetKey fails
    {
        auto plaintext = cipher.Decrypt(buf,
                                        nonce,
                                        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                        ksp,
                                        MockAuthCipherProvider::kInvalidKeyId);
        ASSERT_FALSE(plaintext);
    }

    // cipher Start fails
    {
        const std::vector<uint8_t> emptyNonce;
        auto plaintext =
            cipher.Decrypt(buf, emptyNonce, ipc::crypto_providers::WOLFCRYPT_PROVIDER, ksp, keyId);
        ASSERT_FALSE(plaintext);
    }

    // cipher Decrypt fails
    {
        const std::vector<uint8_t> invalidBuf(16, 42); // input with auth tag size
        auto plaintext = cipher.Decrypt(invalidBuf,
                                        nonce,
                                        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                        ksp,
                                        keyId);
        ASSERT_FALSE(plaintext);
    }

    // unsupported crypto provider
    {
        auto plaintext =
            cipher.Decrypt(buf, nonce, ipc::crypto_providers::PROVIDER_NOT_DEFINED, ksp, keyId);
        ASSERT_FALSE(plaintext);
    }

    // ok
    {
        auto plaintext =
            cipher.Decrypt(buf, nonce, ipc::crypto_providers::WOLFCRYPT_PROVIDER, ksp, keyId);
        ASSERT_TRUE(plaintext) << plaintext.Error().Message();
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
