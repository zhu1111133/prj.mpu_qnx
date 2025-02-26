#include "HashFuncImpl.hpp"
#include "util/CryptoLog.hpp"

//#include "util/BytesUtil.hpp"
//#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ara::crypto;

HashFuncImpl::HashFuncImpl(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                           ksp::IKeyStorageProvider& ksp,
                           ara::crypto::CryptoAlgId algId):
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mAlgId{algId}
{
}

HashFuncImpl::~HashFuncImpl()
{
}

CryptoErrc HashFuncImpl::Start(const ara::crypto::ReadOnlyMemRegion in)
{
    static_cast<void>(in);
    LOG_INFO << "HashFuncImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc HashFuncImpl::Start(std::uint32_t id)
{
    static_cast<void>(id);
    LOG_INFO << "HashFuncImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc HashFuncImpl::Update(const ara::crypto::ReadOnlyMemRegion in)
{
    static_cast<void>(in);
    LOG_INFO << "HashFuncImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc HashFuncImpl::Update(const std::uint32_t id)
{
    static_cast<void>(id);
    LOG_INFO << "HashFuncImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc HashFuncImpl::Finish()
{
    LOG_INFO << "HashFuncImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc HashFuncImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "HashFuncImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc
HashFuncImpl::Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result)
{
    static_cast<void>(in);
    size_t size = in.size() - offset;
    result = false;
    LOG_INFO << "HashFuncImpl::Start reached."
             << "Data " << in.data() << " with size " << size;
    return CryptoErrc::kUnsupported;
}

ara::core::Result<std::size_t>
HashFuncImpl::Hash(ara::crypto::ReadOnlyMemRegion dataIn,
                   std::size_t truncationLength,
                   ara::crypto::ReadWriteMemRegion dataOut,
                   ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    static_cast<void>(dataIn);
    static_cast<void>(truncationLength);
    static_cast<void>(dataOut);
    static_cast<void>(iv);
    LOG_INFO << "HashFuncImpl::Start reached.";
    return ara::core::Result<std::size_t>::FromError(CryptoErrc::kUnsupported);
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
