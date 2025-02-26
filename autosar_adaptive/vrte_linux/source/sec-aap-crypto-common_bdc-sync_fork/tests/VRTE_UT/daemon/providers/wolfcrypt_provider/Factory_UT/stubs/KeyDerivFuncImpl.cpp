#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

KeyDerivFuncImpl::KeyDerivFuncImpl(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                   keystore::IKeyStorageProvider& ksp):
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mBlockCipher{ksp}
{
}

CryptoErrc KeyDerivFuncImpl::Init(std::uint64_t algId, std::size_t keySize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::AddSalt(const std::uint8_t* salt, const std::size_t saltSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::AddSecretSalt(const std::uint32_t saltGuid)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::ConfigIterations(std::uint32_t iterations)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::SetSourceKeyMaterial(const std::uint32_t keyGuid)
{
    return CryptoErrc::kNoError;
}

CryptoErrc
KeyDerivFuncImpl::Derive(std::uint32_t& keyId, ara::crypto::Guid& generator, std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::deriveMP(datastore::kdf::Data& data,
                                      std::uint32_t& keyId,
                                      ara::crypto::Guid& generator,
                                      std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::derivePBKDF2(const datastore::kdf::Data& data,
                                          std::uint32_t& keyId,
                                          ara::crypto::Guid& generator,
                                          std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
