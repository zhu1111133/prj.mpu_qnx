#include "DecryptorPrivateImpl.hpp"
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

DecryptorPrivateImpl::DecryptorPrivateImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

DecryptorPrivateImpl::~DecryptorPrivateImpl()
{
}

CryptoErrc DecryptorPrivateImpl::SetKey(std::uint32_t keyId)
{
    static_cast<void>(keyId);
    LOG_INFO << "DecryptorPrivateImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc DecryptorPrivateImpl::ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                              std::uint8_t* out,
                                              size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "DecryptorPrivateImpl::ProcessBlock reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc DecryptorPrivateImpl::ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                            std::uint8_t* out,
                                                            size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "DecryptorPrivateImpl::ProcessBlockWithoutPadding reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
