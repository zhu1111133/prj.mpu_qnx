/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_BLOCKCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_BLOCKCIPHERIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/BlockCipher.hpp"
#include "wolfssl/wolfcrypt/aes.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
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

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                   const ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                          ara::crypto::ReadWriteMemRegion out) override;

    ara::crypto::CryptoErrc SetKey(const ara::crypto::ReadOnlyMemRegion key, const bool direction);

private:
    ksp::IKeyStorageProvider& mKsp;

    Aes mAes{};
    std::uint32_t mActiveKeyId{0U};
    bool mDirection{true};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
