#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYAGREEIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYAGREEIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/KeyAgree.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class KeyAgreeImpl final : public KeyAgree
{
public:
    KeyAgreeImpl(keystore::IKeyStorageProvider& ksp);
    ~KeyAgreeImpl() override;

    KeyAgreeImpl(const KeyAgreeImpl&) = delete;
    KeyAgreeImpl& operator=(const KeyAgreeImpl&) = delete;

    KeyAgreeImpl(KeyAgreeImpl&&) = delete;
    KeyAgreeImpl& operator=(KeyAgreeImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) override;

    ara::crypto::CryptoErrc AgreeKeyWithKdf(std::uint64_t algId,
                                            std::uint64_t targetAlgId,
                                            std::uint64_t kdfAlgId,
                                            ara::crypto::AllowedUsageFlags allowedUsage,
                                            const std::uint8_t* salt,
                                            std::size_t saltSize,
                                            std::uint32_t otherKeyId,
                                            std::uint64_t kdfId,
                                            std::uint32_t& keyId,
                                            ara::crypto::Uuid& generator,
                                            std::uint64_t& version) override;

    ara::crypto::CryptoErrc AgreeKey(std::uint64_t algId,
                                     std::uint64_t targetAlgId,
                                     ara::crypto::AllowedUsageFlags allowedUsage,
                                     const std::uint8_t* salt,
                                     std::size_t saltSize,
                                     std::uint32_t otherKeyId,
                                     std::uint32_t& keyId,
                                     ara::crypto::Uuid& generator,
                                     std::uint64_t& version) override;

    ara::crypto::CryptoErrc AgreeSeed(std::uint64_t algId,
                                      std::uint32_t otherKeyId,
                                      ara::crypto::AllowedUsageFlags seedAllowedUsage,
                                      std::uint32_t& seedId) override;

private:
    ara::crypto::CryptoErrc setPublicKey(std::uint32_t keyId);

    ara::crypto::CryptoErrc curve25519(ara::crypto::AllowedUsageFlags allowedUsage,
                                       std::uint32_t& id,
                                       std::uint64_t algId,
                                       ara::crypto::Uuid generator,
                                       std::uint64_t version,
                                       ara::crypto::CryptoObjectType type);

private:
    keystore::IKeyStorageProvider& mKsp;

    std::uint32_t mPrivateKeyId{0U};
    std::uint32_t mPublicKeyId{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
