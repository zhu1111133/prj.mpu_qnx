/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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
/// see parent EncryptorPublicCtx interface
class EncryptorPublicCtxImpl : public EncryptorPublicCtx
{
public:
    /// Constructor.
    EncryptorPublicCtxImpl(AlgId iAlgId,
                           CryptoProvider* cryptoProvider,
                           ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent EncryptorPublicCtx::GetCryptoService()
    CryptoService::Uptr GetCryptoService() const noexcept override;

    /// See parent CryptoContext::GetCryptoPrimitiveId()
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent CryptoContext::IsInitialized()
    bool IsInitialized() const noexcept override;

    /// See parent EncryptorPublicCtx::SetKey()
    core::Result<void> SetKey(const PublicKey& key) noexcept override;

    /// See parent EncryptorPublicCtx::Reset()
    core::Result<void> Reset() noexcept override;

    /// See parent EncryptorPublicCtx::ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding =
    /// false)
    core::Result<core::Vector<core::Byte>>
    ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding = false) const noexcept override;

    /// See parent CryptoContext::MyProvider()
    CryptoProvider& MyProvider() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// CryptoServiceImpl
    CryptoServiceImpl m_CryptoService{kAlgIdUndefined};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// EncryptorDecryptorCtxHandler
    EncryptorDecryptorCtxHandler m_handler{};

    /// ErrorHandlerEncryptorPublicCtx
    ErrorHandlerEncryptorPublicCtx m_ErrorHandler{kAlgIdUndefined, m_CryptoService};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_ENCRYPTORPUBLICCTXIMPL_HPP_ */
