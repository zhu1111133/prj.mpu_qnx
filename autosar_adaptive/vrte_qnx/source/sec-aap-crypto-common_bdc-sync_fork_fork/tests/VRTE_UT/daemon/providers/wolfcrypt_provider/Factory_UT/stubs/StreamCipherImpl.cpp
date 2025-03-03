#include "providers/wolfcrypt_provider/StreamCipherImpl.hpp"
#include "crypto_error_domain.h"
#include "entry_point.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

StreamCipherImpl::StreamCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

StreamCipherImpl::~StreamCipherImpl()
{
}

ara::crypto::CryptoErrc StreamCipherImpl::SetKey(const std::uint32_t keyId,
                                                 const ara::crypto::CryptoTransform transform)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::Start(const ara::crypto::ReadOnlyMemRegion iv)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::Start(const std::uint32_t objId)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::Seek(const std::int64_t offset, const bool fromBegin)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                        ara::crypto::ReadWriteMemRegion out)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
StreamCipherImpl::ProcessSingleShot(const ara::crypto::ReadWriteMemRegion dataOut,
                                    const ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::FinishBlock(const ara::crypto::ReadOnlyMemRegion in,
                                                      ara::crypto::ReadWriteMemRegion out)
{
    return ara::crypto::CryptoErrc::kNoError;
}

CtrIV::CtrIV()
{
}

CtrIV::~CtrIV()
{
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
