/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "AuthCipherCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
AuthCipherCtxImpl::AuthCipherCtxImpl(AlgId iAlgId,
                                     CryptoProvider* cryptoProvider,
                                     ipc::Connection::Uptr&& conn) noexcept:
    AuthCipherCtx(),
    m_DirectTransform{CryptoTransform::kEncrypt},
    m_AlgId{iAlgId},
    m_handler{std::move(conn)},
    m_DigestService{iAlgId, m_handler},
    m_PrimitiveId{iAlgId},
    m_Provider{cryptoProvider},
    m_ErrorHandler{iAlgId, m_DigestService}
{
}

DigestService::Uptr AuthCipherCtxImpl::GetDigestService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<DigestServiceImpl>(m_AlgId, m_handler);
    service->getServiceData().setKeyAvailable(m_DigestService.IsKeyAvailable());
    service->getServiceData().setActualKeyCOUID(m_DigestService.GetActualKeyCOUID());
    service->getServiceData().setAllowedFlags(m_DigestService.GetAllowedUsage());
    service->getServiceData().setIvSize(m_DigestService.GetIvSize());
    service->getServiceData().setActualIvBitLength(
        m_DigestService.getServiceData().getActualIvBitLength());
    service->getServiceData().setStarted(m_DigestService.IsStarted());
    service->getServiceData().setFinished(m_DigestService.IsFinished());
    service->getServiceData().setUpdated(m_DigestService.getServiceData().isUpdated());

    return service;
}

// Needs verification if this is the correct approach
std::uint64_t AuthCipherCtxImpl::GetMaxAssociatedDataSize() const noexcept
{
    std::size_t ret{0U};

    switch (m_AlgId)
    {
    case CtxAlgId::GCM_AES_128:
        ret = 16U;
        break;
    case CtxAlgId::GCM_AES_192:
        ret = 24U;
        break;
    case CtxAlgId::GCM_AES_256:
        ret = 32U;
        break;
    default:
        ret = 0U;
        break;
    }
    return ret;
}

core::Result<CryptoTransform> AuthCipherCtxImpl::GetTransformation() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateGetTransformation();
    if (!err)
    {
        return core::Result<CryptoTransform>::FromError(err.Error());
    }
    return m_DirectTransform;
}

core::Result<void> AuthCipherCtxImpl::SetKey(const SymmetricKey& key,
                                             CryptoTransform transform) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateSetKey(key, transform);
    if (!res)
    {
        return res;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setKeyRes = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId, transform);
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
        return setKeyRes;
    }

    m_DirectTransform = transform;

    m_DigestService.getServiceData().setKeyAvailable(true);
    m_DigestService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<void> AuthCipherCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateStart(iv);
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.Start(iv);
    if (!res)
    {
        return res;
    }

    m_DigestService.getServiceData().setIvSize(iv.size());
    m_DigestService.getServiceData().setActualIvBitLength(iv.size());
    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> AuthCipherCtxImpl::Start(const SecretSeed& iv) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateStartSecretSeed(iv);
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setSeedRes = m_handler.setSeed(ipc::ReqID::StartWithSeed, iv.GetObjectId().mHandleId);
    if (!setSeedRes)
    {
        LOG_ERROR << "SetSeed failed:" << setSeedRes.Error().Message();
        return setSeedRes;
    }

    m_DigestService.getServiceData().setIvSize(iv.GetPayloadSize());

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> False positive - The above if statement ensures that the expression "iv.GetPayloadSize() * 8U" will NOT lead to data loss - PWI #63944
    if((iv.GetPayloadSize() * 8U) < iv.GetPayloadSize())
    // clang-format on
    {
        return core::Result<void>::FromError(CryptoErrc::kAboveBoundary);
    }

    // byte conversion to bit
    m_DigestService.getServiceData().setActualIvBitLength(iv.GetPayloadSize() * 8U);
    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setFinished(false);

    return core::Result<void>::FromValue();
}

core::Result<void> AuthCipherCtxImpl::UpdateAssociatedData(const RestrictedUseObject& in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateUpdateAssociatedData();
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setKeyRes =
        m_handler.setKey(ipc::ReqID::UpdateWithRestrictedObj, in.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
        return setKeyRes;
    }

    return {};
}

core::Result<void> AuthCipherCtxImpl::UpdateAssociatedData(ReadOnlyMemRegion in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateUpdateAssociatedData();
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.Update(in);
    if (!res)
    {
        m_DigestService.getServiceData().setUpdated(false);
        return res;
    }

    return {};
}

core::Result<void> AuthCipherCtxImpl::UpdateAssociatedData(std::uint8_t in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateUpdateAssociatedData();
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.Update(in);
    if (!res)
    {
        m_DigestService.getServiceData().setUpdated(false);
        return res;
    }
    return {};
}

