/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYDERIVATIONFUNCTIONCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYDERIVATIONFUNCTIONCTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerKeyDerivationFunctionCtx.hpp"
#include "ExtensionServiceImpl.hpp"
#include "KeyDerivationFunctionCtxHandler.hpp"
#include "key_derivation_function_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent KeyDerivationFunctionCtx
class KeyDerivationFunctionCtxImpl : public KeyDerivationFunctionCtx
{
public:
    /// Constructor
    KeyDerivationFunctionCtxImpl(AlgId iAlgId,
                                 CryptoProvider* cryptoProvider,
                                 ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent KeyDerivationFunctionCtx::AddSalt
    core::Result<void> AddSalt(ReadOnlyMemRegion salt) noexcept override;
    /// See parent KeyDerivationFunctionCtx::AddSecretSalt
    core::Result<void> AddSecretSalt(const SecretSeed& salt) noexcept override;

    /// See parent KeyDerivationFunctionCtx::ConfigIterations
    std::uint32_t ConfigIterations(std::uint32_t iterations = 0U) noexcept override;

    /// See parent KeyDerivationFunctionCtx::DeriveKey
    core::Result<SymmetricKey::Uptrc> DeriveKey(bool isSession = true,
                                                bool isExportable = false) const noexcept override;

    /// See parent KeyDerivationFunctionCtx::DeriveSeed
    core::Result<SecretSeed::Uptrc> DeriveSeed(bool isSession = true,
                                               bool isExportable = false) const noexcept override;

    /// See parent KeyDerivationFunctionCtx::GetExtensionService
    ExtensionService::Uptr GetExtensionService() const noexcept override;

    /// See parent KeyDerivationFunctionCtx::
    std::size_t GetKeyIdSize() const noexcept override;
    /// See parent KeyDerivationFunctionCtx::
    AlgId GetTargetAlgId() const noexcept override;
    /// See parent KeyDerivationFunctionCtx::
    AllowedUsageFlags GetTargetAllowedUsage() const noexcept override;

    /// @copydoc ara::crypto::cryp::KeyDerivationFunctionCtx::GetTargetKeyBitLength()
    /// @note This is a stub implementation
    std::size_t GetTargetKeyBitLength() const noexcept override;

    /// See parent KeyDerivationFunctionCtx::Init
    core::Result<void> Init(ReadOnlyMemRegion targetKeyId,
                            AlgId targetAlgId = kAlgIdAny,
                            AllowedUsageFlags allowedUsage = kAllowKdfMaterialAnyUsage,
                            ReadOnlyMemRegion ctxLabel = ReadOnlyMemRegion()) noexcept override;

    /// See parent KeyDerivationFunctionCtx::Reset
    core::Result<void> Reset() noexcept override;

    /// See parent KeyDerivationFunctionCtx::SetSourceKeyMaterial
    core::Result<void> SetSourceKeyMaterial(const RestrictedUseObject& sourceKM) noexcept override;

    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Get the connection ID
    std::uint64_t GetConnectionID() const noexcept;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// Common method that implements public Derive methods
    /// @param coid crypto object identifier
    /// @param isSession is this a session key
    /// @param isExportable is this key exportable
    core::Result<void>
    derive(CryptoObject::COIdentifier& coid, bool isSession, bool isExportable) const;

    /// verify if context was initialized
    bool m_IsInitialized{false};

    /// identifier of the target crypto algorithm
    AlgId m_AlgId{kAlgIdUndefined};

    /// variable that keeps the number of iterations
    std::uint32_t m_Iterations{};

    /// the size of the added salt
    std::size_t m_SaltSize{};

    /// verify if the key-material has been set to the key derivation algorithm context
    bool m_IsSourceKeyMaterialSet{false};

    /// ID of the target key
    ReadOnlyMemRegion m_targetKeyId{};

    /// identifier of the target algorithm (also defines a target key-length)
    AlgId m_targetAlgId{kAlgIdUndefined};

    /// the allowed usage scope of the target key
    AllowedUsageFlags m_allowedUsage{};

    /// an optional user supplied "context label" (its support depends from concrete algorithm)
    ReadOnlyMemRegion m_ctxLabel{};

    /// keeps information about allowed usage restrictions of the provided source key-material
    AllowedUsageFlags m_sourceKMAllowedUsage{};

    /// ExtensionServiceImpl
    ExtensionServiceImpl m_ExtensionService{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// ErrorHandlerKeyAgreementPrivateCtx
    KeyDerivationFunctionCtxHandler m_handler{};

    /// ErrorHandlerKeyDerivationFunctionCtx
    ErrorHandlerKeyDerivationFunctionCtx m_ErrorHandler{kAlgIdUndefined, kAllowKdfMaterialAnyUsage};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYDERIVATIONFUNCTIONCTXIMPL_HPP_ */
