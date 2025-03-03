/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYAGREEIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYAGREEIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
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
    KeyAgreeImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~KeyAgreeImpl() override;

    KeyAgreeImpl(const KeyAgreeImpl&) = delete;
    KeyAgreeImpl& operator=(const KeyAgreeImpl&) = delete;

    KeyAgreeImpl(KeyAgreeImpl&&) = delete;
    KeyAgreeImpl& operator=(KeyAgreeImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) override;

    ara::crypto::CryptoErrc
    AgreeKeyWithKdf(const ara::crypto::CryptoAlgId targetAlgId,
                    const ara::crypto::CryptoAlgId kdfAlgId,
                    const ara::crypto::AllowedUsageFlags allowedUsage,
                    const ara::crypto::ReadOnlyMemRegion salt,
                    const std::uint32_t otherKeyId,
                    const std::uint64_t kdfId,
                    ara::crypto::cryp::CryptoObject::COIdentifier& coid) override;

    ara::crypto::CryptoErrc AgreeKey(const ara::crypto::CryptoAlgId targetAlgId,
                                     const ara::crypto::AllowedUsageFlags allowedUsage,
                                     const ara::crypto::ReadOnlyMemRegion salt,
                                     const std::uint32_t otherKeyId,
                                     ara::crypto::cryp::CryptoObject::COIdentifier& coid) override;

    ara::crypto::CryptoErrc AgreeSeed(const std::uint32_t otherKeyId,
                                      const ara::crypto::AllowedUsageFlags seedAllowedUsage,
                                      std::uint32_t& seedId) override;

private:
    ara::crypto::CryptoErrc setPublicKey(std::uint32_t keyId);

    ara::crypto::CryptoErrc curve25519(ara::crypto::AllowedUsageFlags allowedUsage,
                                       ara::crypto::CryptoAlgId algId,
                                       ara::crypto::cryp::CryptoObject::COIdentifier& coid,
                                       ara::crypto::CryptoObjectType type);

private:
    ksp::IKeyStorageProvider& mKsp;
    ara::crypto::CryptoAlgId mAlgId{};

    std::uint32_t mPrivateKeyId{0U};
    std::uint32_t mPublicKeyId{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
