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

KeyAgreeImpl::KeyAgreeImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

KeyAgreeImpl::~KeyAgreeImpl()
{
}

CryptoErrc KeyAgreeImpl::SetKey(std::uint32_t keyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyAgreeImpl::setPublicKey(std::uint32_t keyId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyAgreeImpl::AgreeKeyWithKdf(std::uint64_t algId,
                                         std::uint64_t targetAlgId,
                                         std::uint64_t kdfAlgId,
                                         ara::crypto::AllowedUsageFlags allowedUsage,
                                         const std::uint8_t* salt,
                                         std::size_t saltSize,
                                         std::uint32_t otherKeyId,
                                         std::uint64_t kdfId,
                                         std::uint32_t& keyId,
                                         ara::crypto::Uuid& generator,
                                         std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyAgreeImpl::AgreeKey(std::uint64_t algId,
                                  std::uint64_t targetAlgId,
                                  ara::crypto::AllowedUsageFlags allowedUsage,
                                  const std::uint8_t* salt,
                                  std::size_t saltSize,
                                  std::uint32_t otherKeyId,
                                  std::uint32_t& keyId,
                                  ara::crypto::Uuid& generator,
                                  std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyAgreeImpl::AgreeSeed(std::uint64_t algId,
                                   std::uint32_t otherKeyId,
                                   ara::crypto::AllowedUsageFlags seedAllowedUsage,
                                   std::uint32_t& seedId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc KeyAgreeImpl::curve25519(ara::crypto::AllowedUsageFlags allowedUsage,
                                    std::uint32_t& id,
                                    std::uint64_t algId,
                                    ara::crypto::Uuid generator,
                                    std::uint64_t version,
                                    ara::crypto::CryptoObjectType type)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
