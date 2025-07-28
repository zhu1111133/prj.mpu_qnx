#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_MSGRECOVERYIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_MSGRECOVERYIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/MsgRecovery.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class MsgRecoveryImpl final : public MsgRecovery
{
public:
    MsgRecoveryImpl(keystore::IKeyStorageProvider& ksp);
    ~MsgRecoveryImpl() override;

    MsgRecoveryImpl(const MsgRecoveryImpl&) = delete;
    MsgRecoveryImpl& operator=(const MsgRecoveryImpl&) = delete;
    MsgRecoveryImpl(MsgRecoveryImpl&&) = delete;
    MsgRecoveryImpl& operator=(MsgRecoveryImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;
    ara::crypto::CryptoErrc DecodeAndVerify(const std::uint8_t* in,
                                            size_t inSize,
                                            std::uint8_t* out,
                                            size_t& outSize) override;

private:
    keystore::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
