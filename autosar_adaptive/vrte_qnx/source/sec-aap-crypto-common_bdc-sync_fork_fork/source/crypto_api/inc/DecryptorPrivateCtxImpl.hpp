/// @copyright 2019 DENSO CORPORATION. All rights reserved.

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
/// See parent DecryptorPrivateCtx
class DecryptorPrivateCtxImpl : public DecryptorPrivateCtx
{
public:
    /// Constructor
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

    /// ErrorHandlerDecryptorPrivateCtx
    ErrorHandlerDecryptorPrivateCtx m_ErrorHandler{kAlgIdUndefined, m_CryptoService};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_DECRYPTORPRIVATECTXIMPL_HPP_ */
