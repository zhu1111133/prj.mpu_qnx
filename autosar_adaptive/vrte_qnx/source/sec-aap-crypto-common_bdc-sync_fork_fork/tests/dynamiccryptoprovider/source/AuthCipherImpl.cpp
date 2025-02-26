#include "AuthCipherImpl.hpp"

#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ara::crypto;

AuthCipherImpl::AuthCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

AuthCipherImpl::~AuthCipherImpl()
{
}

CryptoErrc AuthCipherImpl::SetKey(const uint32_t keyGuid, ara::crypto::CryptoTransform transform)
{
    static_cast<void>(keyGuid);
    static_cast<void>(transform);
    LOG_INFO << "AuthCipherImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::Encrypt(const ReadOnlyMemRegion in, ReadWriteMemRegion out)
{
    static_cast<void>(out);
    static_cast<void>(in);
    LOG_INFO << "AuthCipherImpl::Encrypt reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::Decrypt(const ReadOnlyMemRegion in,
                                   const ReadOnlyMemRegion authTag,
                                   ReadWriteMemRegion out)
{
    static_cast<void>(authTag);
    static_cast<void>(out);
    static_cast<void>(in);

    LOG_INFO << "AuthCipherImpl::Decrypt reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::Start(const ara::crypto::ReadOnlyMemRegion iIV)
{
    static_cast<void>(iIV);
    LOG_INFO << "AuthCipherImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::Start(const uint32_t keyGuid)
{
    static_cast<void>(keyGuid);
    LOG_INFO << "AuthCipherImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::UpdateAssociatedData(const ara::crypto::ReadOnlyMemRegion in)
{
    static_cast<void>(in);
    LOG_INFO << "AuthCipherImpl::UpdateAssociatedData reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::UpdateAssociatedData(const uint32_t restrictedObjId)
{
    static_cast<void>(restrictedObjId);
    LOG_INFO << "AuthCipherImpl::UpdateAssociatedData reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::GetDigest(uint8_t* out, size_t& outSize)
{
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "AuthCipherImpl::GetDigest reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::CompareTag(const ara::crypto::ReadOnlyMemRegion in,
                                      const size_t offset,
                                      bool& result)
{
    static_cast<void>(in);
    size_t size = in.size() - offset;
    result = false;
    LOG_INFO << "AuthCipherImpl::CompareTag reached." << "Data " << in.data() << " with size "
             << size;
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::SingleShotDecrypt(
    const ara::crypto::ReadOnlyMemRegion associatedData,
    const ara::crypto::ReadOnlyMemRegion iv,
    const ara::crypto::ReadWriteMemRegion inOut,
    const ara::crypto::ReadOnlyMemRegion authTag)
{
    static_cast<void>(associatedData);
    static_cast<void>(iv);
    static_cast<void>(inOut);
    static_cast<void>(authTag);
    return CryptoErrc::kUnsupported;
}

CryptoErrc AuthCipherImpl::SingleShotEncrypt(
    const ara::crypto::ReadOnlyMemRegion associatedData,
    const ara::crypto::ReadOnlyMemRegion iv,
    const ara::crypto::ReadWriteMemRegion inOut,
    const ara::crypto::ReadWriteMemRegion authTag)
{
    static_cast<void>(associatedData);
    static_cast<void>(iv);
    static_cast<void>(inOut);
    static_cast<void>(authTag);
    LOG_INFO << "AuthCipherImpl::SingleShotEncrypt reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
