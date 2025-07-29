/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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

/// See parent RandomGeneratorCtx
class RandomGeneratorCtxImpl : public RandomGeneratorCtx
{
public:
    /// Constructor.
    RandomGeneratorCtxImpl(AlgId iAlgId,
                           CryptoProvider* cryptoProvider,
                           ipc::Connection::Uptr&& conn) noexcept;
    /// Destructor.
    ~RandomGeneratorCtxImpl() noexcept override;

    /// Copy-constructor for creating new object from an existing RandomGeneratorCtxImpl
    /// object.
    RandomGeneratorCtxImpl(const RandomGeneratorCtxImpl&) = delete;
    /// Copy-assign another RandomGeneratorCtxImpl to this instance.
    RandomGeneratorCtxImpl& operator=(const RandomGeneratorCtxImpl&) = delete;

    /// Move-constructor to move ownership of the resources from the source object to the
    /// object that is being constructed.
    RandomGeneratorCtxImpl(RandomGeneratorCtxImpl&&) = delete;
    /// Move-assign another RandomGeneratorCtxImpl to this instance.
    RandomGeneratorCtxImpl& operator=(RandomGeneratorCtxImpl&&) = delete;

    //----------Inherited member functions
    /// See parent CryptoContext::GetCryptoPrimitiveId
    bool IsInitialized() const noexcept override;

    /// See parent RandomGeneratorCtx::GetExtensionService
    ExtensionService::Uptr GetExtensionService() const noexcept override;
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /* WolfCrypt Gets the seed (from OS) and key cipher for rng
     * Didn't find a way to seed, or reseed manually */
    /// See parent RandomGeneratorCtx::Seed(ReadOnlyMemRegion seed)
    bool Seed(ReadOnlyMemRegion seed) noexcept override;
    /// See parent RandomGeneratorCtx::Seed(const SecretSeed& seed)
    bool Seed(const SecretSeed& seed) noexcept override;
    /// See parent RandomGeneratorCtx::SetKey(const SymmetricKey& key)
    bool SetKey(const SymmetricKey& key) noexcept override;

    /// @copydoc ara::crypto::cryp::RandomGeneratorCtx::AddEntropy(ReadOnlyMemRegion entropy)
    /// @note This interface is currently only stubbed (not-implemented).
    ///
    bool AddEntropy(ReadOnlyMemRegion entropy) noexcept override;

    /// See parent RandomGeneratorCtx::Generate(std::uint32_t count)
    core::Result<core::Vector<core::Byte>> Generate(std::uint32_t count) noexcept override;

    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// the state of the context: initialized or not
    bool m_IsInitialized;

    /// RandomGeneratorCtxHandler
    RandomGeneratorCtxHandler m_handler{nullptr};

    /// ExtensionServiceImpl
    ExtensionServiceImpl m_ExtensionService{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_REPO_CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_RANDOMGENERATORCTXIMPL_HPP_ \
        */
