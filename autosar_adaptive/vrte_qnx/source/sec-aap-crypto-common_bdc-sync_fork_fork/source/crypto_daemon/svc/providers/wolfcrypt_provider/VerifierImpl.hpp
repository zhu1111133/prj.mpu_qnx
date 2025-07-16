/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_VERIFIERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_VERIFIERIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Verifier.hpp"
#include "wolfssl/wolfcrypt/asn_public.h"
#include "wolfssl/wolfcrypt/ed25519.h"
#include "wolfssl/wolfcrypt/rsa.h"
#include <wolfssl/wolfcrypt/ecc.h>
#include <wolfssl/wolfcrypt/integer.h>
#include <wolfssl/wolfcrypt/settings.h>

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
    VerifierImpl(svc::crypto::ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~VerifierImpl() override;

    VerifierImpl(const VerifierImpl&) = delete;
    VerifierImpl& operator=(const VerifierImpl&) = delete;
    VerifierImpl(VerifierImpl&&) = delete;
    VerifierImpl& operator=(VerifierImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t keyId) override;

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

    svc::crypto::ksp::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0U};

    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