core::Result<core::Vector<core::Byte>>
AuthCipherCtxImpl::ProcessConfidentialData(ReadOnlyMemRegion in,
                                           core::Optional<ReadOnlyMemRegion> expectedTag) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateProcessConfidentialData();
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    if (m_DirectTransform == CryptoTransform::kEncrypt)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto resEncrypt = m_handler.Encrypt(in);
        if (!resEncrypt)
        {
            LOG_ERROR << "Encrypt failed:" << resEncrypt.Error().Message();
            return core::Result<core::Vector<core::Byte>>::FromError(resEncrypt.Error());
        }
        m_DigestService.getServiceData().setFinished(true);
        return resEncrypt;
    }

    err = m_ErrorHandler.ValidateExpectedTag(expectedTag);
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto resDecrypt = m_handler.Decrypt(in, *expectedTag);
    if (!resDecrypt)
    {
        LOG_ERROR << "Decrypt failed:" << resDecrypt.Error().Message();
        return core::Result<core::Vector<core::Byte>>::FromError(resDecrypt.Error());
    }

    m_DigestService.getServiceData().setFinished(true);

    return resDecrypt;
}

core::Result<void>
AuthCipherCtxImpl::ProcessConfidentialData(ReadWriteMemRegion inOut,
                                           core::Optional<ReadOnlyMemRegion> expectedTag) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateProcessConfidentialDataVoid();
    if (!err)
    {
        return err;
    }

    if (m_DirectTransform == CryptoTransform::kEncrypt)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto resEncrypt = m_handler.Encrypt(inOut);
        if (!resEncrypt)
        {
            LOG_ERROR << "Encrypt failed:" << resEncrypt.Error().Message();
            return core::Result<void>::FromError(resEncrypt.Error());
        }

        m_DigestService.getServiceData().setFinished(true);
        return resEncrypt;
    }

    err = m_ErrorHandler.ValidateExpectedTag(expectedTag);
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto resDecrypt = m_handler.Decrypt(inOut, *expectedTag);
    if (!resDecrypt)
    {
        LOG_ERROR << "Decrypt failed:" << resDecrypt.Error().Message();
        return core::Result<void>::FromError(resDecrypt.Error());
    }

    m_DigestService.getServiceData().setFinished(true);

    return resDecrypt;
}

core::Result<core::Vector<core::Byte>>
AuthCipherCtxImpl::GetDigest(std::size_t offset) const noexcept
{
    const auto err = m_ErrorHandler.ValidateGetDigest();
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    // [SWS_CRYPT_20316] If the offset is larger than the digest, an empty buffer shall be returned
    if (offset >= m_DigestService.GetDigestSize())
    {
        return {{}};
    }

    return m_handler.GetDigest(offset);
}

core::Result<void> AuthCipherCtxImpl::Reset() noexcept
{
    m_DigestService.getServiceData().setKeyAvailable(false);
    m_DigestService.getServiceData().setFinished(false);
    return {};
}

core::Result<bool> AuthCipherCtxImpl::Check(const Signature& expected) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateCheck();
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rawSignature = expected.ExportPublicly();
    if (!rawSignature)
    {
        return core::Result<bool>::FromError(rawSignature.Error());
    }
    // clang-format off
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Required because the constructor of ReadOnlyMemRegion needs uint8_t* but rawSignature->data() is ara::core::Byte*", true)
    // clang-format on
    ReadOnlyMemRegion expectedMem{reinterpret_cast<const uint8_t*>(rawSignature->data()),
                                  rawSignature->size()};

    return m_DigestService.Compare(expectedMem, 0U);
}

CryptoPrimitiveId::Uptr AuthCipherCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

bool AuthCipherCtxImpl::IsInitialized() const noexcept
{
    return m_DigestService.getServiceData().isKeyAvailable();
}

CryptoProvider& AuthCipherCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* AuthCipherCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void AuthCipherCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
core::Result<std::size_t>
AuthCipherCtxImpl::ProcessSingleShot(ReadOnlyMemRegion dataIn,
                                     ReadWriteMemRegion dataOut,
                                     ReadWriteMemRegion macInOut,
                                     ReadOnlyMemRegion associatedData,
                                     core::Optional<ReadOnlyMemRegion> iv) noexcept
{
    core::Result<size_t> outSize;
    ara::crypto::ReadOnlyMemRegion initIV{};
    if (iv.has_value())
    {
        initIV = *iv;
    }

    auto res = m_ErrorHandler.ValidateProcessSingleShot(dataIn, dataOut, macInOut, iv);
    if (!res)
    {
        return res;
    }

    auto err = m_ErrorHandler.ValidateStart(initIV);
    if (!err)
    {
        return core::Result<std::size_t>::FromError(err.Error());
    }

    if (m_DirectTransform == CryptoTransform::kDecrypt)
    {
        outSize = m_handler.ProcessSingleShotDec(dataIn, dataOut, associatedData, macInOut, initIV);
    }
    else
    {
        outSize = m_handler.ProcessSingleShotEnc(dataIn, dataOut, associatedData, macInOut, initIV);
    }

    m_DigestService.getServiceData().setFinished(true);
    return outSize;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
