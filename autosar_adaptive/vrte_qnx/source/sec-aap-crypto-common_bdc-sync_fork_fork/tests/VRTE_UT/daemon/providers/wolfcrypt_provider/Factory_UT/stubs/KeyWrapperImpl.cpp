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
                               ksp::IKeyStorageProvider& ksp):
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
KeyWrapperImpl::WrapKeyMaterial(std::uint32_t keyId, std::uint8_t* out, size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyWrapperImpl::UnwrapSeed(const ara::crypto::ReadOnlyMemRegion in,
                           const ara::crypto::CryptoAlgId algId,
                           const ara::crypto::AllowedUsageFlags allowedUsage,
                           ara::crypto::CryptoObjectUid& couid,
                           std::uint32_t& seedId,
                           std::size_t& seedSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapKey(const ara::crypto::ReadOnlyMemRegion in,
                                                  const ara::crypto::CryptoAlgId algId,
                                                  const ara::crypto::AllowedUsageFlags allowedUsage,
                                                  ara::crypto::CryptoObjectUid& couid,
                                                  std::uint32_t& keyId,
                                                  std::size_t& keySize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapData(const ara::crypto::ReadOnlyMemRegion in,
                                                   std::uint8_t* out,
                                                   size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyWrapperImpl::WrapData(const ara::crypto::ReadOnlyMemRegion in,
                                                 std::uint8_t* out,
                                                 size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
