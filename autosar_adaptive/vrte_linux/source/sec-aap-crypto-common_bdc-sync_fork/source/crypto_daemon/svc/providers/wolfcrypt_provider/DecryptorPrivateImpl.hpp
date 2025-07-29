#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_DECRYPTORPRIVATEIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_DECRYPTORPRIVATEIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/DecryptorPrivate.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class DecryptorPrivateImpl final : public DecryptorPrivate
{
public:
    DecryptorPrivateImpl(keystore::IKeyStorageProvider& ksp);
    ~DecryptorPrivateImpl() override;

    DecryptorPrivateImpl(const DecryptorPrivateImpl&) = delete;
    DecryptorPrivateImpl& operator=(const DecryptorPrivateImpl&) = delete;

    DecryptorPrivateImpl(DecryptorPrivateImpl&&) = delete;
    DecryptorPrivateImpl& operator=(DecryptorPrivateImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) override;
    ara::crypto::CryptoErrc ProcessBlock(const std::uint8_t* in,
                                         size_t inSize,
                                         std::uint8_t* out,
                                         size_t& outSize) override;

    ara::crypto::CryptoErrc ProcessBlockWithoutPadding(const std::uint8_t* in,
                                                       size_t inSize,
                                                       std::uint8_t* out,
                                                       size_t& outSize) override;

private:
    ara::crypto::CryptoErrc processBlock(bool withPadding,
                                         const std::uint8_t* in,
                                         size_t inSize,
                                         std::uint8_t* out,
                                         size_t& outSize) const;

    keystore::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
