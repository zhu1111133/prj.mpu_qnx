#include "providers/wolfcrypt_provider/SigEncodeImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
SigEncodeImpl::SigEncodeImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

SigEncodeImpl::~SigEncodeImpl()
{
}

ara::crypto::CryptoErrc SigEncodeImpl::SetKey(std::uint32_t id)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc SigEncodeImpl::SignAndEncode(const std::uint8_t* in,
                                                     size_t inSize,
                                                     std::uint8_t* out,
                                                     size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
