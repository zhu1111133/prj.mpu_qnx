#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_MAC_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_MAC_HPP_

#include "ara/crypto/common/base_id_types.h"
#include "crypto_error_domain.h"
#include "guid.hpp"
#include <memory>

namespace svc
{
namespace crypto
{
namespace providers
{
class Mac
{
public:
    using Uptr = std::unique_ptr<Mac>;

    Mac() = default;

    virtual ~Mac() = default;

    virtual ara::crypto::CryptoErrc
    SetKey(std::uint32_t id, std::uint64_t algId, ara::crypto::CryptoTransform transform) = 0;

    virtual ara::crypto::CryptoErrc Start(const std::uint8_t* in, const size_t inSize) = 0;
    virtual ara::crypto::CryptoErrc Start(std::uint32_t objId) = 0;
    virtual ara::crypto::CryptoErrc Update(const std::uint8_t* in, size_t inSize) = 0;
    virtual ara::crypto::CryptoErrc Update(const std::uint32_t objId) = 0;
    virtual ara::crypto::CryptoErrc Finish(bool makeSignature,
                                           std::uint32_t& outKeyId,
                                           size_t& outSize,
                                           ara::crypto::Guid& generator,
                                           std::uint64_t& version) = 0;
    virtual ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) = 0;
    virtual ara::crypto::CryptoErrc
    Compare(const std::uint8_t* in, const size_t inSize, bool& result) = 0;

protected:
    Mac(const Mac&) = default;
    Mac& operator=(const Mac&) = default;
    Mac(Mac&&) = default;
    Mac& operator=(Mac&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
