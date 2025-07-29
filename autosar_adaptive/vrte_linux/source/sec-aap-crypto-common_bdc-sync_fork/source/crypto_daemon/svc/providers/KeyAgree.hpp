#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_KEYAGREE_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_KEYAGREE_HPP_

#include <memory>

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/uuid.h"

namespace svc
{
namespace crypto
{
namespace providers
{
class KeyAgree
{
public:
    using Uptr = std::unique_ptr<KeyAgree>;

    KeyAgree() = default;

    virtual ~KeyAgree() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) = 0;

    virtual ara::crypto::CryptoErrc AgreeKeyWithKdf(std::uint64_t algId,
                                                    std::uint64_t targetAlgId,
                                                    std::uint64_t kdfAlgId,
                                                    ara::crypto::AllowedUsageFlags allowedUsage,
                                                    const std::uint8_t* salt,
                                                    std::size_t saltSize,
                                                    std::uint32_t otherKeyId,
                                                    std::uint64_t kdfId,
                                                    std::uint32_t& keyId,
                                                    ara::crypto::Uuid& generator,
                                                    std::uint64_t& version) = 0;

    virtual ara::crypto::CryptoErrc AgreeKey(std::uint64_t algId,
                                             std::uint64_t targetAlgId,
                                             ara::crypto::AllowedUsageFlags allowedUsage,
                                             const std::uint8_t* salt,
                                             std::size_t saltSize,
                                             std::uint32_t otherKeyId,
                                             std::uint32_t& keyId,
                                             ara::crypto::Uuid& generator,
                                             std::uint64_t& version) = 0;

    virtual ara::crypto::CryptoErrc AgreeSeed(std::uint64_t algId,
                                              std::uint32_t otherKeyId,
                                              ara::crypto::AllowedUsageFlags seedAllowedUsage,
                                              std::uint32_t& seedId) = 0;

protected:
    KeyAgree(const KeyAgree&) = default;
    KeyAgree& operator=(const KeyAgree&) = default;
    KeyAgree(KeyAgree&&) = default;
    KeyAgree& operator=(KeyAgree&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
