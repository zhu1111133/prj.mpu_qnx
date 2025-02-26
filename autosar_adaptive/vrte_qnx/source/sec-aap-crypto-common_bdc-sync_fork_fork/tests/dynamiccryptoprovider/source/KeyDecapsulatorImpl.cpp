#include "KeyDecapsulatorImpl.hpp"
#include "util/CryptoLog.hpp"

#include "datastore/DataStore.hpp"
//#include "util/AdaptiveCryptoUtils.hpp"
//#include "util/BytesUtil.hpp"
//#include "util/ksp/CryptoObjectCleanup.hpp"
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

KeyDecapsulatorImpl::KeyDecapsulatorImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

KeyDecapsulatorImpl::~KeyDecapsulatorImpl()
{
}

CryptoErrc KeyDecapsulatorImpl::SetKey(const std::uint32_t keyId)
{
    static_cast<void>(keyId);
    LOG_INFO << "KeyDecapsulatorImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyDecapsulatorImpl::DecapsulateSeed(const ara::crypto::ReadOnlyMemRegion in,
                                                std::uint32_t& keyId,
                                                size_t& keySize,
                                                ara::crypto::CryptoObjectUid& couid)
{
    static_cast<void>(in);
    static_cast<void>(keyId);
    static_cast<void>(keySize);
    static_cast<void>(couid);
    LOG_INFO << "KeyDecapsulatorImpl::DecapsulateSeed reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyDecapsulatorImpl::DecapsulateKey(const ara::crypto::ReadOnlyMemRegion in,
                                               const std::uint64_t kdfId,
                                               const ara::crypto::CryptoAlgId kekAlgId,
                                               const ara::crypto::CryptoAlgId keyingDataAlgId,
                                               const ara::crypto::AllowedUsageFlags allowedUsage,
                                               std::uint32_t& keyId,
                                               size_t& keySize,
                                               ara::crypto::CryptoObjectUid& couid)
{
    static_cast<void>(in);
    static_cast<void>(kdfId);
    static_cast<void>(kekAlgId);
    static_cast<void>(keyingDataAlgId);
    static_cast<void>(allowedUsage);
    static_cast<void>(keyId);
    static_cast<void>(couid);
    static_cast<void>(keySize);
    LOG_INFO << "KeyDecapsulatorImpl::DecapsulateKey reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
