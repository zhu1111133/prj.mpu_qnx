#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_BLOCKCIPHER_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_BLOCKCIPHER_HPP_

#include <memory>

#include "ara/crypto/common/base_id_types.h"

namespace svc
{
namespace crypto
{
namespace providers
{
class BlockCipher
{
public:
    using Uptr = std::unique_ptr<BlockCipher>;

    BlockCipher() = default;

    virtual ~BlockCipher() = default;

    virtual ara::crypto::CryptoErrc SetKey(std::uint32_t keyId,
                                           ara::crypto::CryptoTransform transform) = 0;
    virtual ara::crypto::CryptoErrc ProcessBlock(const std::uint8_t* in, std::uint8_t* out) = 0;
    virtual ara::crypto::CryptoErrc ProcessBlocks(const std::uint8_t* in,
                                                  const std::size_t inSize,
                                                  std::uint8_t* out,
                                                  const std::size_t outSize) = 0;

protected:
    BlockCipher(const BlockCipher&) = default;
    BlockCipher& operator=(const BlockCipher&) = default;
    BlockCipher(BlockCipher&&) = default;
    BlockCipher& operator=(BlockCipher&&) = default;
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
