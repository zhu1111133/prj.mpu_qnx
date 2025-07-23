/*
 * KeyDecapsulatorPrivateCtx.hpp
 *
 *  Created on: Aug 21, 2019
 *      Author: silvi
 */

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYDECAPSULATORPRIVATECTX_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYDECAPSULATORPRIVATECTX_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerKeyDecapsulatorPrivateCtx.hpp"
#include "ExtensionServiceImpl.hpp"
#include "KeyDecapsulatorPrivateCtxHandler.hpp"
#include "key_decapsulator_private_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class KeyDecapsulatorPrivateCtxImpl : public KeyDecapsulatorPrivateCtx
{
public:
    /// @brief Constructor.
    KeyDecapsulatorPrivateCtxImpl(AlgId iAlgId,
                                  CryptoProvider* cryptoProvider,
                                  ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    bool IsInitialized() const noexcept override;

    ExtensionService::Uptr GetExtensionService() const noexcept override;

    core::Result<SecretSeed::Uptrc>
    DecapsulateSeed(ReadOnlyMemRegion input,
                    core::Optional<AllowedUsageFlags> allowedUsage) const noexcept override;

    core::Result<SymmetricKey::Uptrc>
    DecapsulateKey(ReadOnlyMemRegion input,
                   CryptoAlgId keyingDataAlgId,
                   KeyDerivationFunctionCtx& kdf,
                   CryptoAlgId kekAlgId,
                   core::Optional<AllowedUsageFlags> allowedUsage) const noexcept override;

    core::Result<void> SetKey(const PrivateKey& key) noexcept override;
    core::Result<void> Reset() noexcept override;
    std::size_t GetKekEntropy() const noexcept override;
    std::size_t GetEncapsulatedSize() const noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    AlgId m_AlgId{};

    std::unique_ptr<ExtensionServiceImpl> m_ExtensionService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<KeyDecapsulatorPrivateCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerKeyDecapsulatorPrivateCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYDECAPSULATORPRIVATECTX_HPP_ */
