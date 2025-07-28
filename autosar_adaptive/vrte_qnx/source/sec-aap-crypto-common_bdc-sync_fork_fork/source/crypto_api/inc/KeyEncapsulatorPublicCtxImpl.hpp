/// @copyright 2019 DENSO CORPORATION. All rights reserved.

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
/// See parent KeyEncapsulatorPublicCtx
class KeyEncapsulatorPublicCtxImpl : public KeyEncapsulatorPublicCtx
{
public:
    /// Constructor.
    KeyEncapsulatorPublicCtxImpl(AlgId iAlgId,
                                 CryptoProvider* cryptoProvider,
                                 ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;
    /// See parent KeyEncapsulatorPublicCtx::GetExtensionService
    ExtensionService::Uptr GetExtensionService() const noexcept override;
    /// See parent KeyEncapsulatorPublicCtx::SetKey
    ara::core::Result<void> SetKey(const PublicKey& key) noexcept override;
    /// See parent KeyEncapsulatorPublicCtx::Reset
    ara::core::Result<void> Reset() noexcept override;
    /// See parent KeyEncapsulatorPublicCtx::GetKekEntropy
    std::size_t GetKekEntropy() const noexcept override;
    /// See parent KeyEncapsulatorPublicCtx::GetEncapsulatedSize
    std::size_t GetEncapsulatedSize() const noexcept override;
    /// See parent KeyEncapsulatorPublicCtx::AddKeyingData
    core::Result<void> AddKeyingData(const RestrictedUseObject& keyingData) noexcept override;
    /// See parent KeyEncapsulatorPublicCtx::Encapsulate
    core::Result<ara::core::Vector<ara::core::Byte>>
    Encapsulate(KeyDerivationFunctionCtx& kdf, CryptoAlgId kekAlgId) const noexcept override;
    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// size in bytes of the content to be encapsulated
    std::size_t m_KeyingDataByteSize{};

    /// length of the content to be encapsulated (SymmetricKey or SecretSeed object)
    std::size_t m_KeyLength{};

    /// verify if keying data was added to the context
    bool m_IsKeyingDataAvailable{};

    /// ExtensionServiceImpl
    ExtensionServiceImpl m_ExtensionService{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// KeyEncapsulatorPublicCtxHandler
    KeyEncapsulatorPublicCtxHandler m_handler{};

    /// ErrorHandlerKeyEncapsulatorPublicCtx
    ErrorHandlerKeyEncapsulatorPublicCtx m_errorHandler{kAlgIdUndefined, m_ExtensionService};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYENCAPSULATORPUBLICCTXIMPL_HPP_ */
