#include "providers/wolfcrypt_provider/KeyDecapsulatorImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

KeyDecapsulatorImpl::KeyDecapsulatorImpl(ksp::IKeyStorageProvider& ksp):
    mDecryptor{ksp},
    mKsp{ksp}
{
}

KeyDecapsulatorImpl::~KeyDecapsulatorImpl()
{
}

CryptoErrc KeyDecapsulatorImpl::SetKey(const std::uint32_t keyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDecapsulatorImpl::DecapsulateSeed(const ara::crypto::ReadOnlyMemRegion in,
                                                std::uint32_t& keyId,
                                                size_t& keySize,
                                                ara::crypto::CryptoObjectUid& couid)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDecapsulatorImpl::DecapsulateKey(const ara::crypto::ReadOnlyMemRegion in,
                                               const std::uint64_t kdfId,
                                               const ara::crypto::CryptoAlgId kekAlgId,
                                               const ara::crypto::CryptoAlgId keyingDataAlgId,
                                               const ara::crypto::AllowedUsageFlags allowedUsage,
                                               std::uint32_t& keyId,
                                               size_t& keySize,
                                               ara::crypto::CryptoObjectUid& couid)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
