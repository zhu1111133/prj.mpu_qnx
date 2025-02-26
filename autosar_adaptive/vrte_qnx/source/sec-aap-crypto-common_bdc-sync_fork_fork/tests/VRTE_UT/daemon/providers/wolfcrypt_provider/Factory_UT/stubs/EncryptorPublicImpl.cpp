#include "providers/wolfcrypt_provider/EncryptorPublicImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

EncryptorPublicImpl::EncryptorPublicImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

EncryptorPublicImpl::~EncryptorPublicImpl()
{
}

CryptoErrc EncryptorPublicImpl::SetKey(std::uint32_t keyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc EncryptorPublicImpl::ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                             std::uint8_t* out,
                                             size_t& outSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc EncryptorPublicImpl::ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                           std::uint8_t* out,
                                                           size_t& outSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc EncryptorPublicImpl::GetKey(RsaKey* key) const
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
