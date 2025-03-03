#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

KeyDerivFuncImpl::KeyDerivFuncImpl(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                   ksp::IKeyStorageProvider& ksp,
                                   CryptoAlgId algId):
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mBlockCipher{ksp}
{
}

CryptoErrc KeyDerivFuncImpl::Init(ara::crypto::CryptoAlgId targetAlgId,
                                  std::size_t targetKeySize,
                                  ara::crypto::AllowedUsageFlags targetAllowedUsage,
                                  ara::crypto::ReadOnlyMemRegion ctxLabel)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::AddSalt(const ReadOnlyMemRegion salt)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::AddSecretSalt(const std::uint32_t seedId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::ConfigIterations(std::uint32_t iterations)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::SetSourceKeyMaterial(const std::uint32_t keyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::Derive(bool isSession,
                                    bool isExportable,
                                    ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
