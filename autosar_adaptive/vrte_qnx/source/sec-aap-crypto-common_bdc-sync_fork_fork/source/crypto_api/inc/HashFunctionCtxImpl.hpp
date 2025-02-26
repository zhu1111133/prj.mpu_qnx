/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_HASHFUNCTIONCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_HASHFUNCTIONCTXIMPL_HPP_

#include "hash_function_ctx.h"

#include "CryptoPrimitiveIdImpl.hpp"
#include "DigestServiceImpl.hpp"
#include "ErrorHandlerHashFunctionCtx.hpp"
#include "HashFunctionCtxHandler.hpp"
#include "util/AdaptiveCryptoUtils.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See the parent HashFunctionCtx
class HashFunctionCtxImpl : public HashFunctionCtx
{
public:
    /// Constructor
    HashFunctionCtxImpl(AlgId iAlgId,
                        CryptoProvider* cryptoProvider,
                        ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions

    /// @copydoc ara::crypto::cryp::CryptoContext::IsInitialized()
    /// @note This interface is currently only stubbed (not-implemented).
    ///
    bool IsInitialized() const noexcept override;

    /// See the parent HashFunctionCtx::GetDigestService
    DigestService::Uptr GetDigestService() const noexcept override;

    /// See the parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See the parent HashFunctionCtx::Start(ReadOnlyMemRegion iv)
    core::Result<void> Start(ReadOnlyMemRegion iv) noexcept override;

    /// See the parent HashFunctionCtx::Start()
    core::Result<void> Start() noexcept override;

    /// See the parent HashFunctionCtx::Start(const SecretSeed& iv)
    core::Result<void> Start(const SecretSeed& iv) noexcept override;

    /// See the parent HashFunctionCtx::Update(const RestrictedUseObject& in)
    core::Result<void> Update(const RestrictedUseObject& in) noexcept override;

    /// See the parent HashFunctionCtx::Update(ReadOnlyMemRegion in)
    core::Result<void> Update(ReadOnlyMemRegion in) noexcept override;

    /// See the parent HashFunctionCtx::Update(std::uint8_t in)
    core::Result<void> Update(std::uint8_t in) noexcept override;

    /// See the parent HashFunctionCtx::Finish
    core::Result<core::Vector<core::Byte>> Finish() noexcept override;

    /// See the parent HashFunctionCtx::Finish
    core::Result<std::size_t> Finish(ReadWriteMemRegion output) noexcept override;

    /// See the parent HashFunctionCtx::GetDigest(std::size_t offset = 0U)
    core::Result<core::Vector<core::Byte>>
    GetDigest(std::size_t offset = 0U) const noexcept override;

    /// See the parent HashFunctionCtx::GetDigest
    core::Result<std::size_t> GetDigest(ReadWriteMemRegion output,
                                        std::size_t offset = 0U) const noexcept override;

    /// See the parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Get the client connection ID
    std::uint64_t GetConnectionID() const noexcept;

    /// See the parent HashFunctionCtx::Hash
    ara::core::Result<std::size_t> Hash(ReadOnlyMemRegion dataIn,
                                        std::size_t truncationLength,
                                        ReadWriteMemRegion dataOut,
                                        core::Optional<ReadOnlyMemRegion> iv) noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// identifier of the target crypto algorithm
    AlgId m_AlgId{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// HashFunctionCtxHandler
    HashFunctionCtxHandler m_handler{nullptr};

    /// CryptoProvider
    CryptoProvider* mProvider{};

    /// DigestServiceImpl
    DigestServiceImpl m_DigestService{kAlgIdUndefined, m_handler};

    /// ErrorHandlerHashFunctionCtx
    ErrorHandlerHashFunctionCtx m_ErrorHandler{kAlgIdUndefined, m_DigestService};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_HASHFUNCTIONCTXIMPL_HPP_ */
