#include "KeyAgreeImpl.hpp"
#include "util/CryptoLog.hpp"

// #include "AdaptiveCryptoUtils.hpp"
// #include "KeyDerivFuncImpl.hpp"
// #include "datastore/DataStore.hpp"
// #include "util/AlgId.hpp"
// #include "util/BytesUtil.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ara::crypto;

KeyAgreeImpl::KeyAgreeImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

KeyAgreeImpl::~KeyAgreeImpl()
{
}

CryptoErrc KeyAgreeImpl::SetKey(std::uint32_t keyId)
{
    static_cast<void>(keyId);
    LOG_INFO << "KeyAgreeImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyAgreeImpl::AgreeKeyWithKdf(const ara::crypto::CryptoAlgId targetAlgId,
                                         const ara::crypto::CryptoAlgId kdfAlgId,
                                         const ara::crypto::AllowedUsageFlags allowedUsage,
                                         const ara::crypto::ReadOnlyMemRegion salt,
                                         const std::uint32_t otherKeyId,
                                         const std::uint64_t kdfId,
                                         ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    static_cast<void>(targetAlgId);
    static_cast<void>(kdfAlgId);
    static_cast<void>(allowedUsage);
    static_cast<void>(salt);
    static_cast<void>(otherKeyId);
    static_cast<void>(kdfId);
    static_cast<void>(coid);
    LOG_INFO << "KeyAgreeImpl::AgreeKeyWithKdf reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyAgreeImpl::AgreeKey(const ara::crypto::CryptoAlgId targetAlgId,
                                  const ara::crypto::AllowedUsageFlags allowedUsage,
                                  const ara::crypto::ReadOnlyMemRegion salt,
                                  const std::uint32_t otherKeyId,
                                  ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    static_cast<void>(targetAlgId);
    static_cast<void>(allowedUsage);
    static_cast<void>(salt);
    static_cast<void>(otherKeyId);
    static_cast<void>(coid);
    LOG_INFO << "KeyAgreeImpl::AgreeKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyAgreeImpl::AgreeSeed(const std::uint32_t otherKeyId,
                                   const ara::crypto::AllowedUsageFlags seedAllowedUsage,
                                   std::uint32_t& seedId)
{
    static_cast<void>(otherKeyId);
    static_cast<void>(seedAllowedUsage);
    static_cast<void>(seedId);
    LOG_INFO << "KeyAgreeImpl::AgreeSeed reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
