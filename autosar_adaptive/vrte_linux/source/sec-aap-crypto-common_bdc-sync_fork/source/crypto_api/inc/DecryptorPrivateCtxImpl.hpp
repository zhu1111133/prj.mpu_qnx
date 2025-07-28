/*
 * DecryptorPrivateCtxImpl.hpp
 *
 *  Created on: Jun 13, 2019
 *      Author: silvi
 */

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_DECRYPTORPRIVATECTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_DECRYPTORPRIVATECTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "CryptoServiceImpl.hpp"
#include "EncryptorDecryptorCtxHandler.hpp"
#include "ErrorHandlerDecryptorPrivateCtx.hpp"
#include "decryptor_private_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class DecryptorPrivateCtxImpl : public DecryptorPrivateCtx
{
public:
    DecryptorPrivateCtxImpl(AlgId iAlgId,
                            CryptoProvider* cryptoProvider,
                            ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// @copydoc ara::crypto::cryp::CryptoContext::IsInitialized()
    bool IsInitialized() const noexcept override;

    /// @copydoc ara::crypto::cryp::CryptoContext::GetCryptoPrimitiveId()
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// @copydoc ara::crypto::cryp::DecryptorPrivateCtx::GetCryptoService()
    CryptoService::Uptr GetCryptoService() const noexcept override;

    /// @copydoc ara::crypto::cryp::DecryptorPrivateCtx::SetKey(const PrivateKey& key)
    ara::core::Result<void> SetKey(const PrivateKey& key) noexcept override;

    /// @copydoc ara::crypto::cryp::DecryptorPrivateCtx::Reset()
    ara::core::Result<void> Reset() noexcept override;

    // @copydoc ara::crypto::cryp::DecryptorPrivateCtx::ProcessBlock(ReadOnlyMemRegion in, bool
    // supressPadding = false)
    ara::core::Result<ara::core::Vector<core::Byte>>
    ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding = false) const noexcept override;

    /// @copydoc ara::crypto::cryp::CryptoContext::MyProvider()
    CryptoProvider& MyProvider() const noexcept override;

private:
    std::unique_ptr<CryptoServiceImpl> m_CryptoService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<EncryptorDecryptorCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerDecryptorPrivateCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_DECRYPTORPRIVATECTXIMPL_HPP_ */
