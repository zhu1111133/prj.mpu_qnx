#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_BLOCKCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_BLOCKCIPHERIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/BlockCipher.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{

class BlockCipherImpl final : public BlockCipher
{
public:
    BlockCipherImpl(ksp::IKeyStorageProvider& ksp);
    ~BlockCipherImpl() override;

    BlockCipherImpl(const BlockCipherImpl&) = delete;
    BlockCipherImpl& operator=(const BlockCipherImpl&) = delete;
    BlockCipherImpl(BlockCipherImpl&&) = delete;
    BlockCipherImpl& operator=(BlockCipherImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId,
                                   ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                          ara::crypto::ReadWriteMemRegion out) override;

    ara::crypto::CryptoErrc SetKey(const ara::crypto::ReadOnlyMemRegion key, const bool direction);

private:
    ara::core::Result<void> ExtendKeyLifetime(ksp::IKeyStorageProvider& ksp,
                                              std::uint32_t oldKey,
                                              std::uint32_t newKey);

    ksp::IKeyStorageProvider& mKsp;

    std::uint32_t mActiveKeyId{0U};
    bool mDirection{true};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
