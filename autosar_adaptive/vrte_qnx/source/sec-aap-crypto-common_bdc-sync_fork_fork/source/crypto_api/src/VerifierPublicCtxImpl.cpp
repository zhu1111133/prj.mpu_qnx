/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "VerifierPublicCtxImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "ObjectAllocator.hpp"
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
    m_SignatureService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId},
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<SignatureServiceImpl>(m_AlgId);
    service->getServiceData().setActualKeyCOUID(m_SignatureService.GetActualKeyCOUID());

    return service;
}

CryptoPrimitiveId::Uptr VerifierPublicCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

core::Result<bool> VerifierPublicCtxImpl::Verify(ReadOnlyMemRegion value,
                                                 ReadOnlyMemRegion signature,
                                                 ReadOnlyMemRegion context) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation =
        m_ErrorHandler.ValidateVerify(m_IsKeySet,
                                      static_cast<const core::Optional<size_t>>(value.size()),
                                      signature.size());

    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }
    return m_handler.Verify(value, signature, context);
}

core::Result<bool> VerifierPublicCtxImpl::VerifyPrehashed(const HashFunctionCtx& hashFn,
                                                          const Signature& signature,
                                                          ReadOnlyMemRegion context) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation =
        m_ErrorHandler.ValidateVerifyPreHashed(hashFn.GetDigestService()->IsFinished(),
                                               hashFn.GetCryptoPrimitiveId()->GetPrimitiveId());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    validation = m_ErrorHandler.ValidateVerify(
        m_IsKeySet,
        static_cast<const core::Optional<size_t>>(hashFn.GetDigestService()->GetDigestSize()),
        signature.GetPayloadSize());

    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    // clang-format off
    // RULECHECKER_comment(5, 2, check_polymorphic_downcast, "Required because the ID from GetConnectionID() can only be obtained through HashFunctionCtxImpl.", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto hashFuncId = static_cast<const HashFunctionCtxImpl*>(&hashFn)->GetConnectionID();

    return m_handler.VerifyPreHashedWithHashCtxAndSigObj(hashFuncId,
                                                         signature.GetObjectId().mHandleId,
                                                         context);
}

// RULECHECKER_comment(1, 4, check_max_parameters, "Inherited from autosar interface", true);
core::Result<bool> VerifierPublicCtxImpl::VerifyPrehashed(CryptoAlgId hashAlgId,
                                                          ReadOnlyMemRegion hashValue,
                                                          const Signature& signature,
                                                          ReadOnlyMemRegion context) const noexcept
{
    static_cast<void>(context);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation = m_ErrorHandler.ValidateVerifyPreHashedValue(
        hashAlgId,
        signature.GetCryptoPrimitiveId()->GetPrimitiveId());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    validation =
        m_ErrorHandler.ValidateVerify(m_IsKeySet,
                                      static_cast<const core::Optional<size_t>>(hashValue.size()),
                                      signature.GetPayloadSize());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    const CryptoObject::COIdentifier signatureDependenceCoid{signature.HasDependence()};

    LOG_DEBUG << "sig={" << signatureDependenceCoid.mCouid.mGeneratorUid.mQwordMs
              << signatureDependenceCoid.mCouid.mGeneratorUid.mQwordLs
              << signatureDependenceCoid.mCouid.mVersionStamp << "},"
              << " key={" << m_SignatureService.GetActualKeyCOUID().mGeneratorUid.mQwordMs
              << m_SignatureService.GetActualKeyCOUID().mGeneratorUid.mQwordLs
              << m_SignatureService.GetActualKeyCOUID().mVersionStamp << "}";

    if (signatureDependenceCoid.mCouid != m_SignatureService.GetActualKeyCOUID())
    {
        LOG_ERROR << "kBadObjectReference: signature doesn't reference the public key of the ctx";
        return core::Result<bool>::FromError(CryptoErrc::kBadObjectReference);
    }

    return m_handler.VerifyPreHashedWithHashValAndSigObj(hashAlgId,
                                                         hashValue,
                                                         signature.GetObjectId().mHandleId);
}

core::Result<bool> VerifierPublicCtxImpl::VerifyPrehashed(const HashFunctionCtx& hashFn,
                                                          ReadOnlyMemRegion signature,
                                                          ReadOnlyMemRegion context) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation =
        m_ErrorHandler.ValidateVerifyPreHashed(hashFn.GetDigestService()->IsFinished(),
                                               hashFn.GetCryptoPrimitiveId()->GetPrimitiveId());
    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    validation = m_ErrorHandler.ValidateVerify(
        m_IsKeySet,
        static_cast<const core::Optional<size_t>>(hashFn.GetDigestService()->GetDigestSize()),
        signature.size());

    if (!validation)
    {
        return core::Result<bool>::FromError(validation.Error());
    }

    // clang-format off
    // RULECHECKER_comment(5, 2, check_polymorphic_downcast, "Required because the ID from GetConnectionID() can only be obtained through HashFunctionCtxImpl.", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto hashFuncId = static_cast<const HashFunctionCtxImpl*>(&hashFn)->GetConnectionID();

    return m_handler.VerifyPreHashedWithHashCtxAndSigVal(hashFuncId, signature, context);
}

core::Result<void> VerifierPublicCtxImpl::SetKey(const PublicKey& key) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation = m_ErrorHandler.ValidateSetKey(key);
    if (!validation)
    {
        return core::Result<void>::FromError(validation.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId);
    if (!res)
    {
        return core::Result<void>::FromError(res.Error());
    }
    m_SignatureService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);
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

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* VerifierPublicCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void VerifierPublicCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
