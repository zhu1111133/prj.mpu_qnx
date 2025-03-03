/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "SignerPrivateCtxImpl.hpp"

#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IpcConnectionHelper.hpp"
#include "ObjectAllocator.hpp"
#include "SignatureImpl.hpp"
#include "SignerPrivateCtxHandler.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

SignerPrivateCtxImpl::SignerPrivateCtxImpl(AlgId iAlgId,
                                           CryptoProvider* cryptoProvider,
                                           ipc::Connection::Uptr&& conn) noexcept:
    SignerPrivateCtx(),
    m_AlgId(iAlgId),
    m_SignatureService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId},
    m_Provider{cryptoProvider}
{
}

//----------Inherited member functions
bool SignerPrivateCtxImpl::IsInitialized() const noexcept
{
    return m_IsKeySet;
}

SignatureService::Uptr SignerPrivateCtxImpl::GetSignatureService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<SignatureServiceImpl>(m_AlgId);
    service->getServiceData().setActualKeyCOUID(m_SignatureService.GetActualKeyCOUID());

    return service;
}

CryptoPrimitiveId::Uptr SignerPrivateCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

core::Result<core::Vector<core::Byte>>
SignerPrivateCtxImpl::Sign(ReadOnlyMemRegion value, ReadOnlyMemRegion context) const noexcept
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation = m_ErrorHandler.ValidateSign(value.empty(), m_IsKeySet);
    if (!validation)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(validation.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.Sign(value);
    if (!status.HasValue())
    {
        return core::Result<core::Vector<core::Byte>>::FromError(status.Error());
    }
    return status;
}

core::Result<Signature::Uptrc>
SignerPrivateCtxImpl::SignPreHashed(const HashFunctionCtx& hash,
                                    ReadOnlyMemRegion context) const noexcept
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation = m_ErrorHandler.ValidateSignPrehashed(hash, m_IsKeySet);
    if (!validation)
    {
        return core::Result<Signature::Uptrc>::FromError(validation.Error());
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_polymorphic_downcast, "Required because the ID from GetConnectionID() can only be obtained through HashFunctionCtxImpl.", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto hashFuncId = static_cast<const HashFunctionCtxImpl*>(&hash)->GetConnectionID();

    std::size_t signatureSize{0U};

    CryptoObject::COIdentifier coid{};
    coid.mCOType = CryptoObjectType::kSignature;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.SignPreHashedWithHashCtx(hashFuncId, coid, signatureSize);
    if (!status.HasValue())
    {
        return core::Result<Signature::Uptrc>::FromError(status.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto hashAlgId = hash.GetCryptoPrimitiveId()->GetPrimitiveId();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<Signature::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto sig =
        std::make_unique<SignatureImpl>(m_AlgId, m_Provider, std::move(conn).Value(), hashAlgId);

    sig->setCryptoObjectId(coid);
    sig->setDependenceCoid(
        {CryptoObjectType::kPrivateKey, m_SignatureService.GetActualKeyCOUID(), mKeyHandleId});
    sig->setActualKeySize(signatureSize);
    sig->setHashAlg(hashAlgId);

    return core::Result<Signature::Uptrc>::FromValue(std::move(sig));
}

ara::core::Result<Signature::Uptrc>
SignerPrivateCtxImpl::SignPreHashed(AlgId hashAlgId,
                                    ReadOnlyMemRegion hashValue,
                                    ReadOnlyMemRegion context) const noexcept
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation =
        m_ErrorHandler.ValidateSignPrehashedValue(hashAlgId, hashValue.size(), m_IsKeySet);
    if (!validation)
    {
        return core::Result<Signature::Uptrc>::FromError(validation.Error());
    }

    CryptoObject::COIdentifier coid{};
    coid.mCOType = CryptoObjectType::kSignature;

    std::size_t signatureSize{0U};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.SignPreHashedWithHashValue(hashValue, coid, signatureSize);
    if (!status.HasValue())
    {
        return core::Result<Signature::Uptrc>::FromError(status.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<Signature::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto sig =
        std::make_unique<SignatureImpl>(m_AlgId, m_Provider, std::move(conn).Value(), hashAlgId);

    sig->setCryptoObjectId(coid);
    sig->setDependenceCoid(
        {CryptoObjectType::kPrivateKey, m_SignatureService.GetActualKeyCOUID(), mKeyHandleId});
    sig->setActualKeySize(signatureSize);
    sig->setHashAlg(hashAlgId);

    return core::Result<Signature::Uptrc>::FromValue(std::move(sig));
}

core::Result<void> SignerPrivateCtxImpl::SetKey(const PrivateKey& key) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto validation = m_ErrorHandler.ValidateSetKey(key.GetAllowedUsage(),
                                                    key.GetCryptoPrimitiveId()->GetPrimitiveId());
    if (!validation)
    {
        return core::Result<void>::FromError(validation.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setKeyRes = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
        return setKeyRes;
    }
    m_IsKeySet = true;
    mKeyHandleId = key.GetObjectId().mHandleId;
    m_SignatureService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);
    return {};
}

core::Result<void> SignerPrivateCtxImpl::Reset() noexcept
{
    m_AlgId = kAlgIdUndefined;
    m_IsKeySet = false;
    mKeyHandleId = 0U;
    return {};
}

CryptoProvider& SignerPrivateCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* SignerPrivateCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void SignerPrivateCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
