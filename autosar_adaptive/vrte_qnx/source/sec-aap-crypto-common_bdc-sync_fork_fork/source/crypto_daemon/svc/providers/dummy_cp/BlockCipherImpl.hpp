/// @copyright  2017-2023 Robert DENSO Corporation. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_DUMMYCP_BLOCKCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_DUMMYCP_BLOCKCIPHERIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/BlockCipher.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_cp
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

private:
    ksp::IKeyStorageProvider& mKsp;

    std::uint32_t mActiveKeyId{0U};
    bool mDirection{true};
};

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
