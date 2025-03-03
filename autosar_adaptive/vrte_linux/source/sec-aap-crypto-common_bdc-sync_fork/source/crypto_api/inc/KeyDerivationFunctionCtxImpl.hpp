/*
 * KeyDerivationFunctionCtxImpl.hpp
 *
 *  Created on: Jun 10, 2019
 *      Author: silvi
 */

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
class KeyDerivationFunctionCtxImpl : public KeyDerivationFunctionCtx
{
public:
    KeyDerivationFunctionCtxImpl(AlgId iAlgId,
                                 CryptoProvider* cryptoProvider,
                                 ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;

    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    core::Result<void> AddSalt(ReadOnlyMemRegion salt) noexcept override;
    core::Result<void> AddSecretSalt(const SecretSeed& salt) noexcept override;

    std::uint32_t ConfigIterations(std::uint32_t iterations = 0U) noexcept override;

    core::Result<SymmetricKey::Uptrc> DeriveKey(bool isSession = true,
                                                bool isExportable = false) const noexcept override;

    core::Result<SecretSeed::Uptrc> DeriveSeed(bool isSession = true,
                                               bool isExportable = false) const noexcept override;

    ExtensionService::Uptr GetExtensionService() const noexcept override;

    std::size_t GetKeyIdSize() const noexcept override;
    AlgId GetTargetAlgId() const noexcept override;
    AllowedUsageFlags GetTargetAllowedUsage() const noexcept override;

    /// @copydoc ara::crypto::cryp::KeyDerivationFunctionCtx::GetTargetKeyBitLength()
    /// @note This is a stub implementation
    std::size_t GetTargetKeyBitLength() const noexcept override;

    core::Result<void> Init(ReadOnlyMemRegion targetKeyId,
                            AlgId targetAlgId = kAlgIdAny,
                            AllowedUsageFlags allowedUsage = kAllowKdfMaterialAnyUsage,
                            ReadOnlyMemRegion ctxLabel = ReadOnlyMemRegion()) noexcept override;

    core::Result<void> Reset() noexcept override;

    core::Result<void> SetSourceKeyMaterial(const RestrictedUseObject& sourceKM) noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

    std::uint64_t GetConnectionID() const noexcept;

private:
    /// @brief Common method that implements public Derive methods
    /// @param keyId key handle id
    /// @param generator generator id
    /// @param version key version stamp
    core::Result<void>
    derive(std::uint32_t& keyId, ara::crypto::Guid& generator, std::uint64_t& version) const;

    bool m_IsInitialized{};
    AlgId m_AlgId{};

    std::uint32_t m_Iterations{};
    std::size_t m_SaltSize{};
    bool m_IsSourceKeyMaterialSet{};
    ReadOnlyMemRegion m_targetKeyId{};
    AlgId m_targetAlgId{};
    AllowedUsageFlags m_allowedUsage{};
    ReadOnlyMemRegion m_ctxLabel{};

    AllowedUsageFlags m_sourceKMAllowedUsage{};

    std::unique_ptr<ExtensionServiceImpl> m_ExtensionService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<KeyDerivationFunctionCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerKeyDerivationFunctionCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_KEYDERIVATIONFUNCTIONCTXIMPL_HPP_ */
