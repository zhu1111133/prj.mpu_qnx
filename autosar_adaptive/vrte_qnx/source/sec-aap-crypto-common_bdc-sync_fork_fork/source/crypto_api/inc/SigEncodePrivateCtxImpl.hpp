/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_SIGENCODEPRIVATECTXIMPL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_SIGENCODEPRIVATECTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerSigEncodePrivateCtx.hpp"
#include "ExtensionServiceImpl.hpp"
#include "SigEncodePrivateCtxHandler.hpp"
#include "sig_encode_private_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent SigEncodePrivateCtx
class SigEncodePrivateCtxImpl : public SigEncodePrivateCtx
{
public:
    /// @brief Constructor.
    SigEncodePrivateCtxImpl(AlgId iAlgId,
                            CryptoProvider* cryptoProvider,
                            ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent SigEncodePrivateCtx::GetExtensionService
    ExtensionService::Uptr GetExtensionService() const noexcept override;
    /// See parent SigEncodePrivateCtx::SetKey(const PrivateKey& key)
    core::Result<void> SetKey(const PrivateKey& key) noexcept override;
    /// See parent SigEncodePrivateCtx::Reset
    core::Result<void> Reset() noexcept override;
    /// See parent SigEncodePrivateCtx::GetMaxInputSize(bool suppressPadding = false)
    std::size_t GetMaxInputSize(bool suppressPadding = false) const noexcept override;
    /// See parent SigEncodePrivateCtx::GetMaxOutputSize(bool suppressPadding = false)
    std::size_t GetMaxOutputSize(bool suppressPadding = false) const noexcept override;

    /// See parent SigEncodePrivateCtx::SignAndEncode(ReadOnlyMemRegion in)
    core::Result<core::Vector<core::Byte>>
    SignAndEncode(ReadOnlyMemRegion in) const noexcept override;

    /// See parent CryptoContext::MyProvider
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

    /// SigEncodePrivateCtxHandler
    SigEncodePrivateCtxHandler m_handler{};

    /// ErrorHandlerSigEncodePrivateCtx
    ErrorHandlerSigEncodePrivateCtx m_ErrorHandler{kAlgIdUndefined, m_ExtensionService};

    /// @brief pointer to CryptoProvider
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_SIGENCODEPRIVATECTXIMPL_HPP_ */
