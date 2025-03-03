#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_SIGNER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_SIGNER_HPP_

#include <memory>
#include <optional>

#include "ara/crypto/common/crypto_error_domain.h"
#include "guid.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
class Signer
{
public:
    using Uptr = std::unique_ptr<Signer>;

    Signer() = default;

    virtual ~Signer() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t id) = 0;

    virtual ara::crypto::CryptoErrc
    Sign(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) = 0;

    virtual ara::crypto::CryptoErrc SignPreHashed(std::uint64_t hashFuncId,
                                                  std::uint32_t& keyId,
                                                  ara::crypto::Guid& generator,
                                                  std::uint64_t& version,
                                                  size_t& signatureSize) = 0;

    virtual ara::crypto::CryptoErrc SignPreHashedWithValue(const std::uint8_t* in,
                                                           std::size_t inSize,
                                                           std::uint32_t& keyId,
                                                           ara::crypto::Guid& generator,
                                                           std::uint64_t& version,
                                                           size_t& signatureSize) = 0;

protected:
    Signer(const Signer&) = default;
    Signer& operator=(const Signer&) = default;
    Signer(Signer&&) = default;
    Signer& operator=(Signer&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
