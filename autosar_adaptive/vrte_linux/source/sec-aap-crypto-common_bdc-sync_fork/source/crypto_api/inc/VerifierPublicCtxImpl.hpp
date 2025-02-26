/*
 * VerifierPublicCtxImpl.hpp
 *
 *  Created on: May 23, 2019
 *      Author: silvi
 */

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
class VerifierPublicCtxImpl : public VerifierPublicCtx
{
public:
    /// @brief Constructor
    VerifierPublicCtxImpl(AlgId iAlgId,
                          CryptoProvider* cryptoProvider,
                          ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;

    SignatureService::Uptr GetSignatureService() const noexcept override;
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    core::Result<bool>
    Verify(ReadOnlyMemRegion value,
           ReadOnlyMemRegion signature,
           ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;

    core::Result<bool>
    VerifyPrehashed(const HashFunctionCtx& hashFn,
                    const Signature& signature,
                    ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;

    core::Result<bool>
    VerifyPrehashed(CryptoAlgId hashAlgId,
                    ReadOnlyMemRegion hashValue,
                    const Signature& signature,
                    ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;

    core::Result<bool>
    VerifyPrehashed(const HashFunctionCtx& hashFn,
                    ReadOnlyMemRegion signature,
                    ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;

    core::Result<void> SetKey(const PublicKey& key) noexcept override;

    core::Result<void> Reset() noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    AlgId m_AlgId{};
    bool m_IsKeySet{};

    std::unique_ptr<SignatureServiceImpl> m_SignatureService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<VerifierPublicCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerVerifierPublicCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_VERIFIERPUBLICCTXIMPL_HPP_ */
