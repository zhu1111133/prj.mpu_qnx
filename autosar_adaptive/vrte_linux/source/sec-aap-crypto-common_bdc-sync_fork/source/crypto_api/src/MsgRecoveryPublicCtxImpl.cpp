/*
 * MsgRecoveryPublicCtxImpl.cpp
 *
 *  Created on: Nov 11, 2019
 *      Author: silvi
 */

#include "MsgRecoveryPublicCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
MsgRecoveryPublicCtxImpl::MsgRecoveryPublicCtxImpl(AlgId iAlgId,
                                                   CryptoProvider* cryptoProvider,
                                                   ipc::Connection::Uptr&& conn) noexcept:
    MsgRecoveryPublicCtx(),
    m_AlgId(iAlgId),
    m_ExtensionService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler(std::make_unique<MsgRecoveryPublicCtxHandler>((std::move(conn)))),
    m_Provider{cryptoProvider},
    m_ErrorHandler{m_AlgId, m_ExtensionService}
{
    m_ExtensionService.getServiceData().setAllowedFlags(kAllowVerification);
}

//----------Inherited member functions
CryptoPrimitiveId::Uptr MsgRecoveryPublicCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId)};
    return aPrimitive;
}

bool MsgRecoveryPublicCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService.IsKeyAvailable();
}

ExtensionService::Uptr MsgRecoveryPublicCtxImpl::GetExtensionService() const noexcept
{
    ExtensionService::Uptr aService{std::make_unique<ExtensionServiceImpl>(m_ExtensionService)};
    return aService;
}

core::Result<void> MsgRecoveryPublicCtxImpl::SetKey(const PublicKey& key) noexcept
{
    DEF_FUN_LOG

    auto errResult = m_ErrorHandler.ValidateSetKey(key);
    if (!errResult)
    {
        return errResult;
    }

    auto setKeyRes =
        m_handler->setKey(ipc::ReqID::MsgRecoverySetPublicKey, key.GetObjectId().mHandleId);
    auto keyAvailable = setKeyRes.HasValue();
    if (!keyAvailable)
    {
        LOG_ERROR("SetKey failed: ", setKeyRes.Error().Message());
        return setKeyRes;
    }

    m_ExtensionService.getServiceData().setKeyAvailable(keyAvailable);
    m_ExtensionService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return core::Result<void>::FromValue();
}

core::Result<void> MsgRecoveryPublicCtxImpl::Reset() noexcept
{
    m_ExtensionService.getServiceData().setKeyAvailable(false);
    return core::Result<void>::FromValue();
}

std::size_t MsgRecoveryPublicCtxImpl::GetMaxInputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter)

    return api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16;
}

std::size_t MsgRecoveryPublicCtxImpl::GetMaxOutputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter)

    return api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16;
}

core::Result<core::Vector<core::Byte>>
MsgRecoveryPublicCtxImpl::DecodeAndVerify(ReadOnlyMemRegion in) const noexcept
{
    auto errResult = m_ErrorHandler.ValidateDecodeAndVerify(in.size());
    if (!errResult)
    {
        return errResult;
    }
    return m_handler->msgRecovery(in);
}

CryptoProvider& MsgRecoveryPublicCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
