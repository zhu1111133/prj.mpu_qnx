#include "StreamCipherImpl.hpp"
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

StreamCipherImpl::StreamCipherImpl(ksp::IKeyStorageProvider& ksp, CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

StreamCipherImpl::~StreamCipherImpl()
{
}

CryptoErrc StreamCipherImpl::ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                           ara::crypto::ReadWriteMemRegion out)
{
    static_cast<void>(in);
    static_cast<void>(out);
    LOG_INFO << "StreamCipherImpl::ProcessBlocks reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc StreamCipherImpl::FinishBlock(const ara::crypto::ReadOnlyMemRegion in,
                                    ara::crypto::ReadWriteMemRegion out)
{
    static_cast<void>(in);
    static_cast<void>(out);
    LOG_INFO << "StreamCipherImpl::Finish reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc StreamCipherImpl::SetKey(const uint32_t keyId, const CryptoTransform transform)
{
    static_cast<void>(keyId);
    static_cast<void>(transform);
    LOG_INFO << "StreamCipherImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc StreamCipherImpl::Start(const ReadOnlyMemRegion iv)
{
    static_cast<void>(iv);
    LOG_INFO << "StreamCipherImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc StreamCipherImpl::Start(const uint32_t objId)
{
    static_cast<void>(objId);
    LOG_INFO << "StreamCipherImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc StreamCipherImpl::Seek(const int64_t offset, const bool fromBegin)
{
    static_cast<void>(offset);
    static_cast<void>(fromBegin);
    LOG_INFO << "StreamCipherImpl::Seek reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc
StreamCipherImpl::ProcessSingleShot(const ara::crypto::ReadWriteMemRegion dataOut,
                                    const ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv)
{
    // static_cast<void>(dataIn);
    static_cast<void>(dataOut);
    static_cast<void>(iv);
    LOG_INFO << "StreamCipherImpl::SingleShotEncDec reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
