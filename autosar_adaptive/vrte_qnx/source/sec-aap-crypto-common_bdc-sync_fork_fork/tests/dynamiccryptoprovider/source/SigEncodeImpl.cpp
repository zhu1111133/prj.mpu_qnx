#include "SigEncodeImpl.hpp"
#include "CryptoLog.hpp"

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

SigEncodeImpl::SigEncodeImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

SigEncodeImpl::~SigEncodeImpl()
{
}

CryptoErrc SigEncodeImpl::SetKey(std::uint32_t id)
{
    static_cast<void>(id);
    LOG_INFO << "SigEncodeImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc SigEncodeImpl::SignAndEncode(const ara::crypto::ReadOnlyMemRegion in,
                                        std::uint8_t* out,
                                        size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "SigEncodeImpl::SignAndEncode reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
