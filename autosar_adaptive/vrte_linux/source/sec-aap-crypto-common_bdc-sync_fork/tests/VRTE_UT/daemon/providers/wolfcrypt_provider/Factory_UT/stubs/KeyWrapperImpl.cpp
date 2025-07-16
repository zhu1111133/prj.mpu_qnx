#include "providers/wolfcrypt_provider/KeyWrapperImpl.hpp"
#include "crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
KeyWrapperImpl::KeyWrapperImpl(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                               keystore::IKeyStorageProvider& ksp):
    mKsp{ksp},
    mDataWrapper{dataWrapper}
{
}

KeyWrapperImpl::~KeyWrapperImpl()
{
}

ara::crypto::CryptoErrc KeyWrapperImpl::SetKey(std::uint32_t id)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyWrapperImpl::WrapKeyMaterial(std::uint32_t objId, std::uint8_t* out, size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapSeed(const std::uint8_t* in,
                                                   size_t inSize,
                                                   std::uint64_t algId,
                                                   std::uint32_t allowedUsage,
                                                   std::uint32_t& keyId,
                                                   ara::crypto::Guid& generator,
                                                   std::size_t& keyActualSize,
                                                   std::uint64_t& version)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapKey(const std::uint8_t* in,
                                                  size_t inSize,
                                                  std::uint64_t algId,
                                                  std::uint32_t allowedUsage,
                                                  std::uint32_t& keyId1,
                                                  std::uint32_t& keyId2,
                                                  ara::crypto::Guid& generator,
                                                  std::size_t& keyActualSize1,
                                                  std::size_t& keyActualSize2,
                                                  std::uint64_t& version)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::core::Result<std::uint32_t>
KeyWrapperImpl::getPublicKeyFromPrivate(const std::uint32_t privKeyId)
{
    return {0};
}

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapData(const std::uint8_t* in,
                                                   size_t inSize,
                                                   std::uint8_t* out,
                                                   size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyWrapperImpl::WrapData(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
