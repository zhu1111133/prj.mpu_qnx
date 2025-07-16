/*
 * MessageAuthnCodeCtxImpl.cpp
 *
 *  Created on: May 10, 2019
 *      Author: silvi
 */

#include "MessageAuthnCodeCtxImpl.hpp"

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "IpcConnectionHelper.hpp"
#include "MessageAuthnCodeCtxHandler.hpp"
#include "SecretSeedImpl.hpp"
#include "SignatureImpl.hpp"
#include "ara/core/result.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
MessageAuthnCodeCtxImpl::MessageAuthnCodeCtxImpl(AlgId iAlgId,
                                                 CryptoProvider* cryptoProvider,
                                                 ipc::Connection::Uptr&& conn) noexcept:
    MessageAuthnCodeCtx(),
    m_DirectTransform(CryptoTransform::kMacGenerate),
    m_DigestService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler(std::make_unique<MessageAuthnCodeCtxHandler>(std::move(conn))),
    m_Provider(cryptoProvider),
    m_ErrorHandler{iAlgId, m_DigestService}

{
    m_DigestService.getServiceData().setAllowedFlags(kAllowSignature);
    m_DigestService.SetHandler(m_handler);
}

//----------Inherited member functions
bool MessageAuthnCodeCtxImpl::IsInitialized() const noexcept
{
    return m_DigestService.IsKeyAvailable();
}

DigestService::Uptr MessageAuthnCodeCtxImpl::GetDigestService() const noexcept
{
    return DigestService::Uptr{std::make_unique<DigestServiceImpl>(m_DigestService)};
}

CryptoPrimitiveId::Uptr MessageAuthnCodeCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    return CryptoPrimitiveId::Uptr{std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId)};
}

core::Result<void> MessageAuthnCodeCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    auto errResult = m_ErrorHandler.ValidateStart(iv);
    if (!errResult)
    {
        return errResult;
    }

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_256))
    {
        auto res = m_handler->setIV(ipc::ReqID::GmacSetIV, iv);
        if (!res)
        {
            return res;
        }
    }

    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> MessageAuthnCodeCtxImpl::Start(const SecretSeed& iv) noexcept
{
    auto errResult = m_ErrorHandler.ValidateStart(iv);
    if (!errResult)
    {
        return errResult;
    }

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_256))
    {
        auto setSeedRes =
            m_handler->setSeed(ipc::ReqID::GmacSecretSeedSetIV, iv.GetObjectId().mHandleId);
        if (!setSeedRes.HasValue())
        {
            CLOG_ERROR("kRuntimeFault: backend interaction failed");
            return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
        }
    }

    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> MessageAuthnCodeCtxImpl::Update(const RestrictedUseObject& in) noexcept
{
    auto errResult = m_ErrorHandler.ValidateUpdate();
    if (!errResult)
    {
        return errResult;
    }

    ipc::ReqID aReq{ipc::ReqID::INVALID_REQ_ID};

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_256))
    {
        aReq = ipc::ReqID::GmacUpdateMaterial;
    }

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_256))
    {
        aReq = ipc::ReqID::CmacUpdateMaterial;
    }

    auto setKeyRes = m_handler->setKey(aReq, in.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        CLOG_ERROR("SetKey failed: %s", setKeyRes.Error().Message().data());
        return setKeyRes;
    }

    m_DigestService.getServiceData().setUpdated(true);
    m_DigestService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> MessageAuthnCodeCtxImpl::Update(ReadOnlyMemRegion in) noexcept
{
    auto errResult = m_ErrorHandler.ValidateUpdate();
    if (!errResult)
    {
        return errResult;
    }

    ipc::ReqID aReq{ipc::ReqID::INVALID_REQ_ID};

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_256))
    {
        aReq = ipc::ReqID::GmacUpdate;
    }

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_256))
    {
        aReq = ipc::ReqID::CmacUpdate;
    }

    auto status = m_handler->update(aReq, in);
    if (!status)
    {
        CLOG_ERROR("kRuntimeFault: backend interaction failed");
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    m_DigestService.getServiceData().setUpdated(true);
    m_DigestService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> MessageAuthnCodeCtxImpl::Update(std::uint8_t in) noexcept
{
    static_cast<void>(in); // static_cast added to avoid SCA warnings (unused_parameter)

    auto errResult = m_ErrorHandler.ValidateUpdate();
    if (!errResult)
    {
        return errResult;
    }

    // TODO Uncomment following setters when this function is implemented to process an Update
    //    m_DigestService.getServiceData().setUpdated(true);
    //    m_DigestService.getServiceData().setFinished(false);

    return core::Result<void>::FromError(CryptoErrc::kUnsupported);
}

core::Result<Signature::Uptrc> MessageAuthnCodeCtxImpl::Finish(bool makeSignatureObject) noexcept
{
    auto errResult = m_ErrorHandler.ValidateFinish();
    if (!errResult)
    {
        return errResult;
    }

    ipc::ReqID aReq{ipc::ReqID::INVALID_REQ_ID};
    bool isSignatureReq = false;

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_256))
    {
        isSignatureReq = true;
        aReq = ipc::ReqID::GmacGetSignature;
    }

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_256))
    {
        isSignatureReq = makeSignatureObject;

        if (makeSignatureObject)
        {
            aReq = ipc::ReqID::CmacFinishGetSignature;
        }

        else
        {
            aReq = ipc::ReqID::CmacFinish;
        }
    }

    std::size_t aSignSz{0U};
    std::uint32_t keyId{0U};
    ara::crypto::Guid generator;
    std::uint64_t version{0UL};

    auto status = m_handler->getSignature(aReq, keyId, aSignSz, generator, version);

    if (!status)
    {
        CLOG_ERROR("kRuntimeFault: backend interaction failed");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    m_DigestService.getServiceData().setStarted(false);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(true);

    if (!isSignatureReq)
    {
        return {{}};
    }

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler->ServiceProvider());
    if (!conn)
    {
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto pSignature = std::make_unique<SignatureImpl>(m_PrimitiveId.GetPrimitiveId(),
                                                      m_Provider,
                                                      std::move(conn));

    CryptoObjectUid couid;
    couid.mGeneratorUid = generator;
    couid.mVersionStamp = version;

    pSignature->setCryptoObjectId({CryptoObjectType::kSignature, couid, keyId});

    pSignature->setDependenceCoid(
        {CryptoObjectType::kSymmetricKey, m_DigestService.GetActualKeyCOUID(), mKeyHandleId});

    pSignature->setActualKeySize(aSignSz);

    return core::Result<Signature::Uptrc>::FromValue(std::move(pSignature));
}

