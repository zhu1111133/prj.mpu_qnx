/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_SIGENCODEIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_SIGENCODEIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "ksp/IKeyStorageProvider.hpp"
#include "providers/SigEncode.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class SigEncodeImpl final : public SigEncode
{
public:
    SigEncodeImpl(ksp::IKeyStorageProvider& ksp);
    ~SigEncodeImpl() override;

    SigEncodeImpl(const SigEncodeImpl&) = delete;
    SigEncodeImpl& operator=(const SigEncodeImpl&) = delete;
    SigEncodeImpl(SigEncodeImpl&&) = delete;
    SigEncodeImpl& operator=(SigEncodeImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t id) override;

    ara::crypto::CryptoErrc SignAndEncode(const ara::crypto::ReadOnlyMemRegion in,
                                          std::uint8_t* out,
                                          size_t& outSize) override;

private:
    ksp::IKeyStorageProvider& mKsp;

    std::uint32_t mKeyId{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
