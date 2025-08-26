#include "providers/wolfcrypt_provider/SignerImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

SignerImpl::SignerImpl(ksp::IKeyStorageProvider& ksp, CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

SignerImpl::~SignerImpl()
{
}

CryptoErrc SignerImpl::SetKey(std::uint32_t id)
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::Sign(const ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::SignPreHashed(std::uint64_t hashFuncId,
                                     cryp::CryptoObject::COIdentifier& signatureCoid,
                                     size_t& signatureSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::SignPreHashedWithValue(const ReadOnlyMemRegion in,
                                              cryp::CryptoObject::COIdentifier& signatureCoid,
                                              size_t& signatureSize)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
