#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_AUTHCIPHER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_AUTHCIPHER_HPP_

#include <cstdint>
#include <memory>

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace providers
{
class AuthCipher
{
public:
    using Uptr = std::unique_ptr<AuthCipher>;

    AuthCipher() = default;

    virtual ~AuthCipher() = default;

    virtual ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                           ara::crypto::CryptoTransform transform) = 0;

    virtual ara::crypto::CryptoErrc Encrypt(const std::uint8_t* in,
                                            const size_t inSize,
                                            std::uint8_t* out,
                                            const size_t outSize) = 0;

    virtual ara::crypto::CryptoErrc Decrypt(const std::uint8_t* in,
                                            const size_t inSize,
                                            const std::uint8_t* authTag,
                                            const size_t authTagSize,
                                            std::uint8_t* out,
                                            const size_t outSize) = 0;

    virtual ara::crypto::CryptoErrc Start(const std::uint8_t* iIV, const size_t sizeIV) = 0;

    virtual ara::crypto::CryptoErrc Start(const std::uint32_t seedId) = 0;

    virtual ara::crypto::CryptoErrc UpdateAssociatedData(const std::uint8_t* in,
                                                         const size_t inSize) = 0;

    virtual ara::crypto::CryptoErrc UpdateAssociatedData(const std::uint32_t restrictedObjId) = 0;

    virtual ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) = 0;

    virtual ara::crypto::CryptoErrc
    CompareTag(const std::uint8_t* in, const size_t inSize, bool& result) = 0;

protected:
    AuthCipher(const AuthCipher&) = default;
    AuthCipher& operator=(const AuthCipher&) = default;
    AuthCipher(AuthCipher&&) = default;
    AuthCipher& operator=(AuthCipher&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
