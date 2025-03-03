#include "providers/wolfcrypt_provider/AuthCipherImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
AuthCipherImpl::AuthCipherImpl(keystore::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

AuthCipherImpl::~AuthCipherImpl()
{
}

ara::crypto::CryptoErrc AuthCipherImpl::SetKey(const uint32_t keyGuid,
                                               ara::crypto::CryptoTransform transform)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
AuthCipherImpl::Encrypt(const uint8_t* in, const size_t inSize, uint8_t* out, const size_t outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Decrypt(const uint8_t* in,
                                                const size_t inSize,
                                                const uint8_t* authTag,
                                                const size_t authTagSize,
                                                uint8_t* out,
                                                const size_t outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Start(const uint8_t* iIV, const size_t sizeIV)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Start(const uint32_t keyGuid)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::UpdateAssociatedData(const uint8_t* in, const size_t inSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::UpdateAssociatedData(const uint32_t keyGuid)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::GetDigest(uint8_t* out, size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
AuthCipherImpl::CompareTag(const uint8_t* in, const size_t inSize, bool& result)
{
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
