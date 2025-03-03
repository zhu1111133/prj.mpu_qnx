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

DecryptorPrivateImpl::DecryptorPrivateImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

DecryptorPrivateImpl::~DecryptorPrivateImpl()
{
}

CryptoErrc DecryptorPrivateImpl::SetKey(std::uint32_t keyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc DecryptorPrivateImpl::ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                              std::uint8_t* out,
                                              size_t& outSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc DecryptorPrivateImpl::ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                            std::uint8_t* out,
                                                            size_t& outSize)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
