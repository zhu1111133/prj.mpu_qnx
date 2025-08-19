/*
 * VerifierPublicCtxImpl.cpp
 *
 *  Created on: May 27, 2019
 *      Author: silvi
 */

#include "VerifierPublicCtxImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "VerifierPublicCtxHandler.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
VerifierPublicCtxImpl::VerifierPublicCtxImpl(AlgId iAlgId,
                                             CryptoProvider* cryptoProvider,
                                             ipc::Connection::Uptr&& conn) noexcept:
    VerifierPublicCtx(),
    m_AlgId(iAlgId),
    m_IsKeySet(false),
    m_SignatureService(std::make_unique<SignatureServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<VerifierPublicCtxHandler>((std::move(conn)))),
    m_ErrorHandler(std::make_unique<ErrorHandlerVerifierPublicCtx>(iAlgId)),
    m_Provider{cryptoProvider}
{
}

//----------Inherited member functions
bool VerifierPublicCtxImpl::IsInitialized() const noexcept
{
    return m_IsKeySet;
}

SignatureService::Uptr VerifierPublicCtxImpl::GetSignatureService() const noexcept
{
    SignatureService::Uptr aService{std::make_unique<SignatureServiceImpl>(*m_SignatureService)};
    return aService;
}

CryptoPrimitiveId::Uptr VerifierPublicCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

core::Result<bool> VerifierPublicCtxImpl::Verify(ReadOnlyMemRegion value,
                                                 ReadOnlyMemRegion signature,
                                                 ReadOnlyMemRegion context) const noexcept
{
    auto validation = m_ErrorHandler->ValidateVerify(m_IsKeySet, static_cast<const core::Optional<size_t>>(value.size()), signature.size());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }
    return m_handler->Verify(value, signature, context);
}

core::Result<bool> VerifierPublicCtxImpl::VerifyPrehashed(const HashFunctionCtx& hashFn,
                                                          const Signature& signature,
                                                          ReadOnlyMemRegion context) const noexcept
{
    auto validation =
        m_ErrorHandler->ValidateVerifyPreHashed(hashFn.GetDigestService()->IsFinished(),
                                                hashFn.GetCryptoPrimitiveId()->GetPrimitiveId());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    validation = m_ErrorHandler->ValidateVerify(m_IsKeySet,
                                                static_cast<const core::Optional<size_t>>(hashFn.GetDigestService()->GetDigestSize()),
                                                signature.GetPayloadSize());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    // clang-format off
    // RULECHECKER_comment(4, 2, check_polymorphic_downcast, "Required because the ID from GetConnectionID() can only be obtained through HashFunctionCtxImpl.", true)
    // clang-format on
    const auto hashFuncId = static_cast<const HashFunctionCtxImpl*>(&hashFn)->GetConnectionID();

    return m_handler->VerifyPreHashedWithHashCtxAndSigObj(hashFuncId,
                                                          signature.GetObjectId().mHandleId,
                                                          context);
}

core::Result<bool> VerifierPublicCtxImpl::VerifyPrehashed(CryptoAlgId hashAlgId,
                                                          ReadOnlyMemRegion hashValue,
                                                          const Signature& signature,
                                                          ReadOnlyMemRegion context) const noexcept
{
    auto validation = m_ErrorHandler->ValidateVerifyPreHashedValue(
        hashAlgId,
        signature.GetCryptoPrimitiveId()->GetPrimitiveId());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    validation =
        m_ErrorHandler->ValidateVerify(m_IsKeySet, static_cast<const core::Optional<size_t>>(hashValue.size()), signature.GetPayloadSize());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    const CryptoObject::COIdentifier signatureDependenceCoid = signature.HasDependence();

    CLOG_INFO("sig={%lu%lu.%lu},key={%lu%lu.%lu}",
              signatureDependenceCoid.mCouid.mGeneratorUid.mQwordMs,
              signatureDependenceCoid.mCouid.mGeneratorUid.mQwordLs,
              signatureDependenceCoid.mCouid.mVersionStamp,
              m_SignatureService->GetActualKeyCOUID().mGeneratorUid.mQwordMs,
              m_SignatureService->GetActualKeyCOUID().mGeneratorUid.mQwordLs,
              m_SignatureService->GetActualKeyCOUID().mVersionStamp);

    if (signatureDependenceCoid.mCouid != m_SignatureService->GetActualKeyCOUID())
    {
        CLOG_ERROR("kBadObjectReference: signature doesn't reference the public key of the ctx");
        return core::Result<bool>::FromError(CryptoErrc::kBadObjectReference);
    }

    return m_handler->VerifyPreHashedWithHashValAndSigObj(hashAlgId,
                                                          hashValue,
                                                          signature.GetObjectId().mHandleId,
                                                          context);
}

core::Result<bool> VerifierPublicCtxImpl::VerifyPrehashed(const HashFunctionCtx& hashFn,
                                                          ReadOnlyMemRegion signature,
                                                          ReadOnlyMemRegion context) const noexcept
{
    auto validation =
        m_ErrorHandler->ValidateVerifyPreHashed(hashFn.GetDigestService()->IsFinished(),
                                                hashFn.GetCryptoPrimitiveId()->GetPrimitiveId());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    validation = m_ErrorHandler->ValidateVerify(m_IsKeySet,
                                                static_cast<const core::Optional<size_t>>(hashFn.GetDigestService()->GetDigestSize()),
                                                signature.size());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    // clang-format off
    // RULECHECKER_comment(4, 2, check_polymorphic_downcast, "Required because the ID from GetConnectionID() can only be obtained through HashFunctionCtxImpl.", true)
    // clang-format on
    const auto hashFuncId = static_cast<const HashFunctionCtxImpl*>(&hashFn)->GetConnectionID();

    return m_handler->VerifyPreHashedWithHashCtxAndSigVal(hashFuncId, signature, context);
}

core::Result<void> VerifierPublicCtxImpl::SetKey(const PublicKey& key) noexcept
{
    auto validation = m_ErrorHandler->ValidateSetKey(key);
    if (!validation)
    {
        return core::Result<void>::FromError(validation.Error());
    }
    auto res = m_handler->setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId);
    if (!res)
    {
        return core::Result<void>::FromError(res.Error());
    }
    m_SignatureService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);
    m_IsKeySet = true;
    return {};
}

core::Result<void> VerifierPublicCtxImpl::Reset() noexcept
{
    return core::Result<void>::FromValue();
}

CryptoProvider& VerifierPublicCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
