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

KeyDecapsulatorImpl::KeyDecapsulatorImpl(keystore::IKeyStorageProvider& ksp):
    mDecryptor{ksp},
    mKsp{ksp}
{
}

KeyDecapsulatorImpl::~KeyDecapsulatorImpl()
{
}

CryptoErrc KeyDecapsulatorImpl::SetKey(const std::uint32_t keyGuid)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDecapsulatorImpl::DecapsulateSeed(const std::uint8_t* in,
                                                const size_t inSize,
                                                std::uint32_t& oKeyId,
                                                size_t& outKeySize,
                                                ara::crypto::Guid& outGeneratorGuid,
                                                std::uint64_t& outVersionStamp)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDecapsulatorImpl::DecapsulateKey(const std::uint8_t* input,
                                               const size_t inputSize,
                                               std::uint64_t kdfId,
                                               ara::crypto::CryptoAlgId kekAlgId,
                                               ara::crypto::CryptoAlgId keyingDataAlgId,
                                               ara::crypto::AllowedUsageFlags allowedUsage,
                                               std::uint32_t& keyId,
                                               ara::crypto::Guid& keyGeneratorGuid,
                                               std::uint64_t& keyVersionStamp,
                                               size_t& keySize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDecapsulatorImpl::decapsulateSetMaterial(const std::uint8_t* in,
                                                       const size_t inSize,
                                                       std::uint32_t& oKeyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc
KeyDecapsulatorImpl::decapsulateMaterial(const std::uint32_t kekId,
                                         const ara::crypto::CryptoAlgId keyingDataAlgId,
                                         const ara::crypto::AllowedUsageFlags allowedUsage,
                                         std::uint32_t& keyId,
                                         ara::crypto::Guid& keyGeneratorGuid,
                                         std::uint64_t& keyVersionStamp,
                                         size_t& keySize)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
