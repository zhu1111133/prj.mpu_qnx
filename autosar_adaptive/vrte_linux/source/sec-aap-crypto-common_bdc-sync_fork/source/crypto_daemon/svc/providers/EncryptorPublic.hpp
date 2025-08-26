#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_ENCRYPTORPUBLIC_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_ENCRYPTORPUBLIC_HPP_

#include <cstdint>
#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace providers
{
class EncryptorPublic
{
public:
    using Uptr = std::unique_ptr<EncryptorPublic>;

    EncryptorPublic() = default;

    virtual ~EncryptorPublic() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) = 0;

    virtual ara::crypto::CryptoErrc
    ProcessBlock(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) = 0;

    virtual ara::crypto::CryptoErrc ProcessBlockWithoutPadding(const std::uint8_t* in,
                                                               size_t inSize,
                                                               std::uint8_t* out,
                                                               size_t& outSize) = 0;

protected:
    EncryptorPublic(const EncryptorPublic&) = default;
    EncryptorPublic& operator=(const EncryptorPublic&) = default;
    EncryptorPublic(EncryptorPublic&&) = default;
    EncryptorPublic& operator=(EncryptorPublic&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
