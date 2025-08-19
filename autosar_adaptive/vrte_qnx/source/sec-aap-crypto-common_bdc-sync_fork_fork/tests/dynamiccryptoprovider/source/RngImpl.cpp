#include "RngImpl.hpp"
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

RngImpl::RngImpl(CryptoAlgId algId): mAlgId{algId}
{
    LOG_INFO << "RNG/GLOBAL initialized";
}

RngImpl::~RngImpl()
{
}

CryptoErrc RngImpl::Init()
{
    return CryptoErrc::kNoError;
}

CryptoErrc RngImpl::IsGlobalInitialized()
{
    return CryptoErrc::kNoError;
}

CryptoErrc RngImpl::Generate(std::uint8_t* out, size_t outSize)
{
    LOG_INFO << "algId = " << ((mAlgId == CtxAlgId::RNG_GLOBAL) ? "RNG/GLOBAL" : "RNG/LOCAL");

    memset(out, 0xa, outSize);

    return CryptoErrc::kNoError;
}

CryptoErrc RngImpl::Free()
{
    return CryptoErrc::kNoError;
}

CryptoErrc RngImpl::Seed(const ReadOnlyMemRegion in)
{
    static_cast<void>(in);
    return CryptoErrc::kBusyResource;
}

CryptoErrc RngImpl::Seed(const std::uint32_t objId)
{
    static_cast<void>(objId);
    return CryptoErrc::kUnsupported;
}

CryptoErrc RngImpl::SetKey(const std::uint32_t objId)
{
    static_cast<void>(objId);
    return CryptoErrc::kUnsupported;
}

CryptoErrc RngImpl::AddEntropy(const ReadOnlyMemRegion in)
{
    static_cast<void>(in);
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
