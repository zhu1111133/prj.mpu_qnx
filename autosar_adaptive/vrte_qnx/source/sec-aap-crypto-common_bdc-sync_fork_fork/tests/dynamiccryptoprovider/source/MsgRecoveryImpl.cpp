#include "MsgRecoveryImpl.hpp"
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

MsgRecoveryImpl::MsgRecoveryImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

MsgRecoveryImpl::~MsgRecoveryImpl()
{
}

CryptoErrc MsgRecoveryImpl::SetKey(std::uint32_t id)
{
    static_cast<void>(id);
    LOG_INFO << "MsgRecoveryImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc MsgRecoveryImpl::DecodeAndVerify(const ara::crypto::ReadOnlyMemRegion in,
                                            std::uint8_t* out,
                                            size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "MsgRecoveryImpl::DecodeAndVerify reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
