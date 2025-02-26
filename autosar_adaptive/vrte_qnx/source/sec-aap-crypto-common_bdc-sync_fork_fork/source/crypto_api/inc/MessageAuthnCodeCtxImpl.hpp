/// @copyright 2019 DENSO CORPORATION. All rights reserved.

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
/// See parent MessageAuthnCodeCtx
class MessageAuthnCodeCtxImpl : public MessageAuthnCodeCtx
{
public:
    /// Constructor.
    MessageAuthnCodeCtxImpl(AlgId iAlgId,
                            CryptoProvider* cryptoProvider,
                            ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;
    /// See parent MessageAuthnCodeCtx::GetDigestService
    DigestService::Uptr GetDigestService() const noexcept override;
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent MessageAuthnCodeCtx::Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion())
    core::Result<void> Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion()) noexcept override;
    /// See parent MessageAuthnCodeCtx::Start(const SecretSeed& iv)
    core::Result<void>
    Start(const SecretSeed& iv) noexcept override; // @suppress("Symbol is not resolved")
    /// See parent MessageAuthnCodeCtx::Update(const RestrictedUseObject& in)
    core::Result<void> Update(const RestrictedUseObject& in) noexcept override;
    /// See parent MessageAuthnCodeCtx::Update(ReadOnlyMemRegion in)
    core::Result<void> Update(ReadOnlyMemRegion in) noexcept override;
    /// See parent MessageAuthnCodeCtx::Update(std::uint8_t in)
    core::Result<void> Update(std::uint8_t in) noexcept override;
    /// See parent MessageAuthnCodeCtx::Finish(bool makeSignatureObject = false)
    core::Result<Signature::Uptrc> Finish(bool makeSignatureObject = false) noexcept override;
    /// See parent MessageAuthnCodeCtx::GetDigest(std::size_t offset = 0U)
    core::Result<ara::core::Vector<ara::core::Byte>>
    GetDigest(std::size_t offset = 0U) const noexcept override;
    /// See parent MessageAuthnCodeCtx::SetKey(const SymmetricKey& key,CryptoTransform transform =
    /// CryptoTransform::kMacGenerate)
    core::Result<void>
    SetKey(const SymmetricKey& key,
           CryptoTransform transform = CryptoTransform::kMacGenerate) noexcept override;
    /// See parent MessageAuthnCodeCtx::Check(const Signature& expected)
    ara::core::Result<bool> Check(const Signature& expected) const noexcept override;
    /// See parent MessageAuthnCodeCtx::Reset
    ara::core::Result<void> Reset() noexcept override;

    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

    core::Result<bool> Verify(ReadOnlyMemRegion dataIn,
                              std::size_t truncationLength,
                              ReadOnlyMemRegion expectedMAC,
                              core::Optional<ReadOnlyMemRegion> iv) noexcept override;

    core::Result<std::size_t> Generate(ReadOnlyMemRegion dataIn,
                                       std::size_t truncationLength,
                                       ReadWriteMemRegion out,
                                       core::Optional<ReadOnlyMemRegion> iv) noexcept override;

private:
    /// the "direction" indicator: deploy the key for direct transformation
    CryptoTransform m_DirectTransform{};

    /// crypto object identifier
    uint32_t mKeyHandleId{0U};

    /// DigestServiceImpl
    DigestServiceImpl m_DigestService{kAlgIdUndefined, m_handler};

    /// vendor specific binary Crypto Primitive ID
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// shared smart pointer to MessageAuthnCodeCtxHandler
    MessageAuthnCodeCtxHandler m_handler{nullptr};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{nullptr};

    /// error handler for MessageAuthnCode
    ErrorHandlerMessageAuthnCode m_ErrorHandler{kAlgIdUndefined, m_DigestService};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
