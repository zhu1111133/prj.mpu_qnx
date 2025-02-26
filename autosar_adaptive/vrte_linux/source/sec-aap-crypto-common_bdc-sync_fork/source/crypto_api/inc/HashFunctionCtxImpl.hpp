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
class HashFunctionCtxImpl : public HashFunctionCtx
{
public:
    HashFunctionCtxImpl(AlgId iAlgId,
                        CryptoProvider* cryptoProvider,
                        ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions

    /// @copydoc ara::crypto::cryp::CryptoContext::IsInitialized()
    /// @note This interface is currently only stubbed (not-implemented).
    ///
    bool IsInitialized() const noexcept override;

    DigestService::Uptr GetDigestService() const noexcept override;
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    core::Result<void> Start(ReadOnlyMemRegion iv) noexcept override;
    core::Result<void> Start() noexcept override;
    core::Result<void> Start(const SecretSeed& iv) noexcept override;
    core::Result<void> Update(const RestrictedUseObject& in) noexcept override;
    core::Result<void> Update(ReadOnlyMemRegion in) noexcept override;
    core::Result<void> Update(std::uint8_t in) noexcept override;
    core::Result<core::Vector<core::Byte>> Finish() noexcept override;
    core::Result<core::Vector<core::Byte>>
    GetDigest(std::size_t offset = 0U) const noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

    std::uint64_t GetConnectionID() const noexcept;

private:
    AlgId m_AlgId;

    std::shared_ptr<DigestServiceImpl> m_DigestService;
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId;
    std::shared_ptr<HashFunctionCtxHandler> m_handler;
    CryptoProvider* mProvider;
    std::unique_ptr<ErrorHandlerHashFunctionCtx> m_ErrorHandler{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_HASHFUNCTIONCTXIMPL_HPP_ */
