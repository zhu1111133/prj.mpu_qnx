#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_DECRYPTORPRIVATE_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_DECRYPTORPRIVATE_HPP_

#include <cstdint>
#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace providers
{
class DecryptorPrivate
{
public:
    using Uptr = std::unique_ptr<DecryptorPrivate>;

    DecryptorPrivate() = default;

    virtual ~DecryptorPrivate() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) = 0;

    virtual ara::crypto::CryptoErrc
    ProcessBlock(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) = 0;

    virtual ara::crypto::CryptoErrc ProcessBlockWithoutPadding(const std::uint8_t* in,
                                                               size_t inSize,
                                                               std::uint8_t* out,
                                                               size_t& outSize) = 0;

protected:
    DecryptorPrivate(const DecryptorPrivate&) = default;
    DecryptorPrivate& operator=(const DecryptorPrivate&) = default;
    DecryptorPrivate(DecryptorPrivate&&) = default;
    DecryptorPrivate& operator=(DecryptorPrivate&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
