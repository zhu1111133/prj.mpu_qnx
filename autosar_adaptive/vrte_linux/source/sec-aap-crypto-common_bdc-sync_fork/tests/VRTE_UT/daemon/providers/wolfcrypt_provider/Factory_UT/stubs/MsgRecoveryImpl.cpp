#include "providers/wolfcrypt_provider/MsgRecoveryImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
MsgRecoveryImpl::MsgRecoveryImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

MsgRecoveryImpl::~MsgRecoveryImpl()
{
}

ara::crypto::CryptoErrc MsgRecoveryImpl::SetKey(std::uint32_t id)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MsgRecoveryImpl::DecodeAndVerify(const std::uint8_t* in,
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
