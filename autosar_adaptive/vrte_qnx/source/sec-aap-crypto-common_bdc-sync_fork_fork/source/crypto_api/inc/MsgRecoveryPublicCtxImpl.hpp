/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_MSGRECOVERYPUBLICCTXIMPL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_MSGRECOVERYPUBLICCTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerMsgRecoveryPublicCtx.hpp"
#include "ExtensionServiceImpl.hpp"
#include "MsgRecoveryPublicCtxHandler.hpp"
#include "msg_recovery_public_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent MsgRecoveryPublicCtx
class MsgRecoveryPublicCtxImpl : public MsgRecoveryPublicCtx
{
public:
    /// Constructor.
    MsgRecoveryPublicCtxImpl(AlgId iAlgId,
                             CryptoProvider* cryptoProvider,
                             ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent MsgRecoveryPublicCtx::GetExtensionService
    ExtensionService::Uptr GetExtensionService() const noexcept override;
    /// See parent MsgRecoveryPublicCtx::SetKey(const PublicKey& key)
    core::Result<void> SetKey(const PublicKey& key) noexcept override;
    /// See parent MsgRecoveryPublicCtx::Reset
    core::Result<void> Reset() noexcept override;
    /// See parent MsgRecoveryPublicCtx::GetMaxInputSize(bool suppressPadding = false)
    std::size_t GetMaxInputSize(bool suppressPadding = false) const noexcept override;
    /// See parent MsgRecoveryPublicCtx::GetMaxOutputSize(bool suppressPadding = false)
    std::size_t GetMaxOutputSize(bool suppressPadding = false) const noexcept override;
    /// See parent MsgRecoveryPublicCtx:: DecodeAndVerify(ReadOnlyMemRegion in)
    core::Result<core::Vector<core::Byte>>
    DecodeAndVerify(ReadOnlyMemRegion in) const noexcept override;

    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// identifier of the target crypto algorithm
    AlgId m_AlgId{};

    /// shared smart pointer to ExtensionServiceImpl
    ExtensionServiceImpl m_ExtensionService{};

    /// vendor specific binary Crypto Primitive ID
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// MsgRecoveryPublicCtxHandler
    MsgRecoveryPublicCtxHandler m_handler{};

    /// pointer to CryptoProvider
    CryptoProvider* m_Provider{};

    /// error handler for MsgRecoveryPublicCtx
    ErrorHandlerMsgRecoveryPublicCtx m_ErrorHandler{kAlgIdUndefined, m_ExtensionService};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_MSGRECOVERYPUBLICCTXIMPL_HPP_ */
