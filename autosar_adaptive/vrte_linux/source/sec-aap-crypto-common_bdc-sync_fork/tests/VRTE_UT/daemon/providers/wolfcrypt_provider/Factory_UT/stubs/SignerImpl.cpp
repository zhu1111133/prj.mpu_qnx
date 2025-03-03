#include "providers/wolfcrypt_provider/SignerImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

SignerImpl::SignerImpl(keystore::IKeyStorageProvider& ksp, CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

SignerImpl::~SignerImpl()
{
}

CryptoErrc SignerImpl::SetKey(std::uint32_t id)
{
    return CryptoErrc::kNoError;
}

CryptoErrc
SignerImpl::Sign(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::SignPreHashed(std::uint64_t hashFuncId,
                                     std::uint32_t& keyId,
                                     ara::crypto::Guid& generator,
                                     std::uint64_t& version,
                                     size_t& signatureSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::SignPreHashedWithValue(const std::uint8_t* in,
                                              std::size_t inSize,
                                              std::uint32_t& keyId,
                                              ara::crypto::Guid& generator,
                                              std::uint64_t& version,
                                              size_t& signatureSize)
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::createSignature(std::uint8_t* value,
                                       std::size_t valueSize,
                                       std::uint64_t signAlg,
                                       std::uint32_t& outKeyId,
                                       Guid& generator,
                                       std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::signRsaPss(bool isPrehashed,
                                  const std::uint8_t* in,
                                  std::size_t inSize,
                                  std::uint8_t* out,
                                  size_t& outSize) const
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::signRsaPkcs1v15(bool isPrehashed,
                                       const std::uint8_t* in,
                                       std::size_t inSize,
                                       std::uint8_t* out,
                                       size_t& outSize) const
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::signEd25519(bool isPrehashed,
                                   const std::uint8_t* in,
                                   std::size_t inSize,
                                   std::uint8_t* out,
                                   size_t& outSize) const
{
    return CryptoErrc::kNoError;
}

CryptoErrc SignerImpl::signEcdsaP256(bool isPrehashed,
                                     const std::uint8_t* in,
                                     std::size_t inSize,
                                     std::uint8_t* out,
                                     size_t& outSize) const
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
