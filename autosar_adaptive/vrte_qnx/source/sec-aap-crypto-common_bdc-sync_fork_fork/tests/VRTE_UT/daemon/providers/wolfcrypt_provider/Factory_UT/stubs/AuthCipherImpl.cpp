#include "providers/wolfcrypt_provider/AuthCipherImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
AuthCipherImpl::AuthCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

AuthCipherImpl::~AuthCipherImpl()
{
}

ara::crypto::CryptoErrc AuthCipherImpl::SetKey(const uint32_t keyId,
                                               ara::crypto::CryptoTransform transform)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Encrypt(const ara::crypto::ReadOnlyMemRegion in,
                                                ara::crypto::ReadWriteMemRegion out)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Decrypt(const ara::crypto::ReadOnlyMemRegion in,
                                                const ara::crypto::ReadOnlyMemRegion authTag,
                                                ara::crypto::ReadWriteMemRegion out)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Start(const ara::crypto::ReadOnlyMemRegion iv)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Start(const uint32_t objId)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
AuthCipherImpl::UpdateAssociatedData(const ara::crypto::ReadOnlyMemRegion in)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::UpdateAssociatedData(const uint32_t objId)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::GetDigest(uint8_t* out, size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::CompareTag(const ara::crypto::ReadOnlyMemRegion in,
                                                   const size_t offset,
                                                   bool& result)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::SingleShotDecrypt(
    const ara::crypto::ReadOnlyMemRegion associatedData,
    const ara::crypto::ReadOnlyMemRegion iv,
    const ara::crypto::ReadWriteMemRegion inOut,
    const ara::crypto::ReadOnlyMemRegion authTag)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::SingleShotEncrypt(
    const ara::crypto::ReadOnlyMemRegion associatedData,
    const ara::crypto::ReadOnlyMemRegion iv,
    const ara::crypto::ReadWriteMemRegion inOut,
    const ara::crypto::ReadWriteMemRegion authTag)
{
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
