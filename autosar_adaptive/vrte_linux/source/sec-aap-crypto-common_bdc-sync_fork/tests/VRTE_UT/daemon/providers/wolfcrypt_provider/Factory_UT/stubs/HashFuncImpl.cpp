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
                           keystore::IKeyStorageProvider& ksp):
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mShaType{WC_HASH_TYPE_NONE}
{
}

ara::crypto::CryptoErrc
HashFuncImpl::Start(std::uint64_t shaAlg, const std::uint8_t* in, const size_t inSize)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Start(std::uint64_t iShaAlg, std::uint32_t id)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Update(const std::uint8_t* in, size_t inSize)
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
HashFuncImpl::Compare(const std::uint8_t* in, const size_t inSize, bool& result)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
