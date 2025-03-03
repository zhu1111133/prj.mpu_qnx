/// @copyright  2017-2023 Robert DENSO Corporation. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_DUMMYCP_ENCRYPTORIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_DUMMYCP_ENCRYPTORIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include "wolfssl/wolfcrypt/rsa.h"

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/EncryptorPublic.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_cp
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

    static ara::crypto::CryptoErrc GetKey(RsaKey* key);

private:
    ksp::IKeyStorageProvider& mKsp;
    std::uint32_t mKeyId{0U};
};

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
