#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_AUTHCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_AUTHCIPHERIMPL_HPP_

// keep this as first include
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/AuthCipher.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include <wolfssl/wolfcrypt/aes.h>

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class AuthCipherImpl final : public AuthCipher
{
public:
    AuthCipherImpl(keystore::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~AuthCipherImpl() override;

    AuthCipherImpl(const AuthCipherImpl&) = delete;
    AuthCipherImpl& operator=(const AuthCipherImpl&) = delete;
    AuthCipherImpl(AuthCipherImpl&&) = delete;
    AuthCipherImpl& operator=(AuthCipherImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                   ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc Encrypt(const std::uint8_t* in,
                                    const size_t inSize,
                                    std::uint8_t* out,
                                    const size_t outSize) override;

    ara::crypto::CryptoErrc Decrypt(const std::uint8_t* in,
                                    const size_t inSize,
                                    const std::uint8_t* authTag,
                                    const size_t authTagSize,
                                    std::uint8_t* out,
                                    const size_t outSize) override;

    ara::crypto::CryptoErrc Start(const std::uint8_t* iIV, const size_t sizeIV) override;

    ara::crypto::CryptoErrc Start(const std::uint32_t seedId) override;

    ara::crypto::CryptoErrc UpdateAssociatedData(const std::uint8_t* in,
                                                 const size_t inSize) override;

    ara::crypto::CryptoErrc UpdateAssociatedData(const std::uint32_t restrictedObjId) override;

    ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc
    CompareTag(const std::uint8_t* in, const size_t inSize, bool& result) override;

private:
    keystore::IKeyStorageProvider& mKsp;

    std::uint32_t mIvSeedId{0U};
    std::uint32_t mKeyId{0U};
    Aes mAes{};
    ara::core::Vector<std::uint8_t> mAssociatedData{};
    std::array<std::uint8_t, api::utils::AES_BLOCK_SIZE_16> mAuthTag{};
    std::vector<std::uint8_t> mIv{};
    std::uint32_t mAssociatedDataRestrictedObjId{0U};

    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
