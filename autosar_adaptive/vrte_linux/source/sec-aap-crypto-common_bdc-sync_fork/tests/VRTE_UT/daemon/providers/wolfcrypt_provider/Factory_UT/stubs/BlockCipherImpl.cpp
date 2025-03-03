#include "providers/wolfcrypt_provider/BlockCipherImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
BlockCipherImpl::BlockCipherImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

BlockCipherImpl::~BlockCipherImpl()
{
}

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(std::uint32_t keyId,
                                                ara::crypto::CryptoTransform transform)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(const std::uint8_t* key,
                                                const std::size_t keySize,
                                                const std::uint8_t* iv,
                                                const bool direction)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlock(const std::uint8_t* in, std::uint8_t* out)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlocks(const std::uint8_t* in,
                                                       const std::size_t inSize,
                                                       std::uint8_t* out,
                                                       const std::size_t outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
