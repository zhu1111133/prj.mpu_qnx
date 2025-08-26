/*
 * MessageAuthnCodeCtx.hpp
 *
 *  Created on: May 10, 2019
 *      Author: silvi
 */

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_MESSAGEAUTHNCODECTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_MESSAGEAUTHNCODECTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "DigestServiceImpl.hpp"
#include "ErrorHandlerMessageAuthnCodeCtx.hpp"
#include "MessageAuthnCodeCtxHandler.hpp"
#include "message_authn_code_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class MessageAuthnCodeCtxImpl : public MessageAuthnCodeCtx
{
public:
    /// @brief Constructor.
    MessageAuthnCodeCtxImpl(AlgId iAlgId,
                            CryptoProvider* cryptoProvider,
                            ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;
    DigestService::Uptr GetDigestService() const noexcept override;
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    core::Result<void> Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion()) noexcept override;
    core::Result<void>
    Start(const SecretSeed& iv) noexcept override; // @suppress("Symbol is not resolved")
    core::Result<void> Update(const RestrictedUseObject& in) noexcept override;
    core::Result<void> Update(ReadOnlyMemRegion in) noexcept override;
    core::Result<void> Update(std::uint8_t in) noexcept override;
    core::Result<Signature::Uptrc> Finish(bool makeSignatureObject = false) noexcept override;
    core::Result<ara::core::Vector<ara::core::Byte>>
    GetDigest(std::size_t offset = 0U) const noexcept override;
    core::Result<void>
    SetKey(const SymmetricKey& key,
           CryptoTransform transform = CryptoTransform::kMacGenerate) noexcept override;
    ara::core::Result<bool> Check(const Signature& expected) const noexcept override;
    ara::core::Result<void> Reset() noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    CryptoTransform m_DirectTransform;
    uint32_t mKeyHandleId{0U};

    DigestServiceImpl m_DigestService;
    CryptoPrimitiveIdImpl m_PrimitiveId;
    std::shared_ptr<MessageAuthnCodeCtxHandler> m_handler;
    CryptoProvider* m_Provider;

    ErrorHandlerMessageAuthnCode m_ErrorHandler;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
