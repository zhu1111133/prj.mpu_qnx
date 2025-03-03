#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYDERIVFUNC_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYDERIVFUNC_HPP_

#include <cstddef>
#include <cstdint>
#include <memory>

#include "ara/crypto/common/crypto_error_domain.h"
#include "guid.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
class KeyDerivFunc
{
public:
    using Uptr = std::unique_ptr<KeyDerivFunc>;

    KeyDerivFunc() = default;

    virtual ~KeyDerivFunc() = default;

    virtual ara::crypto::CryptoErrc Init(std::uint64_t algId, std::size_t keySize) = 0;
    virtual ara::crypto::CryptoErrc AddSalt(const std::uint8_t* salt,
                                            const std::size_t saltSize) = 0;
    virtual ara::crypto::CryptoErrc AddSecretSalt(const std::uint32_t id) = 0;
    virtual ara::crypto::CryptoErrc ConfigIterations(std::uint32_t iterations) = 0;
    virtual ara::crypto::CryptoErrc SetSourceKeyMaterial(const std::uint32_t keyGuid) = 0;
    virtual ara::crypto::CryptoErrc
    Derive(std::uint32_t& keyId, ara::crypto::Guid& generator, std::uint64_t& version) = 0;
    virtual void SetSHEConst(const std::uint8_t c) = 0;

protected:
    KeyDerivFunc(const KeyDerivFunc&) = default;
    KeyDerivFunc& operator=(const KeyDerivFunc&) = default;
    KeyDerivFunc(KeyDerivFunc&&) = default;
    KeyDerivFunc& operator=(KeyDerivFunc&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
