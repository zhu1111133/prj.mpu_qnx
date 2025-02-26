#include "providers/wolfcrypt_provider/BlockCipherImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
BlockCipherImpl::BlockCipherImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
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

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(const ara::crypto::ReadOnlyMemRegion key,
                                                const bool direction)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                       ara::crypto::ReadWriteMemRegion out)
{
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
