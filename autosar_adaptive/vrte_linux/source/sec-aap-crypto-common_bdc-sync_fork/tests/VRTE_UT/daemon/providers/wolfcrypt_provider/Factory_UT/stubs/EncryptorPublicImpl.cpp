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

EncryptorPublicImpl::EncryptorPublicImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

EncryptorPublicImpl::~EncryptorPublicImpl()
{
}

CryptoErrc EncryptorPublicImpl::SetKey(std::uint32_t keyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc EncryptorPublicImpl::ProcessBlock(const std::uint8_t* in,
                                             size_t inSize,
                                             std::uint8_t* out,
                                             size_t& outSize)
{
    return processBlock(true, in, inSize, out, outSize);
}

CryptoErrc EncryptorPublicImpl::ProcessBlockWithoutPadding(const std::uint8_t* in,
                                                           size_t inSize,
                                                           std::uint8_t* out,
                                                           size_t& outSize)
{
    return processBlock(false, in, inSize, out, outSize);
}

CryptoErrc EncryptorPublicImpl::GetKey(RsaKey* key) const
{
    return CryptoErrc::kNoError;
}

CryptoErrc EncryptorPublicImpl::processBlock(bool withPadding,
                                             const std::uint8_t* in,
                                             size_t inSize,
                                             std::uint8_t* out,
                                             size_t& outSize) const
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
