/*
 * KeyAgreementPrivateCtxImpl.hpp
 *
 *  Created on: Jun 21, 2019
 *      Author: silvi
 */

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
class KeyAgreementPrivateCtxImpl : public KeyAgreementPrivateCtx
{
public:
    /// @brief Constructor
    KeyAgreementPrivateCtxImpl(AlgId iAlgId,
                               CryptoProvider* cryptoProvider,
                               ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;

    ExtensionService::Uptr GetExtensionService() const noexcept override;

    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    core::Result<SecretSeed::Uptrc>
    AgreeSeed(const PublicKey& otherSideKey,
              ara::core::Optional<AllowedUsageFlags> allowedUsage) const noexcept override;

    core::Result<SymmetricKey::Uptrc>
    AgreeKey(const PublicKey& otherSideKey,
             core::Optional<KeyDerivationFunctionCtx*> kdf,
             CryptoAlgId targetAlgId,
             AllowedUsageFlags allowedUsage,
             core::Optional<ReadOnlyMemRegion> salt,
             core::Optional<ReadOnlyMemRegion> ctxLabel) const noexcept override;

    core::Result<void> SetKey(const PrivateKey& key) noexcept override;

    core::Result<void> Reset() noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    AlgId m_AlgId{};

    std::unique_ptr<ExtensionServiceImpl> m_ExtensionService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<KeyAgreementPrivateCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerKeyAgreementPrivateCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYAGREEMENTPRIVATECTXIMPL_HPP_ */
