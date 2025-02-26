#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_AUTHCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_AUTHCIPHERIMPL_HPP_

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/AuthCipher.hpp"
// #include "util/AdaptiveCryptoUtils.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class AuthCipherImpl final : public AuthCipher
{
public:
    AuthCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~AuthCipherImpl();

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyGuid,
                                   ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc Encrypt(const ara::crypto::ReadOnlyMemRegion in,
                                    ara::crypto::ReadWriteMemRegion out) override;

    ara::crypto::CryptoErrc Decrypt(const ara::crypto::ReadOnlyMemRegion in,
                                    const ara::crypto::ReadOnlyMemRegion authTag,
                                    ara::crypto::ReadWriteMemRegion out) override;

    ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion iIV) override;

    ara::crypto::CryptoErrc Start(const std::uint32_t keyGuid) override;

    ara::crypto::CryptoErrc UpdateAssociatedData(const ara::crypto::ReadOnlyMemRegion in) override;

    ara::crypto::CryptoErrc UpdateAssociatedData(const std::uint32_t restrictedObjId) override;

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
    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
