/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "MessageAuthnCodeCtxImpl.hpp"

#include "AlgId.hpp"
#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "IpcConnectionHelper.hpp"
#include "MessageAuthnCodeCtxHandler.hpp"
#include "ObjectAllocator.hpp"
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
    m_DigestService{iAlgId, m_handler},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_Provider(cryptoProvider),
    m_ErrorHandler{iAlgId, m_DigestService}

{
    m_DigestService.getServiceData().setAllowedFlags(kAllowSignature);
}

//----------Inherited member functions
bool MessageAuthnCodeCtxImpl::IsInitialized() const noexcept
{
    return m_DigestService.IsKeyAvailable();
}

DigestService::Uptr MessageAuthnCodeCtxImpl::GetDigestService() const noexcept
{
    auto service =
        std::make_unique<DigestServiceImpl>(m_DigestService.getServiceData().getAlgId(), m_handler);
    service->getServiceData().setAllowedFlags(m_DigestService.GetAllowedUsage());
    service->getServiceData().setStarted(m_DigestService.IsStarted());
    service->getServiceData().setUpdated(m_DigestService.getServiceData().isUpdated());
    service->getServiceData().setFinished(m_DigestService.IsFinished());
    service->getServiceData().setKeyAvailable(m_DigestService.IsKeyAvailable());
    service->getServiceData().setActualKeyCOUID(m_DigestService.GetActualKeyCOUID());

    return service;
}

CryptoPrimitiveId::Uptr MessageAuthnCodeCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    return CryptoPrimitiveId::Uptr{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
}

core::Result<void> MessageAuthnCodeCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    auto errResult = m_ErrorHandler.ValidateStart(iv);
    if (!errResult)
    {
        return errResult;
    }

    auto res = m_handler.setIV(ipc::ReqID::Start, iv);
    if (!res)
    {
        return res;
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
        auto setSeedRes = m_handler.setSeed(ipc::ReqID::StartWithSeed, iv.GetObjectId().mHandleId);
        if (!setSeedRes.HasValue())
        {
            LOG_ERROR << "kRuntimeFault: backend interaction failed";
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

    auto setKeyRes =
        m_handler.setKey(ipc::ReqID::UpdateWithRestrictedObj, in.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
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

    auto status = m_handler.update(ipc::ReqID::Update, in);
    if (!status)
    {
        LOG_ERROR << "kRuntimeFault: backend interaction failed";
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

    bool isSignatureReq{makeSignatureObject};

    ipc::ReqID reqId{ipc::ReqID::Finish};
    if (makeSignatureObject)
    {
        reqId = ipc::ReqID::FinishWithSignature;
    }

    if ((m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_128) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_192) ||
        (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::GMAC_AES_256))
    {
        isSignatureReq = true;
        reqId = ipc::ReqID::FinishWithSignature;
    }

    std::size_t signSz{0U};
    CryptoObject::COIdentifier coid{};

    auto status = m_handler.getSignature(reqId, signSz, coid);

    if (!status)
    {
        LOG_ERROR << "kRuntimeFault: backend interaction failed";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    m_DigestService.getServiceData().setStarted(false);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(true);

    if (!isSignatureReq)
    {
        return {{}};
    }

    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<Signature::Uptrc>::FromError(conn.Error());
    }

    auto pSignature = std::make_unique<SignatureImpl>(m_PrimitiveId.GetPrimitiveId(),
                                                      m_Provider,
                                                      std::move(conn).Value());
    if (!pSignature)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kBusyResource);
    }
    coid.mCOType = CryptoObjectType::kSignature;

    pSignature->setCryptoObjectId(coid);

    pSignature->setDependenceCoid(
        {CryptoObjectType::kSymmetricKey, m_DigestService.GetActualKeyCOUID(), mKeyHandleId});

    pSignature->setActualKeySize(signSz);

    return core::Result<Signature::Uptrc>::FromValue(std::move(pSignature));
}

core::Result<core::Vector<core::Byte>>
MessageAuthnCodeCtxImpl::GetDigest(std::size_t offset) const noexcept
{
    auto err = m_ErrorHandler.ValidateGetDigest();
    if (!err)
    {
        return err;
    }

    // [SWS_CRYPT_22116] If (full_digest_size <= offset) then return_size = 0 bytes
    if (offset >= m_DigestService.GetDigestSize())
    {
        return {{}};
    }

    return m_handler.digest(offset);
}

core::Result<void> MessageAuthnCodeCtxImpl::SetKey(const SymmetricKey& key,
                                                   CryptoTransform transform) noexcept
{
    auto errResult = m_ErrorHandler.ValidateSetKey(key, transform);
    if (!errResult)
    {
        return errResult;
    }

    auto setKeyRes = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId, transform);

    auto keyAvailable = setKeyRes.HasValue();
    if (!keyAvailable)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
        return setKeyRes;
    }

    m_DigestService.getServiceData().setKeyAvailable(keyAvailable);
    m_DigestService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);
    m_DigestService.getServiceData().SetTransform(transform);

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

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* MessageAuthnCodeCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void MessageAuthnCodeCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

// RULECHECKER_comment(1, 4, check_max_parameters, "AUTOSAR defined API, cannot change it", true)
core::Result<bool> MessageAuthnCodeCtxImpl::Verify(ReadOnlyMemRegion dataIn,
                                                   std::size_t truncationLength,
                                                   ReadOnlyMemRegion expectedMAC,
                                                   core::Optional<ReadOnlyMemRegion> iv) noexcept
{
    auto res = m_ErrorHandler.ValidateVerify(truncationLength, expectedMAC, iv);
    if (!res)
    {
        return res;
    }
    return m_handler.Verify(dataIn, truncationLength, expectedMAC, iv);
}

// RULECHECKER_comment(1, 5, check_max_parameters, "AUTOSAR defined API, cannot change it", true)
core::Result<std::size_t>
MessageAuthnCodeCtxImpl::Generate(ReadOnlyMemRegion dataIn,
                                  std::size_t truncationLength,
                                  ReadWriteMemRegion out,
                                  core::Optional<ReadOnlyMemRegion> iv) noexcept
{
    auto res = m_ErrorHandler.ValidateGenerate(truncationLength, out, iv);
    if (!res)
    {
        return res;
    }
    return m_handler.Generate(dataIn, truncationLength, out, iv);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
