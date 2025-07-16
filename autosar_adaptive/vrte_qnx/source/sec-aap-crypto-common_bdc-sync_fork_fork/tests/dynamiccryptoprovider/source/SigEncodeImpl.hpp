#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_SIGENCODEIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_SIGENCODEIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/SigEncode.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class SigEncodeImpl final : public SigEncode
{
public:
    SigEncodeImpl(ksp::IKeyStorageProvider& ksp);
    ~SigEncodeImpl();

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;
    ara::crypto::CryptoErrc SignAndEncode(const ara::crypto::ReadOnlyMemRegion in,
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
