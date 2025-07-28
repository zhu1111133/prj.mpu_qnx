#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_MSGRECOVERYIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_MSGRECOVERYIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/MsgRecovery.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class MsgRecoveryImpl final : public MsgRecovery
{
public:
    MsgRecoveryImpl(ksp::IKeyStorageProvider& ksp);
    ~MsgRecoveryImpl();

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;

    ara::crypto::CryptoErrc DecodeAndVerify(const ara::crypto::ReadOnlyMemRegion in,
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
