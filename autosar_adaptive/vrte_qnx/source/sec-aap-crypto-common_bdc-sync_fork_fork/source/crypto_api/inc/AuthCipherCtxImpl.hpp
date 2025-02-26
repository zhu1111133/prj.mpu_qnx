/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_AUTHCIPHERCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_AUTHCIPHERCTXIMPL_HPP_

#include "AuthCipherCtxHandler.hpp"
#include "BlockServiceImpl.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "DigestServiceImpl.hpp"
#include "ErrorHandlerAuthCipher.hpp"
#include "auth_cipher_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent AuthCipherCtx interface
class AuthCipherCtxImpl : public AuthCipherCtx
{
public:
    /// Constructor.
    AuthCipherCtxImpl(AlgId iAlgId,
                      CryptoProvider* cryptoProvider,
                      ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    DigestService::Uptr GetDigestService() const noexcept override;

    /// See parent AuthCipherCtx::GetMaxAssociatedDataSize()
    std::uint64_t GetMaxAssociatedDataSize() const noexcept override;

    /// See parent AuthCipherCtx::GetTransformation()
    core::Result<CryptoTransform> GetTransformation() const noexcept override;

    /// See parent AuthCipherCtx::SetKey()
    core::Result<void>
    SetKey(const SymmetricKey& key,
           CryptoTransform transform = CryptoTransform::kEncrypt) noexcept override;

    /// See parent BlockCipherCtx::Start()
    core::Result<void> Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion()) noexcept override;

    /// see parent AuthCipherCtx::Start()
    core::Result<void> Start(const SecretSeed& iv) noexcept override;

    /// See parent AuthCipherCtx::UpdateAssociatedData()
    core::Result<void> UpdateAssociatedData(const RestrictedUseObject& in) noexcept override;

    /// See parent AuthCipherCtx::UpdateAssociatedData()
    core::Result<void> UpdateAssociatedData(ReadOnlyMemRegion in) noexcept override;

    /// See parent AuthCipherCtx::UpdateAssociatedData()
    core::Result<void> UpdateAssociatedData(std::uint8_t in) noexcept override;

    /// See parent AuthCipherCtx::ProcessConfidentialData()
    core::Result<core::Vector<core::Byte>>
    ProcessConfidentialData(ReadOnlyMemRegion in,
                            core::Optional<ReadOnlyMemRegion> expectedTag) noexcept override;

    /// See parent AuthCipherCtx::GetTransformation()
    core::Result<void>
    ProcessConfidentialData(ReadWriteMemRegion inOut,
                            core::Optional<ReadOnlyMemRegion> expectedTag) noexcept override;

    /// See parent AuthCipherCtx::GetTransformation()
    core::Result<core::Vector<core::Byte>>
    GetDigest(std::size_t offset = 0U) const noexcept override;

    /// See parent AuthCipherCtx::Reset()
    core::Result<void> Reset() noexcept override;

    /// See parent AuthCipherCtx::Check()
    core::Result<bool> Check(const Signature& expected) const noexcept override;

    /// See parent CryptoContext::GetCryptoPrimitivId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent CryptoContext::IsInitialized()
    bool IsInitialized() const noexcept override;

    /// See parent CryptoContext::MyProvider()
    CryptoProvider& MyProvider() const noexcept override;

    /// See parent AuthCipherCtx::ProcessSingleShot()
    core::Result<std::size_t>
    ProcessSingleShot(ReadOnlyMemRegion dataIn,
                      ReadWriteMemRegion dataOut,
                      ReadWriteMemRegion macInOut,
                      ReadOnlyMemRegion associatedData,
                      core::Optional<ReadOnlyMemRegion> iv) noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// the "direction" indicator: deploy the key for direct transformation
    CryptoTransform m_DirectTransform{};

    /// identifier of the target crypto algorithm
    AlgId m_AlgId{};

    /// AuthCipherCtxHandler
    AuthCipherCtxHandler m_handler{};

    /// DigestServiceImpl
    DigestServiceImpl m_DigestService;

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};

    /// unique smart pointer to ErrorHandlerAuthCipher
    ErrorHandlerAuthCipher m_ErrorHandler;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_AUTHNCIPHERCTXIMPL_HPP_ */
