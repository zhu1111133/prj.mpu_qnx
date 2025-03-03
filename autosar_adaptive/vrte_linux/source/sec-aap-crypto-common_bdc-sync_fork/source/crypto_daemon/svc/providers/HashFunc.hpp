#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_HASHFUNC_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_HASHFUNC_HPP_

#include <ara/crypto/common/crypto_error_domain.h>
#include <cstddef>
#include <cstdint>
#include <memory>
namespace svc
{
namespace crypto
{
namespace providers
{
class HashFunc
{
public:
    using Uptr = std::unique_ptr<HashFunc>;

    HashFunc() = default;

    virtual ~HashFunc() = default;

    virtual ara::crypto::CryptoErrc
    Start(std::uint64_t shaAlg, const std::uint8_t* in, const size_t inSize) = 0;
    virtual ara::crypto::CryptoErrc Start(std::uint64_t shaAlg, std::uint32_t id) = 0;
    virtual ara::crypto::CryptoErrc Update(const std::uint8_t* in, size_t inSize) = 0;
    virtual ara::crypto::CryptoErrc Update(const std::uint32_t id) = 0;
    virtual ara::crypto::CryptoErrc Finish() = 0;
    virtual ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) = 0;
    virtual ara::crypto::CryptoErrc
    Compare(const std::uint8_t* in, const size_t inSize, bool& result) = 0;

protected:
    HashFunc(const HashFunc&) = default;
    HashFunc& operator=(const HashFunc&) = default;
    HashFunc(HashFunc&&) = default;
    HashFunc& operator=(HashFunc&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
