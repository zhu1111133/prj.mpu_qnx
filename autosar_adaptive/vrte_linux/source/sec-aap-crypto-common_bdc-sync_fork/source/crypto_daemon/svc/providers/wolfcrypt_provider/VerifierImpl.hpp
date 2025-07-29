#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_VERIFIERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_VERIFIERIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Verifier.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

class VerifierImpl : public Verifier
{
public:
    VerifierImpl(svc::crypto::keystore::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~VerifierImpl() override;

    VerifierImpl(const VerifierImpl&) = delete;
    VerifierImpl& operator=(const VerifierImpl&) = delete;
    VerifierImpl(VerifierImpl&&) = delete;
    VerifierImpl& operator=(VerifierImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;

    ara::crypto::CryptoErrc Verify(ara::crypto::ReadOnlyMemRegion value,
                                   ara::crypto::ReadOnlyMemRegion signature,
                                   ara::crypto::ReadOnlyMemRegion context,
                                   bool& result) const noexcept override;

    ara::crypto::CryptoErrc VerifyPrehashed(ara::crypto::CryptoAlgId hashAlgId,
                                            ara::crypto::ReadOnlyMemRegion hashValue,
                                            std::uint32_t signatureId,
                                            ara::crypto::ReadOnlyMemRegion context,
                                            bool& result) const noexcept override;

    ara::crypto::CryptoErrc VerifyPrehashed(std::uint64_t hashFuncId,
                                            std::uint32_t signatureId,
                                            ara::crypto::ReadOnlyMemRegion context,
                                            bool& result) const noexcept override;

    ara::crypto::CryptoErrc VerifyPrehashed(std::uint64_t hashFuncId,
                                            ara::crypto::ReadOnlyMemRegion signature,
                                            ara::crypto::ReadOnlyMemRegion context,
                                            bool& result) const noexcept override;

private:
    ara::crypto::CryptoErrc verifyRsaPss(bool isPreHashed,
                                         ara::crypto::ReadOnlyMemRegion value,
                                         ara::crypto::ReadOnlyMemRegion signature,
                                         ara::crypto::ReadOnlyMemRegion context,
                                         bool& result) const noexcept;

    ara::crypto::CryptoErrc verifyRsaPkcs1v15(bool isPreHashed,
                                              ara::crypto::ReadOnlyMemRegion value,
                                              ara::crypto::ReadOnlyMemRegion signature,
                                              ara::crypto::ReadOnlyMemRegion context,
                                              bool& result) const noexcept;

    ara::crypto::CryptoErrc verifyEd25199(bool isPreHashed,
                                          ara::crypto::ReadOnlyMemRegion value,
                                          ara::crypto::ReadOnlyMemRegion signature,
                                          ara::crypto::ReadOnlyMemRegion context,
                                          bool& result) const noexcept;

    ara::crypto::CryptoErrc verifyEcdsaP256(bool isPreHashed,
                                            ara::crypto::ReadOnlyMemRegion value,
                                            ara::crypto::ReadOnlyMemRegion signature,
                                            ara::crypto::ReadOnlyMemRegion context,
                                            bool& result) const noexcept;

private:
    ara::crypto::CryptoErrc verify(bool isPreHashed,
                                   ara::crypto::ReadOnlyMemRegion value,
                                   ara::crypto::ReadOnlyMemRegion signature,
                                   ara::crypto::ReadOnlyMemRegion context,
                                   bool& result) const noexcept;

    svc::crypto::keystore::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0U};

    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