core::Result<core::Vector<core::Byte>>
MessageAuthnCodeCtxImpl::GetDigest(std::size_t offset) const noexcept
{
    static_cast<void>(offset); // static_cast added to avoid SCA warnings (unused_parameter)

    auto errResult = m_ErrorHandler.ValidateGetDigest();
    if (!errResult)
    {
        return errResult;
    }

    ipc::ReqID aReq{ipc::ReqID::INVALID_REQ_ID};

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_256))
    {
        aReq = ipc::ReqID::GmacDigest;
    }

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_256))
    {
        aReq = ipc::ReqID::CmacDigest;
    }

    return m_handler->digest(aReq);
}

core::Result<void> MessageAuthnCodeCtxImpl::SetKey(const SymmetricKey& key,
                                                   CryptoTransform transform) noexcept
{
    auto errResult = m_ErrorHandler.ValidateSetKey(key, transform);
    if (!errResult)
    {
        return errResult;
    }

    m_DirectTransform = transform;

    ipc::ReqID aReq{ipc::ReqID::INVALID_REQ_ID};

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_256))
    {
        aReq = ipc::ReqID::GmacSetKey;
    }

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::CMAC_AES_256))
    {
        aReq = ipc::ReqID::CmacSetKey;
    }

    auto setKeyRes = m_handler->setKey(aReq, key.GetObjectId().mHandleId, transform);
    auto keyAvailable = setKeyRes.HasValue();
    if (!keyAvailable)
    {
        CLOG_ERROR("SetKey failed: %s", setKeyRes.Error().Message().data());
        return setKeyRes;
    }

    m_DigestService.getServiceData().setKeyAvailable(keyAvailable);
    m_DigestService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    mKeyHandleId = key.GetObjectId().mHandleId;

    return {};
}

core::Result<bool> MessageAuthnCodeCtxImpl::Check(const Signature& expected) const noexcept
{
    auto errResult = m_ErrorHandler.ValidateCheck(expected);
    if (!errResult)
    {
        return errResult;
    }

    return core::Result<bool>::FromError(CryptoErrc::kUnsupported);
}

core::Result<void> MessageAuthnCodeCtxImpl::Reset() noexcept
{
    m_DigestService.getServiceData().setKeyAvailable(false);
    m_DigestService.getServiceData().setStarted(false);
    m_DigestService.getServiceData().setFinished(false);
    m_DigestService.getServiceData().setAllowedFlags(kAllowSignature);
    mKeyHandleId = 0U;
    return {};
}

CryptoProvider& MessageAuthnCodeCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
