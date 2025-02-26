#include "providers/wolfcrypt_provider/KeyEncapsulatorImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

KeyEncapsulatorImpl::KeyEncapsulatorImpl(keystore::IKeyStorageProvider& ksp):
    mEncryptor{ksp},
    mKsp{ksp}
{
}

KeyEncapsulatorImpl::~KeyEncapsulatorImpl()
{
}

CryptoErrc KeyEncapsulatorImpl::Encapsulate(const std::size_t size,
                                            std::uint64_t kdfId,
                                            std::uint8_t* out,
                                            std::size_t& outLen)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyEncapsulatorImpl::SetKey(const std::uint32_t iGuiPub)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyEncapsulatorImpl::generateRandomInteger(const std::size_t size, std::uint8_t* out) const
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyEncapsulatorImpl::encapsulateGenerateMaterial(const std::size_t iSize,
                                                            std::uint32_t& outId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyEncapsulatorImpl::encapsulateMaterial(std::uint8_t* out,
                                                    const std::uint32_t iKeyGuid,
                                                    size_t& outSize) const
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyEncapsulatorImpl::AddKeyingData(const std::uint32_t keyGuid)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
