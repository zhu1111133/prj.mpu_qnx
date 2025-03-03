#include "providers/wolfcrypt_provider/DecryptorPrivateImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

DecryptorPrivateImpl::DecryptorPrivateImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

DecryptorPrivateImpl::~DecryptorPrivateImpl()
{
}

CryptoErrc DecryptorPrivateImpl::SetKey(std::uint32_t keyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc DecryptorPrivateImpl::ProcessBlock(const std::uint8_t* in,
                                              size_t inSize,
                                              std::uint8_t* out,
                                              size_t& outSize)
{
    return processBlock(true, in, inSize, out, outSize);
}

CryptoErrc DecryptorPrivateImpl::ProcessBlockWithoutPadding(const std::uint8_t* in,
                                                            size_t inSize,
                                                            std::uint8_t* out,
                                                            size_t& outSize)
{
    return processBlock(false, in, inSize, out, outSize);
}

CryptoErrc DecryptorPrivateImpl::processBlock(bool withPadding,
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
