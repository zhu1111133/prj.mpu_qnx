#include "KeyEncapsulatorImpl.hpp"

#include "util/CryptoLog.hpp"
//#include "util/AdaptiveCryptoUtils.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ara::crypto;

KeyEncapsulatorImpl::KeyEncapsulatorImpl(ksp::IKeyStorageProvider& ksp):
    mKsp{ksp}
{
}

KeyEncapsulatorImpl::~KeyEncapsulatorImpl()
{
}

CryptoErrc KeyEncapsulatorImpl::Encapsulate(const std::size_t size,
                                            std::uint64_t kdfId,
                                            std::uint8_t* out,
                                            std::size_t& outLen)
{
    static_cast<void>(size);
    static_cast<void>(kdfId);
    static_cast<void>(out);
    static_cast<void>(outLen);
    LOG_INFO << "KeyEncapsulatorImpl::Encapsulate reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyEncapsulatorImpl::SetKey(const std::uint32_t iGuiPub)
{
    static_cast<void>(iGuiPub);
    LOG_INFO << "KeyEncapsulatorImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyEncapsulatorImpl::AddKeyingData(const std::uint32_t keyGuid)
{
    static_cast<void>(keyGuid);
    LOG_INFO << "KeyEncapsulatorImpl::AddKeyingData reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
