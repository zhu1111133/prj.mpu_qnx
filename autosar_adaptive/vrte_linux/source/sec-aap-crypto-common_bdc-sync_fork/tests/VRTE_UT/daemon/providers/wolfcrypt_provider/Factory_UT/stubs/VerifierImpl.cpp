#include "providers/wolfcrypt_provider/VerifierImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

using namespace ara::crypto;

VerifierImpl::VerifierImpl(svc::crypto::keystore::IKeyStorageProvider& ksp, CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

VerifierImpl::~VerifierImpl()
{
}

CryptoErrc VerifierImpl::SetKey(std::uint32_t id)
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::Verify(ReadOnlyMemRegion value,
                                ReadOnlyMemRegion signature,
                                ReadOnlyMemRegion context,
                                bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::VerifyPrehashed(CryptoAlgId hashAlgId,
                                         ReadOnlyMemRegion hashValue,
                                         std::uint32_t signatureId,
                                         ReadOnlyMemRegion context,
                                         bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::VerifyPrehashed(std::uint64_t hashFuncId,
                                         std::uint32_t signatureId,
                                         ReadOnlyMemRegion context,
                                         bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::VerifyPrehashed(std::uint64_t hashFuncId,
                                         ReadOnlyMemRegion signature,
                                         ReadOnlyMemRegion context,
                                         bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::verify(bool isPreHashed,
                                ReadOnlyMemRegion value,
                                ReadOnlyMemRegion signature,
                                ReadOnlyMemRegion context,
                                bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::verifyRsaPss(bool isPreHashed,
                                      ReadOnlyMemRegion value,
                                      ReadOnlyMemRegion signature,
                                      ReadOnlyMemRegion context,
                                      bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::verifyRsaPkcs1v15(bool isPreHashed,
                                           ReadOnlyMemRegion value,
                                           ReadOnlyMemRegion signature,
                                           ReadOnlyMemRegion context,
                                           bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::verifyEd25199(bool isPreHashed,
                                       ReadOnlyMemRegion value,
                                       ReadOnlyMemRegion signature,
                                       ReadOnlyMemRegion context,
                                       bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

CryptoErrc VerifierImpl::verifyEcdsaP256(bool isPreHashed,
                                         ReadOnlyMemRegion value,
                                         ReadOnlyMemRegion signature,
                                         ReadOnlyMemRegion context,
                                         bool& result) const noexcept
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
