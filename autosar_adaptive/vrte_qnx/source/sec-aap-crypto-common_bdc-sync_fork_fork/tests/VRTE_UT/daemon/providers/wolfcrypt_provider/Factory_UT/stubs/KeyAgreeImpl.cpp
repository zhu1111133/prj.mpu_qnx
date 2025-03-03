#include "providers/wolfcrypt_provider/KeyAgreeImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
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
    return CryptoErrc::kNoError;
}

CryptoErrc KeyAgreeImpl::AgreeKeyWithKdf(const ara::crypto::CryptoAlgId targetAlgId,
                                         const ara::crypto::CryptoAlgId kdfAlgId,
                                         const ara::crypto::AllowedUsageFlags allowedUsage,
                                         const ara::crypto::ReadOnlyMemRegion salt,
                                         const std::uint32_t otherKeyId,
                                         const std::uint64_t kdfId,
                                         ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyAgreeImpl::AgreeKey(const ara::crypto::CryptoAlgId targetAlgId,
                                  const ara::crypto::AllowedUsageFlags allowedUsage,
                                  const ara::crypto::ReadOnlyMemRegion salt,
                                  const std::uint32_t otherKeyId,
                                  ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyAgreeImpl::AgreeSeed(const std::uint32_t otherKeyId,
                                   const ara::crypto::AllowedUsageFlags seedAllowedUsage,
                                   std::uint32_t& seedId)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
