#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_SIGENCODE_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_SIGENCODE_HPP_

#include "ara/crypto/common/crypto_error_domain.h"
#include <memory>

namespace svc
{
namespace crypto
{
namespace providers
{
class SigEncode
{
public:
    using Uptr = std::unique_ptr<SigEncode>;

    SigEncode() = default;

    virtual ~SigEncode() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t id) = 0;
    virtual ara::crypto::CryptoErrc
    SignAndEncode(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) = 0;

protected:
    SigEncode(const SigEncode&) = default;
    SigEncode& operator=(const SigEncode&) = default;
    SigEncode(SigEncode&&) = default;
    SigEncode& operator=(SigEncode&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
