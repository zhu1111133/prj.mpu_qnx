#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_AUTHCIPHERCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_AUTHCIPHERCTXIMPL_HPP_

#include "AuthCipherCtxHandler.hpp"
#include "BlockServiceImpl.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "DigestServiceImpl.hpp"
#include "auth_cipher_ctx.h"
#include "ErrorHandlerAuthCipher.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class AuthCipherCtxImpl : public AuthCipherCtx
{
public:
    /// @brief Constructor.
    AuthCipherCtxImpl(AlgId iAlgId,
                      CryptoProvider* cryptoProvider,
                      ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    DigestService::Uptr GetDigestService() const noexcept override;

    std::uint64_t GetMaxAssociatedDataSize() const noexcept override;

    core::Result<CryptoTransform> GetTransformation() const noexcept override;

    core::Result<void>
    SetKey(const SymmetricKey& key,
           CryptoTransform transform = CryptoTransform::kEncrypt) noexcept override;

    core::Result<void> Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion()) noexcept override;

    core::Result<void> Start(const SecretSeed& iv) noexcept override;

    core::Result<void> UpdateAssociatedData(const RestrictedUseObject& in) noexcept override;

    core::Result<void> UpdateAssociatedData(ReadOnlyMemRegion in) noexcept override;

    core::Result<void> UpdateAssociatedData(std::uint8_t in) noexcept override;

    core::Result<core::Vector<core::Byte>>
    ProcessConfidentialData(ReadOnlyMemRegion in,
                            core::Optional<ReadOnlyMemRegion> expectedTag) noexcept override;

    core::Result<void>
    ProcessConfidentialData(ReadWriteMemRegion inOut,
                            core::Optional<ReadOnlyMemRegion> expectedTag) noexcept override;

    core::Result<core::Vector<core::Byte>>
    GetDigest(std::size_t offset = 0U) const noexcept override;

    core::Result<void> Reset() noexcept override;

    core::Result<bool> Check(const Signature& expected) const noexcept override;

    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    bool IsInitialized() const noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    CryptoTransform m_DirectTransform{};
    AlgId m_AlgId{};

    std::shared_ptr<DigestServiceImpl> m_DigestService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::shared_ptr<AuthCipherCtxHandler> m_handler{};
    CryptoProvider* m_Provider{};
    std::unique_ptr<ErrorHandlerAuthCipher> m_ErrorHandler{};

};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_AUTHNCIPHERCTXIMPL_HPP_ */
