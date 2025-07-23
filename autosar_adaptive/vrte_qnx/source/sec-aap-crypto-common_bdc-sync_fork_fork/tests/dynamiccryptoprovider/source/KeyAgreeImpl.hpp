#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_KEYAGREEIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_KEYAGREEIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/KeyAgree.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class KeyAgreeImpl final : public KeyAgree
{
public:
    KeyAgreeImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~KeyAgreeImpl();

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
    ksp::IKeyStorageProvider& mKsp;
    ara::crypto::CryptoAlgId mAlgId{};

    std::uint32_t mPrivateKeyId{0};
    std::uint32_t mPublicKeyId{0};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
