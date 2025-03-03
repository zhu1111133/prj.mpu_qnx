#include "EncryptorPublicImpl.hpp"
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

EncryptorPublicImpl::EncryptorPublicImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

EncryptorPublicImpl::~EncryptorPublicImpl()
{
}

CryptoErrc EncryptorPublicImpl::SetKey(std::uint32_t keyId)
{
    static_cast<void>(keyId);
    LOG_INFO << "EncryptorPublicImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc EncryptorPublicImpl::ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                             std::uint8_t* out,
                                             size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "EncryptorPublicImpl::ProcessBlock reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc EncryptorPublicImpl::ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                           std::uint8_t* out,
                                                           size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "EncryptorPublicImpl::ProcessBlockWithoutPadding reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
