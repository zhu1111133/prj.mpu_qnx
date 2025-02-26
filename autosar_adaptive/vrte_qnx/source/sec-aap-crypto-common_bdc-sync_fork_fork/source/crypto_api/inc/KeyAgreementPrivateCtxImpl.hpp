/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYAGREEMENTPRIVATECTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYAGREEMENTPRIVATECTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerKeyAgreementPrivateCtx.hpp"
#include "ExtensionServiceImpl.hpp"
#include "KeyAgreementPrivateCtxHandler.hpp"
#include "key_agreement_private_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent KeyAgreementPrivateCtx
class KeyAgreementPrivateCtxImpl : public KeyAgreementPrivateCtx
{
public:
    /// Constructor
    KeyAgreementPrivateCtxImpl(AlgId iAlgId,
                               CryptoProvider* cryptoProvider,
                               ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent KeyAgreementPrivateCtx::GetExtensionService
    ExtensionService::Uptr GetExtensionService() const noexcept override;

    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent KeyAgreementPrivateCtx::AgreeSeed
    core::Result<SecretSeed::Uptrc>
    AgreeSeed(const PublicKey& otherSideKey,
              ara::core::Optional<AllowedUsageFlags> allowedUsage) const noexcept override;

    /// See parent KeyAgreementPrivateCtx::AgreeKey
    core::Result<SymmetricKey::Uptrc>
    AgreeKey(const PublicKey& otherSideKey,
             core::Optional<KeyDerivationFunctionCtx*> kdf,
             CryptoAlgId targetAlgId,
             AllowedUsageFlags allowedUsage,
             core::Optional<ReadOnlyMemRegion> salt,
             core::Optional<ReadOnlyMemRegion> ctxLabel) const noexcept override;

    /// See parent KeyAgreementPrivateCtx::SetKey
    core::Result<void> SetKey(const PrivateKey& key) noexcept override;

    /// See parent KeyAgreementPrivateCtx::Reset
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

    /// ExtensionServiceImpl
    ExtensionServiceImpl m_ExtensionService{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// KeyAgreementPrivateCtxHandler
    KeyAgreementPrivateCtxHandler m_handler{};

    /// ErrorHandlerKeyAgreementPrivateCtx
    ErrorHandlerKeyAgreementPrivateCtx m_ErrorHandler;

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYAGREEMENTPRIVATECTXIMPL_HPP_ */
