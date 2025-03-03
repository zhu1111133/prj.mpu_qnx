/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SYMMETRICKEYWRAPPERCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SYMMETRICKEYWRAPPERCTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerSymmetricKeyWrapperCtx.hpp"
#include "ExtensionServiceImpl.hpp"
#include "SymmetricKeyWrapperCtxHandler.hpp"
#include "symmetric_key_wrapper_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent SymmetricKeyWrapperCtx
class SymmetricKeyWrapperCtxImpl : public SymmetricKeyWrapperCtx
{
public:
    /// Constructor
    SymmetricKeyWrapperCtxImpl(AlgId iAlgId,
                               CryptoProvider* cryptoProvider,
                               ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent SymmetricKeyWrapperCtx::GetExtensionService
    ExtensionService::Uptr GetExtensionService() const noexcept override;
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// @copydoc ara::crypto::cryp::SymmetricKeyWrappperCtx::GetTargetGranularity()
    /// @note This is a stub implementation
    std::size_t GetTargetKeyGranularity() const noexcept override;

    /// @copydoc ara::crypto::cryp::SymmetricKeyWrappperCtx::GetMaxTargetKeyLength()
    /// @note This is a stub implementation
    std::size_t GetMaxTargetKeyLength() const noexcept override;

    /// See parent SymmetricKeyWrapperCtx::CalculateWrappedKeySize(std::size_t keyLength)
    std::size_t CalculateWrappedKeySize(std::size_t keyLength) const noexcept override;

    /// See parent SymmetricKeyWrapperCtx::WrapKeyMaterial(const RestrictedUseObject& key)
    core::Result<core::Vector<core::Byte>>
    WrapKeyMaterial(const RestrictedUseObject& key) const noexcept override;

    /// See parent SymmetricKeyWrapperCtx::UnwrapSeed(ReadOnlyMemRegion wrappedSeed, AlgId
    /// targetAlgId, SecretSeed::Usage allowedUsage)
    core::Result<SecretSeed::Uptrc>
    UnwrapSeed(ReadOnlyMemRegion wrappedSeed,
               AlgId targetAlgId,
               SecretSeed::Usage allowedUsage) const noexcept override;

    /// See parent SymmetricKeyWrapperCtx:: UnwrapKey(ReadOnlyMemRegion wrappedKey, AlgId algId,
    /// AllowedUsageFlags allowedUsage)
    core::Result<RestrictedUseObject::Uptrc>
    UnwrapKey(ReadOnlyMemRegion wrappedKey,
              AlgId algId,
              AllowedUsageFlags allowedUsage) const noexcept override;

    /// See parent SymmetricKeyWrapperCtx::SetKey(const SymmetricKey& key, CryptoTransform
    /// transform)
    core::Result<void> SetKey(const SymmetricKey& key, CryptoTransform transform) noexcept override;

    /// See parent SymmetricKeyWrapperCtx::Reset
    core::Result<void> Reset() noexcept override;

    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Get the connection ID
    std::uint64_t GetConnectionID() const noexcept;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// the "direction" indicator: deploy the key for direct transformation
    CryptoTransform m_DirectTransform{};

    /// ExtensionServiceImpl
    ExtensionServiceImpl m_ExtensionService{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// SymmetricKeyWrapperCtxHandler
    SymmetricKeyWrapperCtxHandler m_handler{};

    /// ErrorHandlerSymmetricKeyWrapperCtx
    ErrorHandlerSymmetricKeyWrapperCtx m_ErrorHandler{kAlgIdUndefined, m_ExtensionService};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SYMMETRICKEYWRAPPERCTXIMPL_HPP_ */
