/*
 * EncryptorPublicCtxImpl.cpp
 *
 *  Created on: Jun 12, 2019
 *      Author: silvi
 */

#include "EncryptorPublicCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "EncryptorDecryptorCtxHandler.hpp"
#include "IpcCommonTypes.hpp"
#include "base_id_types.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
EncryptorPublicCtxImpl::EncryptorPublicCtxImpl(AlgId iAlgId,
                                               CryptoProvider* cryptoProvider,
                                               ipc::Connection::Uptr&& conn) noexcept:
    EncryptorPublicCtx(),
    m_CryptoService(std::make_unique<CryptoServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<EncryptorDecryptorCtxHandler>(std::move(conn))),
    m_ErrorHandler{std::make_unique<ErrorHandlerEncryptorPublicCtx>(iAlgId, *m_CryptoService)},
    m_Provider{cryptoProvider}
{
    m_CryptoService->getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);
}

//----------Inherited member functions
bool EncryptorPublicCtxImpl::IsInitialized() const noexcept
{
    return m_CryptoService->getServiceData().isKeyAvailable();
}

CryptoService::Uptr EncryptorPublicCtxImpl::GetCryptoService() const noexcept
{
    CryptoService::Uptr aService{std::make_unique<CryptoServiceImpl>(*m_CryptoService)};
    return aService;
}

CryptoPrimitiveId::Uptr EncryptorPublicCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

core::Result<void> EncryptorPublicCtxImpl::SetKey(const PublicKey& key) noexcept
{
    auto err = m_ErrorHandler->ValidateSetKey(kAllowDataEncryption, key.GetAllowedUsage());
    if (!err)
    {
        return err;
    }

    ipc::ReqID aReqID{ipc::ReqID::RsaEncryptSetPublicKey};

    auto setKeyRes = m_handler->setKey(aReqID, key.GetObjectId().mHandleId);
    auto isKeySet = setKeyRes.HasValue();
    if (!isKeySet)
    {
        CLOG_ERROR("SetKey failed: %s", setKeyRes.Error().Message().data());
        return setKeyRes;
    }

    m_CryptoService->getServiceData().setKeyAvailable(isKeySet);
    m_CryptoService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    CLOG_INFO("EncryptorPublicCtxImpl isKeyAvailable = %d", static_cast<int>(isKeySet));

    return {};
}

core::Result<void> EncryptorPublicCtxImpl::Reset() noexcept
{
    m_CryptoService->getServiceData().setKeyAvailable(false);
    return {};
}

core::Result<core::Vector<core::Byte>>
EncryptorPublicCtxImpl::ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding) const noexcept
{
    auto err = m_ErrorHandler->ValidateProcessBlock(IsInitialized(), suppressPadding, in.size());
    if (!err)
    {
        return err;
    }

    bool withPadding = false;

    switch (m_PrimitiveId->GetPrimitiveId())
    {
    case CtxAlgId::ENC_RSA_2048:
        withPadding = false;
        break;
    case CtxAlgId::ENC_RSA_2048_PKCS1_v1_5:
        withPadding = !suppressPadding;
        break;
    }
    return m_handler->encDec(ipc::ReqID::RsaEncryptor, in, withPadding);
}

CryptoProvider& EncryptorPublicCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
