/*
 * SigEncodePrivateCtxImpl.cpp
 *
 *  Created on: Nov 11, 2019
 *      Author: silvi
 */

#include "SigEncodePrivateCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
SigEncodePrivateCtxImpl::SigEncodePrivateCtxImpl(AlgId iAlgId,
                                                 CryptoProvider* cryptoProvider,
                                                 ipc::Connection::Uptr&& conn) noexcept:
    SigEncodePrivateCtx(),
    m_AlgId(iAlgId),
    m_ExtensionService(std::make_unique<ExtensionServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<SigEncodePrivateCtxHandler>((std::move(conn)))),
    m_ErrorHandler(
        std::make_unique<ErrorHandlerSigEncodePrivateCtx>(iAlgId, m_ExtensionService.get())),
    m_Provider{cryptoProvider}
{
    m_ExtensionService->getServiceData().setAllowedFlags(kAllowSignature);
}

CryptoPrimitiveId::Uptr SigEncodePrivateCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

bool SigEncodePrivateCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService->getServiceData().isKeyAvailable();
}

ExtensionService::Uptr SigEncodePrivateCtxImpl::GetExtensionService() const noexcept
{
    ExtensionService::Uptr aService{std::make_unique<ExtensionServiceImpl>(*m_ExtensionService)};
    return aService;
}

core::Result<void> SigEncodePrivateCtxImpl::SetKey(const PrivateKey& key) noexcept
{
    auto validation = m_ErrorHandler->ValidateSetKey(key);
    if (!validation)
    {
        return validation;
    }
    auto setKeyRes =
        m_handler->setKey(ipc::ReqID::SigEncodeSetPrivateKey, key.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        return setKeyRes;
    }
    m_ExtensionService->getServiceData().setKeyAvailable(true);
    m_ExtensionService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);
    return {};
}

core::Result<void> SigEncodePrivateCtxImpl::Reset() noexcept
{
    m_ExtensionService->getServiceData().setKeyAvailable(false);
    return core::Result<void>::FromValue();
}

std::size_t SigEncodePrivateCtxImpl::GetMaxInputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter)

    return api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16;
}

std::size_t SigEncodePrivateCtxImpl::GetMaxOutputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter)

    return api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16;
}

core::Result<core::Vector<core::Byte>>
SigEncodePrivateCtxImpl::SignAndEncode(ReadOnlyMemRegion in) const noexcept
{
    auto validation = m_ErrorHandler->ValidateSignAndEncode(in);
    if (!validation)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(validation.Error());
    }
    return m_handler->sigEncode(in);
}

CryptoProvider& SigEncodePrivateCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
