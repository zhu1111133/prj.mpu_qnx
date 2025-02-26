/*
 * DecryptorPrivateCtxImpl.cpp
 *
 *  Created on: Jun 13, 2019
 *      Author: silvi
 */

#include "DecryptorPrivateCtxImpl.hpp"
#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "EncryptorDecryptorCtxHandler.hpp"
#include "base_id_types.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
DecryptorPrivateCtxImpl::DecryptorPrivateCtxImpl(AlgId iAlgId,
                                                 CryptoProvider* cryptoProvider,
                                                 ipc::Connection::Uptr&& conn) noexcept:
    DecryptorPrivateCtx(),
    m_CryptoService(std::make_unique<CryptoServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<EncryptorDecryptorCtxHandler>((std::move(conn)))),
    m_ErrorHandler{std::make_unique<ErrorHandlerDecryptorPrivateCtx>(iAlgId, *m_CryptoService)},
    m_Provider{cryptoProvider}
{
    m_CryptoService->getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);
}

//----------Inherited member functions
bool DecryptorPrivateCtxImpl::IsInitialized() const noexcept
{
    return m_CryptoService->getServiceData().isKeyAvailable();
}

CryptoPrimitiveId::Uptr DecryptorPrivateCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

CryptoService::Uptr DecryptorPrivateCtxImpl::GetCryptoService() const noexcept
{
    CryptoService::Uptr aService{std::make_unique<CryptoServiceImpl>(*m_CryptoService)};
    return aService;
}

core::Result<void> DecryptorPrivateCtxImpl::SetKey(const PrivateKey& key) noexcept
{
    DEF_FUN_LOG

    auto err = m_ErrorHandler->ValidateSetKey(key.GetAllowedUsage(), kAllowDataDecryption);
    if (!err)
    {
        return err;
    }

    ipc::ReqID aReqID{ipc::ReqID::RsaDecryptSetPrivateKey};

    bool keyAvailable = false;
    bool keyCOId{};
    keyCOId = static_cast<bool>(key.GetObjectId().mHandleId);

    if (keyCOId)
    {
        auto setKeyRes = m_handler->setKey(aReqID, key.GetObjectId().mHandleId);
        keyAvailable = setKeyRes.HasValue();
        if (!keyAvailable)
        {
            LOG_ERROR("SetKey failed: ", setKeyRes.Error().Message());
            return setKeyRes;
        }
    }
    m_CryptoService->getServiceData().setKeyAvailable(keyAvailable);
    m_CryptoService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    LOG_INFO("DecryptorPrivateCtxImpl isKeyAvailable = ", keyAvailable);

    return core::Result<void>::FromValue();
}

core::Result<void> DecryptorPrivateCtxImpl::Reset() noexcept
{
    m_CryptoService->getServiceData().setKeyAvailable(false);
    return core::Result<void>::FromValue();
}

core::Result<core::Vector<core::Byte>>
DecryptorPrivateCtxImpl::ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding) const noexcept
{
    auto err = m_ErrorHandler->ValidateProcessBlock(IsInitialized(), suppressPadding, in.size());
    if (!err)
    {
        return err;
    }

    bool withPadding = false;

    if (m_PrimitiveId->GetPrimitiveId() == CtxAlgId::DEC_RSA_2048_PKCS1_v1_5)
    {
        withPadding = !suppressPadding;
    }

    return m_handler->encDec(ipc::ReqID::RsaDecryptor, in, withPadding);
}

CryptoProvider& DecryptorPrivateCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
