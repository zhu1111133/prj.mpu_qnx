/*
 * EncryptorPublicCtxImpl.hpp
 *
 *  Created on: Jun 12, 2019
 *      Author: silvi
 */

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_ENCRYPTORPUBLICCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_ENCRYPTORPUBLICCTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "CryptoServiceImpl.hpp"
#include "EncryptorDecryptorCtxHandler.hpp"
#include "ErrorHandlerEncryptorPublicCtx.hpp"
#include "encryptor_public_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class EncryptorPublicCtxImpl : public EncryptorPublicCtx
{
public:
    EncryptorPublicCtxImpl(AlgId iAlgId,
                           CryptoProvider* cryptoProvider,
                           ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// @copydoc ara::crypto::cryp::CryptoContext::GetCryptoService()
    CryptoService::Uptr GetCryptoService() const noexcept override;

    /// @copydoc ara::crypto::cryp::CryptoContext::GetCryptoPrimitiveId()
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// @copydoc ara::crypto::cryp::CryptoContext::IsInitialized()
    bool IsInitialized() const noexcept override;

    /// @copydoc ara::crypto::cryp::EncryptorPublicCtx::SetKey(const PublicKey& key)
    core::Result<void> SetKey(const PublicKey& key) noexcept override;

    /// @copydoc ara::crypto::cryp::EncryptorPublicCtx::Reset()
    core::Result<void> Reset() noexcept override;

    /// @copydoc ara::crypto::cryp::EncryptorPublicCtx::ProcessBlock(ReadOnlyMemRegion in, bool
    /// suppressPadding = false)
    core::Result<core::Vector<core::Byte>>
    ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding = false) const noexcept override;

    /// @copydoc ara::crypto::cryp::CryptoContext::MyProvider()
    CryptoProvider& MyProvider() const noexcept override;

private:
    std::unique_ptr<CryptoServiceImpl> m_CryptoService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<EncryptorDecryptorCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerEncryptorPublicCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_ENCRYPTORPUBLICCTXIMPL_HPP_ */
