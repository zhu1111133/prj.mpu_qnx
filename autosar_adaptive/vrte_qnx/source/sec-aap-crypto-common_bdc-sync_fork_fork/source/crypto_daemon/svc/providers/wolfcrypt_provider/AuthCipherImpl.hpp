/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_AUTHCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_AUTHCIPHERIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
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
    AuthCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~AuthCipherImpl() override;

    AuthCipherImpl(const AuthCipherImpl&) = delete;
    AuthCipherImpl& operator=(const AuthCipherImpl&) = delete;
    AuthCipherImpl(AuthCipherImpl&&) = delete;
    AuthCipherImpl& operator=(AuthCipherImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                   const ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc Encrypt(const ara::crypto::ReadOnlyMemRegion in,
                                    ara::crypto::ReadWriteMemRegion out) override;

    ara::crypto::CryptoErrc Decrypt(const ara::crypto::ReadOnlyMemRegion in,
                                    const ara::crypto::ReadOnlyMemRegion authTag,
                                    ara::crypto::ReadWriteMemRegion out) override;

    ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion iv) override;

    ara::crypto::CryptoErrc Start(const std::uint32_t objId) override;

    ara::crypto::CryptoErrc UpdateAssociatedData(const ara::crypto::ReadOnlyMemRegion in) override;

    ara::crypto::CryptoErrc UpdateAssociatedData(const std::uint32_t objId) override;

    ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc
    CompareTag(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result) override;

    ara::crypto::CryptoErrc
    SingleShotDecrypt(const ara::crypto::ReadOnlyMemRegion associatedData,
                      const ara::crypto::ReadOnlyMemRegion iv,
                      const ara::crypto::ReadWriteMemRegion inOut,
                      const ara::crypto::ReadOnlyMemRegion authTag) override;

    ara::crypto::CryptoErrc
    SingleShotEncrypt(const ara::crypto::ReadOnlyMemRegion associatedData,
                      const ara::crypto::ReadOnlyMemRegion iv,
                      const ara::crypto::ReadWriteMemRegion inOut,
                      const ara::crypto::ReadWriteMemRegion authTag) override;

private:
    ksp::IKeyStorageProvider& mKsp;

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
