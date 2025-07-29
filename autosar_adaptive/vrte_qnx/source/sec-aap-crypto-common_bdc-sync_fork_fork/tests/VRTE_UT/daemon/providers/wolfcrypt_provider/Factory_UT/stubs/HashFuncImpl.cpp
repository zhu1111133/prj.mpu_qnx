#include "providers/wolfcrypt_provider/HashFuncImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

HashFuncImpl::HashFuncImpl(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                           ksp::IKeyStorageProvider& ksp,
                           ara::crypto::CryptoAlgId algId):
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mAlgId{algId}
{
}

ara::crypto::CryptoErrc HashFuncImpl::Start(const ara::crypto::ReadOnlyMemRegion in)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Start(std::uint32_t id)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Update(const ara::crypto::ReadOnlyMemRegion in)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Update(const std::uint32_t id)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Finish()
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
HashFuncImpl::Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result)
{
    return CryptoErrc::kNoError;
}

ara::core::Result<std::size_t>
HashFuncImpl::Hash(ara::crypto::ReadOnlyMemRegion dataIn,
                   std::size_t truncationLength,
                   ara::crypto::ReadWriteMemRegion dataOut,
                   ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
