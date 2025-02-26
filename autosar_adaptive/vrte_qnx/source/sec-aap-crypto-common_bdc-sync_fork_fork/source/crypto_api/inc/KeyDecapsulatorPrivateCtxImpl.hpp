/// @copyright 2019 DENSO CORPORATION. All rights reserved.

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
/// See parent KeyDecapsulatorPrivateCtx
class KeyDecapsulatorPrivateCtxImpl : public KeyDecapsulatorPrivateCtx
{
public:
    /// @brief Constructor.
    KeyDecapsulatorPrivateCtxImpl(AlgId iAlgId,
                                  CryptoProvider* cryptoProvider,
                                  ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent KeyDecapsulatorPrivateCtx::GetExtensionService
    ExtensionService::Uptr GetExtensionService() const noexcept override;

    /// See parent KeyDecapsulatorPrivateCtx::GetExtensionService
    core::Result<SecretSeed::Uptrc>
    DecapsulateSeed(ReadOnlyMemRegion input,
                    core::Optional<AllowedUsageFlags> allowedUsage) const noexcept override;

    /// See parent KeyDecapsulatorPrivateCtx::DecapsulateKey
    core::Result<SymmetricKey::Uptrc>
    DecapsulateKey(ReadOnlyMemRegion input,
                   CryptoAlgId keyingDataAlgId,
                   KeyDerivationFunctionCtx& kdf,
                   CryptoAlgId kekAlgId,
                   core::Optional<AllowedUsageFlags> allowedUsage) const noexcept override;

    /// See parent KeyDecapsulatorPrivateCtx::SetKey
    core::Result<void> SetKey(const PrivateKey& key) noexcept override;
    /// See parent KeyDecapsulatorPrivateCtx::Reset
    core::Result<void> Reset() noexcept override;
    /// See parent KeyDecapsulatorPrivateCtx::GetKekEntropy
    std::size_t GetKekEntropy() const noexcept override;
    /// See parent KeyDecapsulatorPrivateCtx::GetEncapsulatedSize
    std::size_t GetEncapsulatedSize() const noexcept override;
    /// See parent KeyDecapsulatorPrivateCtx::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// @brief identifier of the target crypto algorithm
    AlgId m_AlgId{};

    /// ExtensionServiceImpl
    ExtensionServiceImpl m_ExtensionService{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// KeyDecapsulatorPrivateCtxHandler
    KeyDecapsulatorPrivateCtxHandler m_handler{};

    /// ErrorHandlerKeyDecapsulatorPrivateCtx
    ErrorHandlerKeyDecapsulatorPrivateCtx m_ErrorHandler{kAlgIdUndefined, m_ExtensionService};

    /// @brief unique smart pointer to
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYDECAPSULATORPRIVATECTX_HPP_ */
