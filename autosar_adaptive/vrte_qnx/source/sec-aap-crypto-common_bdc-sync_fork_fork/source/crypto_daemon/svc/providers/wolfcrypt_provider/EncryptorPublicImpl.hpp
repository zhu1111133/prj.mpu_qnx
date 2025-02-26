/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_ENCRYPTORPUBLICIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_ENCRYPTORPUBLICIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include <wolfssl/wolfcrypt/rsa.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/EncryptorPublic.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class EncryptorPublicImpl final : public EncryptorPublic
{
public:
    EncryptorPublicImpl(ksp::IKeyStorageProvider& ksp);
    ~EncryptorPublicImpl() override;

    EncryptorPublicImpl(const EncryptorPublicImpl&) = delete;
    EncryptorPublicImpl& operator=(const EncryptorPublicImpl&) = delete;

    EncryptorPublicImpl(EncryptorPublicImpl&&) = delete;
    EncryptorPublicImpl& operator=(EncryptorPublicImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) override;
    ara::crypto::CryptoErrc ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                         std::uint8_t* out,
                                         size_t& outSize) override;

    ara::crypto::CryptoErrc ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                       std::uint8_t* out,
                                                       size_t& outSize) override;

    ara::crypto::CryptoErrc GetKey(RsaKey* key) const;

private:
    ara::crypto::CryptoErrc processBlock(bool withPadding,
                                         const ara::crypto::ReadOnlyMemRegion in,
                                         std::uint8_t* out,
                                         size_t& outSize) const;

    static ara::crypto::CryptoErrc validateInputSize(const ara::crypto::ReadOnlyMemRegion in,
                                                     RsaKey& pub);

    ksp::IKeyStorageProvider& mKsp;
    std::uint32_t mKeyId{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
