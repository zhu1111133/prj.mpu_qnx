#ifndef CRYPTO_API_REPO_CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_RANDOMGENERATORCTXIMPL_HPP_
#define CRYPTO_API_REPO_CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_RANDOMGENERATORCTXIMPL_HPP_

#include "random_generator_ctx.h"

#include "CryptoPrimitiveIdImpl.hpp"
#include "ExtensionServiceImpl.hpp"
#include "RandomGeneratorCtxHandler.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class RandomGeneratorCtxImpl : public RandomGeneratorCtx
{
public:
    RandomGeneratorCtxImpl(AlgId iAlgId,
                           CryptoProvider* cryptoProvider,
                           ipc::Connection::Uptr&& conn) noexcept;
    ~RandomGeneratorCtxImpl() noexcept override;

    RandomGeneratorCtxImpl(const RandomGeneratorCtxImpl&) = delete;
    RandomGeneratorCtxImpl& operator=(const RandomGeneratorCtxImpl&) = delete;

    RandomGeneratorCtxImpl(RandomGeneratorCtxImpl&&) = delete;
    RandomGeneratorCtxImpl& operator=(RandomGeneratorCtxImpl&&) = delete;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;

    ExtensionService::Uptr GetExtensionService() const noexcept override;
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /* WolfCrypt Gets the seed (from OS) and key cipher for rng
     * Didn't find a way to seed, or reseed manually */
    bool Seed(ReadOnlyMemRegion seed) noexcept override;
    bool Seed(const SecretSeed& seed) noexcept override;
    bool SetKey(const SymmetricKey& key) noexcept override;

    /// @copydoc ara::crypto::cryp::RandomGeneratorCtx::AddEntropy(ReadOnlyMemRegion entropy)
    /// @note This interface is currently only stubbed (not-implemented).
    ///
    bool AddEntropy(ReadOnlyMemRegion entropy) noexcept override;

    core::Result<core::Vector<core::Byte>> Generate(std::uint32_t count) noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    bool m_IsInitialized;

    std::unique_ptr<RandomGeneratorCtxHandler> m_handler;
    std::unique_ptr<ExtensionServiceImpl> m_ExtensionService;
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId;
    CryptoProvider* m_Provider;
};
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_REPO_CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_RANDOMGENERATORCTXIMPL_HPP_ \
        */
