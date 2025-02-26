#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_RNGIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_RNGIMPL_HPP_

#include "AlgId.hpp"
#include "providers/Rng.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class RngImpl final : public Rng
{
public:
    RngImpl(ara::crypto::CryptoAlgId algId);
    ~RngImpl();

    ara::crypto::CryptoErrc Init() override;
    ara::crypto::CryptoErrc IsGlobalInitialized() override;
    ara::crypto::CryptoErrc Generate(std::uint8_t* out, size_t outSize) override;
    ara::crypto::CryptoErrc Free() override;
    ara::crypto::CryptoErrc Seed(const ara::crypto::ReadOnlyMemRegion in) override;
    ara::crypto::CryptoErrc Seed(const std::uint32_t objId) override;
    ara::crypto::CryptoErrc SetKey(const std::uint32_t objId) override;
    ara::crypto::CryptoErrc AddEntropy(const ara::crypto::ReadOnlyMemRegion in) override;

private:
    ara::crypto::CryptoAlgId mAlgId{};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
