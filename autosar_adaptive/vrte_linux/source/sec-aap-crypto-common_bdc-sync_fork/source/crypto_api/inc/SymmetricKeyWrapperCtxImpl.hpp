/*
 * SymmetricKeyWrapperCtxImpl.hpp
 *
 *  Created on: Jun 11, 2019
 *      Author: silvi
 */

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
class SymmetricKeyWrapperCtxImpl : public SymmetricKeyWrapperCtx
{
public:
    /// @brief Constructor
    SymmetricKeyWrapperCtxImpl(AlgId iAlgId,
                               CryptoProvider* cryptoProvider,
                               ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;

    ExtensionService::Uptr GetExtensionService() const noexcept override;
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// @copydoc ara::crypto::cryp::SymmetricKeyWrappperCtx::GetTargetGranularity()
    /// @note This is a stub implementation
    std::size_t GetTargetKeyGranularity() const noexcept override;

    /// @copydoc ara::crypto::cryp::SymmetricKeyWrappperCtx::GetMaxTargetKeyLength()
    /// @note This is a stub implementation
    std::size_t GetMaxTargetKeyLength() const noexcept override;

    std::size_t CalculateWrappedKeySize(std::size_t keyLength) const noexcept override;

    core::Result<core::Vector<core::Byte>>
    WrapKeyMaterial(const RestrictedUseObject& key) const noexcept override;

    core::Result<SecretSeed::Uptrc>
    UnwrapSeed(ReadOnlyMemRegion wrappedSeed,
               AlgId targetAlgId,
               SecretSeed::Usage allowedUsage) const noexcept override;

    core::Result<RestrictedUseObject::Uptrc>
    UnwrapKey(ReadOnlyMemRegion wrappedKey,
              AlgId algId,
              AllowedUsageFlags allowedUsage) const noexcept override;

    core::Result<void> SetKey(const SymmetricKey& key, CryptoTransform transform) noexcept override;

    core::Result<void> Reset() noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

    std::uint64_t GetConnectionID() const noexcept;

private:
    CryptoTransform m_DirectTransform{};

    std::unique_ptr<ExtensionServiceImpl> m_ExtensionService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<SymmetricKeyWrapperCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerSymmetricKeyWrapperCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SYMMETRICKEYWRAPPERCTXIMPL_HPP_ */
