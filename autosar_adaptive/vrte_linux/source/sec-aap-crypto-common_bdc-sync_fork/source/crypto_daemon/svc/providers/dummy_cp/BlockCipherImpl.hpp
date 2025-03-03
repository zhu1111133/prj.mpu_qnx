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
    BlockCipherImpl(keystore::IKeyStorageProvider& ksp);
    ~BlockCipherImpl() override;

    BlockCipherImpl(const BlockCipherImpl&) = delete;
    BlockCipherImpl& operator=(const BlockCipherImpl&) = delete;
    BlockCipherImpl(BlockCipherImpl&&) = delete;
    BlockCipherImpl& operator=(BlockCipherImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId,
                                   ara::crypto::CryptoTransform transform) override;
    ara::crypto::CryptoErrc ProcessBlock(const std::uint8_t* in, std::uint8_t* out) override;
    ara::crypto::CryptoErrc ProcessBlocks(const std::uint8_t* in,
                                          const std::size_t inSize,
                                          std::uint8_t* out,
                                          const std::size_t outSize) override;

    static ara::crypto::CryptoErrc SetKey(const std::uint8_t* key,
                                   const size_t keySize,
                                   const std::uint8_t* iv,
                                   const bool direction);

private:
    keystore::IKeyStorageProvider& mKsp;

    std::uint32_t mActiveKeyId{0U};
    bool mDirection{true};
};

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
