/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_SIGNERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_SIGNERIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Signer.hpp"
#include "wolfssl/wolfcrypt/asn_public.h"
#include "wolfssl/wolfcrypt/ecc.h"
#include "wolfssl/wolfcrypt/ed25519.h"
#include "wolfssl/wolfcrypt/rsa.h"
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
class SignerImpl final : public Signer
{
public:
    SignerImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~SignerImpl() override;

    SignerImpl(const SignerImpl&) = delete;
    SignerImpl& operator=(const SignerImpl&) = delete;
    SignerImpl(SignerImpl&&) = delete;
    SignerImpl& operator=(SignerImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) override;

    ara::crypto::CryptoErrc
    Sign(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc
    SignPreHashed(const std::uint64_t hashFuncId,
                  ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                  size_t& signatureSize) override;

    ara::crypto::CryptoErrc
    SignPreHashedWithValue(const ara::crypto::ReadOnlyMemRegion in,
                           ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                           size_t& signatureSize) override;

private:
    ara::crypto::CryptoErrc
    createSignature(const ara::crypto::ReadOnlyMemRegion value,
                    ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid);

    ara::crypto::CryptoErrc sign(const bool isPrehashed,
                                 const ara::crypto::ReadOnlyMemRegion in,
                                 std::uint8_t* out,
                                 size_t& outSize) const;

    ara::crypto::CryptoErrc signRsaPss(const bool isPrehashed,
                                       const ara::crypto::ReadOnlyMemRegion in,
                                       std::uint8_t* out,
                                       size_t& outSize) const;

    ara::crypto::CryptoErrc signRsaPkcs1v15(const bool isPrehashed,
                                            const ara::crypto::ReadOnlyMemRegion in,
                                            std::uint8_t* out,
                                            size_t& outSize) const;

    ara::crypto::CryptoErrc signEd25519(const bool isPrehashed,
                                        const ara::crypto::ReadOnlyMemRegion in,
                                        std::uint8_t* out,
                                        size_t& outSize) const;

    ara::crypto::CryptoErrc signEcdsaP256(const bool isPrehashed,
                                          const ara::crypto::ReadOnlyMemRegion in,
                                          std::uint8_t* out,
                                          size_t& outSize) const;

private:
    ksp::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0U};

    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
