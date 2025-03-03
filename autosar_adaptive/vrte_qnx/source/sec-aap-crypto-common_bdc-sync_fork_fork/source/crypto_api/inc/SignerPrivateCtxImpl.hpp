/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SIGNERPRIVATECTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SIGNERPRIVATECTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerSignerPrivateCtx.hpp"
#include "SignatureServiceImpl.hpp"
#include "SignerPrivateCtxHandler.hpp"
#include "signer_private_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent SignerPrivateCtx
class SignerPrivateCtxImpl : public SignerPrivateCtx
{
public:
    /// Constructor
    SignerPrivateCtxImpl(AlgId iAlgId,
                         CryptoProvider* cryptoProvider,
                         ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent SignerPrivateCtx::GetSignatureService
    SignatureService::Uptr GetSignatureService() const noexcept override;
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent SignerPrivateCtx::SignPreHashed(const HashFunctionCtx& hash,ReadOnlyMemRegion
    /// context = ReadOnlyMemRegion())
    core::Result<Signature::Uptrc>
    SignPreHashed(const HashFunctionCtx& hash,
                  ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;
    /// See parent SignerPrivateCtx::(ReadOnlyMemRegion value,ReadOnlyMemRegion context =
    /// ReadOnlyMemRegion())
    core::Result<core::Vector<core::Byte>>
    Sign(ReadOnlyMemRegion value,
         ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;
    /// See parent SignerPrivateCtx::SignPreHashed(AlgId hashAlgId,ReadOnlyMemRegion
    /// hashValue,ReadOnlyMemRegion context = ReadOnlyMemRegion())
    core::Result<Signature::Uptrc>
    SignPreHashed(AlgId hashAlgId,
                  ReadOnlyMemRegion hashValue,
                  ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;
    /// See parent SignerPrivateCtx::SetKey(const PrivateKey& key)
    core::Result<void> SetKey(const PrivateKey& key) noexcept override;
    /// See parent SignerPrivateCtx::Reset
    core::Result<void> Reset() noexcept override;

    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// identifier of the target crypto algorithm
    AlgId m_AlgId{kAlgIdUndefined};

    /// the state attribute for the target key
    bool m_IsKeySet{false};

    /// crypto object identifier
    uint32_t mKeyHandleId{0U};

    /// SignatureServiceImpl
    SignatureServiceImpl m_SignatureService{kAlgIdUndefined};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// SignerPrivateCtxHandler
    SignerPrivateCtxHandler m_handler{};

    /// unique smart pointer to
    ErrorHandlerSignerPrivateCtx m_ErrorHandler{kAlgIdUndefined};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{nullptr};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SIGNERPRIVATECTXIMPL_HPP_ */
