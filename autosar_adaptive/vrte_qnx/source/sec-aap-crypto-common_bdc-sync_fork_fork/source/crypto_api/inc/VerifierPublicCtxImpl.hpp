/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_VERIFIERPUBLICCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_VERIFIERPUBLICCTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerVerifierPublicCtx.hpp"
#include "SignatureServiceImpl.hpp"
#include "VerifierPublicCtxHandler.hpp"
#include "verifier_public_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent VerifierPublicCtx
class VerifierPublicCtxImpl : public VerifierPublicCtx
{
public:
    /// Constructor
    VerifierPublicCtxImpl(AlgId iAlgId,
                          CryptoProvider* cryptoProvider,
                          ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::MyProvider
    bool IsInitialized() const noexcept override;

    /// See parent VerifierPublicCtx::GetSignatureService
    SignatureService::Uptr GetSignatureService() const noexcept override;
    /// See parent CryptoContext::MyProvider
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent VerifierPublicCtx::Verify(ReadOnlyMemRegion value, ReadOnlyMemRegion signature,
    /// ReadOnlyMemRegion context = ReadOnlyMemRegion())
    core::Result<bool>
    Verify(ReadOnlyMemRegion value,
           ReadOnlyMemRegion signature,
           ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;

    /// See parent VerifierPublicCtx:: VerifyPrehashed(const HashFunctionCtx& hashFn, const
    /// Signature& signature, ReadOnlyMemRegion context = ReadOnlyMemRegion())
    core::Result<bool>
    VerifyPrehashed(const HashFunctionCtx& hashFn,
                    const Signature& signature,
                    ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;

    /// See parent VerifierPublicCtx::VerifyPrehashed(CryptoAlgId hashAlgId, ReadOnlyMemRegion
    /// hashValue, const Signature& signature, ReadOnlyMemRegion context = ReadOnlyMemRegion())
    core::Result<bool>
    VerifyPrehashed(CryptoAlgId hashAlgId,
                    ReadOnlyMemRegion hashValue,
                    const Signature& signature,
                    ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;

    /// See parent VerifierPublicCtx::VerifyPrehashed(const HashFunctionCtx& hashFn,
    /// ReadOnlyMemRegion signature, ReadOnlyMemRegion context = ReadOnlyMemRegion())
    core::Result<bool>
    VerifyPrehashed(const HashFunctionCtx& hashFn,
                    ReadOnlyMemRegion signature,
                    ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;

    /// See parent VerifierPublicCtx::SetKey(const PublicKey& key)
    core::Result<void> SetKey(const PublicKey& key) noexcept override;

    /// See parent VerifierPublicCtx::Reset
    core::Result<void> Reset() noexcept override;
    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// identifier of the target crypto algorithm
    AlgId m_AlgId{};
    /// the state attribute for the target key
    bool m_IsKeySet{};

    /// SignatureServiceImpl
    SignatureServiceImpl m_SignatureService{kAlgIdUndefined};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// VerifierPublicCtxHandler
    VerifierPublicCtxHandler m_handler{};

    /// ErrorHandlerVerifierPublicCtx
    ErrorHandlerVerifierPublicCtx m_ErrorHandler{kAlgIdUndefined};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_VERIFIERPUBLICCTXIMPL_HPP_ */
