#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_RNGIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_RNGIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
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
    RngImpl();
    ~RngImpl() override;
    RngImpl(const RngImpl&) = delete;
    RngImpl& operator=(const RngImpl&) = delete;
    RngImpl(RngImpl&&) = delete;
    RngImpl& operator=(RngImpl&&) = delete;

    ara::crypto::CryptoErrc Init() override;
    ara::crypto::CryptoErrc IsGlobalInitialized() override;
    ara::crypto::CryptoErrc
    Generate(std::uint8_t* out,
             size_t outSize,
             std::uint64_t iAlgId = ara::crypto::CtxAlgId::RNG_GLOBAL) override;
    ara::crypto::CryptoErrc Free() override;
    /* WolfCrypt Gets the seed (from OS) and key cipher for rng
     * Didn't find a way to seed, or reseed manually */
    ara::crypto::CryptoErrc Seed(const std::uint8_t* in, const size_t inSize) override;
    ara::crypto::CryptoErrc Seed(const std::uint32_t iSeedGuid) override;
    ara::crypto::CryptoErrc SetKey(const std::uint32_t iKeyGuid) override;
    ara::crypto::CryptoErrc AddEntropy(const std::uint8_t* in, const size_t inSize) override;

    class DeleteRng
    {
        public:
        void operator()(WC_RNG* rng) const;
    };

    // access to mGlobalRng must be protected by mGlobalRngMutex
    static std::mutex mGlobalRngMutex;
    static std::unique_ptr<WC_RNG, DeleteRng> mGlobalRng;

private:
    std::unique_ptr<WC_RNG> mLocalRng{};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
