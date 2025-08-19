/*
 * SignerPrivateCtxImpl.hpp
 *
 *  Created on: May 23, 2019
 *      Author: silvi
 */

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
class SignerPrivateCtxImpl : public SignerPrivateCtx
{
public:
    /// @brief Constructor
    SignerPrivateCtxImpl(AlgId iAlgId,
                         CryptoProvider* cryptoProvider,
                         ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;

    SignatureService::Uptr GetSignatureService() const noexcept override;
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    core::Result<Signature::Uptrc>
    SignPreHashed(const HashFunctionCtx& hash,
                  ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;
    core::Result<core::Vector<core::Byte>>
    Sign(ReadOnlyMemRegion value,
         ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;
    core::Result<Signature::Uptrc>
    SignPreHashed(AlgId hashAlgId,
                  ReadOnlyMemRegion hashValue,
                  ReadOnlyMemRegion context = ReadOnlyMemRegion()) const noexcept override;
    core::Result<void> SetKey(const PrivateKey& key) noexcept override;
    core::Result<void> Reset() noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    AlgId m_AlgId{kAlgIdUndefined};
    bool m_IsKeySet{false};
    uint32_t mKeyHandleId{0U};

    std::unique_ptr<SignatureServiceImpl> m_SignatureService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<SignerPrivateCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerSignerPrivateCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{nullptr};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SIGNERPRIVATECTXIMPL_HPP_ */
