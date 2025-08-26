/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_DECRYPTORPRIVATEIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_DECRYPTORPRIVATEIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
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
    DecryptorPrivateImpl(ksp::IKeyStorageProvider& ksp);
    ~DecryptorPrivateImpl() override;

    DecryptorPrivateImpl(const DecryptorPrivateImpl&) = delete;
    DecryptorPrivateImpl& operator=(const DecryptorPrivateImpl&) = delete;

    DecryptorPrivateImpl(DecryptorPrivateImpl&&) = delete;
    DecryptorPrivateImpl& operator=(DecryptorPrivateImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) override;
    ara::crypto::CryptoErrc ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                         std::uint8_t* out,
                                         size_t& outSize) override;

    ara::crypto::CryptoErrc ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                       std::uint8_t* out,
                                                       size_t& outSize) override;

private:
    ara::crypto::CryptoErrc processBlock(bool withPadding,
                                         const ara::crypto::ReadOnlyMemRegion in,
                                         std::uint8_t* out,
                                         size_t& outSize) const;

    ksp::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
