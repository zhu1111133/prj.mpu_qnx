/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_RNGIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_RNGIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include <mutex>

#include "AlgId.hpp"
#include "providers/Rng.hpp"
#include "wolfssl/wolfcrypt/random.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

class RngImpl final : public Rng
{
public:
    RngImpl(ara::crypto::CryptoAlgId algId);

    ~RngImpl() override;

    RngImpl(const RngImpl&) = delete;
    RngImpl& operator=(const RngImpl&) = delete;
    RngImpl(RngImpl&&) = delete;
    RngImpl& operator=(RngImpl&&) = delete;

    ara::crypto::CryptoErrc Init() override;

    ara::crypto::CryptoErrc Free() override;

    ara::crypto::CryptoErrc IsGlobalInitialized() override;

    ara::crypto::CryptoErrc Generate(std::uint8_t* out, size_t outSize) override;

    /* WolfCrypt Gets the seed (from OS) and key cipher for rng
     * Didn't find a way to seed, or reseed manually */
    ara::crypto::CryptoErrc Seed(const ara::crypto::ReadOnlyMemRegion in) override;
    ara::crypto::CryptoErrc Seed(const std::uint32_t objId) override;
    ara::crypto::CryptoErrc SetKey(const std::uint32_t objId) override;
    ara::crypto::CryptoErrc AddEntropy(const ara::crypto::ReadOnlyMemRegion in) override;

    class DeleteRng
    {
    public:
        void operator()(WC_RNG* rng) const;
    };

    // access to mGlobalRng must be protected by mGlobalRngMutex
    static std::mutex mGlobalRngMutex;
    static std::unique_ptr<WC_RNG, DeleteRng> mGlobalRng;

private:
    ara::crypto::CryptoAlgId mAlgId{};

    std::unique_ptr<WC_RNG> mLocalRng{};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
