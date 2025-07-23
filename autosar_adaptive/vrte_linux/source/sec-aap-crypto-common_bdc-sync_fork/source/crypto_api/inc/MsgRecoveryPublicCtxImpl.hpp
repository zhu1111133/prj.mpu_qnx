/*
 * MsgRecoveryPublicCtxImpl.hpp
 *
 *  Created on: Nov 11, 2019
 *      Author: silvi
 */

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
class MsgRecoveryPublicCtxImpl : public MsgRecoveryPublicCtx
{
public:
    /// @brief Constructor.
    MsgRecoveryPublicCtxImpl(AlgId iAlgId,
                             CryptoProvider* cryptoProvider,
                             ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    bool IsInitialized() const noexcept override;

    ExtensionService::Uptr GetExtensionService() const noexcept override;
    core::Result<void> SetKey(const PublicKey& key) noexcept override;
    core::Result<void> Reset() noexcept override;
    std::size_t GetMaxInputSize(bool suppressPadding = false) const noexcept override;
    std::size_t GetMaxOutputSize(bool suppressPadding = false) const noexcept override;

    core::Result<core::Vector<core::Byte>>
    DecodeAndVerify(ReadOnlyMemRegion in) const noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    AlgId m_AlgId;

    ExtensionServiceImpl m_ExtensionService;
    CryptoPrimitiveIdImpl m_PrimitiveId;
    std::unique_ptr<MsgRecoveryPublicCtxHandler> m_handler;
    CryptoProvider* m_Provider;

    ErrorHandlerMsgRecoveryPublicCtx m_ErrorHandler;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_MSGRECOVERYPUBLICCTXIMPL_HPP_ */
