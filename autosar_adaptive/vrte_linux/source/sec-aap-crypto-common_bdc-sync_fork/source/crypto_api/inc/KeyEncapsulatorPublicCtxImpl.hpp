/*
 * KeyEncapsulatorPublicCtxImpl.hpp
 *
 *  Created on: Aug 21, 2019
 *      Author: silvi
 */

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYENCAPSULATORPUBLICCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYENCAPSULATORPUBLICCTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerKeyEncapsulatorPublicCtx.hpp"
#include "ExtensionServiceImpl.hpp"
#include "KeyEncapsulatorPublicCtxHandler.hpp"
#include "key_encapsulator_public_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class KeyEncapsulatorPublicCtxImpl : public KeyEncapsulatorPublicCtx
{
public:
    /// @brief Constructor.
    KeyEncapsulatorPublicCtxImpl(AlgId iAlgId,
                                 CryptoProvider* cryptoProvider,
                                 ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    bool IsInitialized() const noexcept override;
    ExtensionService::Uptr GetExtensionService() const noexcept override;
    ara::core::Result<void> SetKey(const PublicKey& key) noexcept override;
    ara::core::Result<void> Reset() noexcept override;
    std::size_t GetKekEntropy() const noexcept override;
    std::size_t GetEncapsulatedSize() const noexcept override;
    core::Result<void> AddKeyingData(const RestrictedUseObject& keyingData) noexcept override;
    core::Result<ara::core::Vector<ara::core::Byte>>
    Encapsulate(KeyDerivationFunctionCtx& kdf, CryptoAlgId kekAlgId) const noexcept override;
    CryptoProvider& MyProvider() const noexcept override;

private:
    std::size_t m_KeyingDataByteSize{};
    std::size_t m_KeyLength{};
    bool m_IsKeyingDataAvailable{};

    std::unique_ptr<ExtensionServiceImpl> m_ExtensionService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<KeyEncapsulatorPublicCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerKeyEncapsulatorPublicCtx> m_errorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYENCAPSULATORPUBLICCTXIMPL_HPP_ */
