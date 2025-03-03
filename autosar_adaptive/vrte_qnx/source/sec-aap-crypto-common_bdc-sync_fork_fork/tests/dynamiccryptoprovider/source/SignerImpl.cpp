#include "SignerImpl.hpp"
#include "util/CryptoLog.hpp"

//#include "datastore/DataStore.hpp"
//#include "util/AlgId.hpp"
//#include "util/BytesUtil.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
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
    static_cast<void>(id);
    LOG_INFO << "SignerImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc SignerImpl::Sign(const ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "SignerImpl::Sign reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc SignerImpl::SignPreHashed(std::uint64_t hashFuncId,
                                     ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                                     size_t& signatureSize)
{
    static_cast<void>(hashFuncId);
    static_cast<void>(signatureCoid);
    static_cast<void>(signatureSize);
    LOG_INFO << "SignerImpl::SignPreHashed reached.";
    return CryptoErrc::kRuntimeFault;
}

CryptoErrc
SignerImpl::SignPreHashedWithValue(const ReadOnlyMemRegion in,
                                   ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                                   size_t& signatureSize)

{
    static_cast<void>(in);
    static_cast<void>(signatureCoid);
    static_cast<void>(signatureSize);
    LOG_INFO << "SignerImpl::SignPreHashedWithValue reached.";
    return CryptoErrc::kRuntimeFault;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
