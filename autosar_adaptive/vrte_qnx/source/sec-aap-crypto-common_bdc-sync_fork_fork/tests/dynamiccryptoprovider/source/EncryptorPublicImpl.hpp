#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_ENCRYPTORPUBLICIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_ENCRYPTORPUBLICIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/EncryptorPublic.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class EncryptorPublicImpl final : public EncryptorPublic
{
public:
    EncryptorPublicImpl(ksp::IKeyStorageProvider& ksp);
    ~EncryptorPublicImpl();

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) override;
    ara::crypto::CryptoErrc ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                         std::uint8_t* out,
                                         size_t& outSize) override;

    ara::crypto::CryptoErrc ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                       std::uint8_t* out,
                                                       size_t& outSize) override;

private:
    ksp::IKeyStorageProvider& mKsp;
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
