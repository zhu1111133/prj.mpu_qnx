#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_SIGNERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_SIGNERIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Signer.hpp"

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
    SignerImpl(keystore::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~SignerImpl() override;

    SignerImpl(const SignerImpl&) = delete;
    SignerImpl& operator=(const SignerImpl&) = delete;
    SignerImpl(SignerImpl&&) = delete;
    SignerImpl& operator=(SignerImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;

    ara::crypto::CryptoErrc
    Sign(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc SignPreHashed(std::uint64_t hashFuncId,
                                          std::uint32_t& keyId,
                                          ara::crypto::Guid& generator,
                                          std::uint64_t& version,
                                          size_t& signatureSize) override;

    ara::crypto::CryptoErrc SignPreHashedWithValue(const std::uint8_t* in,
                                                   std::size_t inSize,
                                                   std::uint32_t& keyId,
                                                   ara::crypto::Guid& generator,
                                                   std::uint64_t& version,
                                                   size_t& signatureSize) override;

private:
    ara::crypto::CryptoErrc createSignature(std::uint8_t* value,
                                            std::size_t valueSize,
                                            std::uint64_t signAlg,
                                            std::uint32_t& outKeyId,
                                            ara::crypto::Guid& generator,
                                            std::uint64_t& version);

    ara::crypto::CryptoErrc sign(bool isPrehashed,
                                 const std::uint8_t* in,
                                 std::size_t inSize,
                                 std::uint8_t* out,
                                 size_t& outSize) const;

    ara::crypto::CryptoErrc signRsaPss(bool isPrehashed,
                                       const std::uint8_t* in,
                                       std::size_t inSize,
                                       std::uint8_t* out,
                                       size_t& outSize) const;

    ara::crypto::CryptoErrc signRsaPkcs1v15(bool isPrehashed,
                                            const std::uint8_t* in,
                                            std::size_t inSize,
                                            std::uint8_t* out,
                                            size_t& outSize) const;

    ara::crypto::CryptoErrc signEd25519(bool isPrehashed,
                                        const std::uint8_t* in,
                                        std::size_t inSize,
                                        std::uint8_t* out,
                                        size_t& outSize) const;

    ara::crypto::CryptoErrc signEcdsaP256(bool isPrehashed,
                                          const std::uint8_t* in,
                                          std::size_t inSize,
                                          std::uint8_t* out,
                                          size_t& outSize) const;

private:
    keystore::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0U};

    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
