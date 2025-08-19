#include "AuthCipherCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"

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
    m_DirectTransform(CryptoTransform::kEncrypt),
    m_AlgId(iAlgId),
    m_DigestService(std::make_shared<DigestServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_shared<AuthCipherCtxHandler>(std::move(conn))),
    m_Provider{cryptoProvider},
    m_ErrorHandler{std::make_unique<ErrorHandlerAuthCipher>(iAlgId, m_DigestService)}
{
    m_DigestService->SetHandler(m_handler);
}

DigestService::Uptr AuthCipherCtxImpl::GetDigestService() const noexcept
{
    return DigestService::Uptr{std::make_unique<DigestServiceImpl>(*m_DigestService)};
}

// Needs verification if this is the correct approach
std::uint64_t AuthCipherCtxImpl::GetMaxAssociatedDataSize() const noexcept
{
    std::size_t ret = 0U;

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
    auto err = m_ErrorHandler->ValidateGetTransformation();
    if (!err)
    {
        return core::Result<CryptoTransform>::FromError(err.Error());
    }
    return m_DirectTransform;
}

core::Result<void> AuthCipherCtxImpl::SetKey(const SymmetricKey& key,
                                             CryptoTransform transform) noexcept
{
    auto res = m_ErrorHandler->ValidateSetKey(key, transform);
    if (!res)
    {
        return res;
    }

    auto setKeyRes = m_handler->setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId, transform);
    if (!setKeyRes)
    {
        CLOG_ERROR("SetKey failed: %s", setKeyRes.Error().Message().data());
        return setKeyRes;
    }

    m_DirectTransform = transform;

    m_DigestService->getServiceData().setKeyAvailable(true);
    m_DigestService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<void> AuthCipherCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    auto err = m_ErrorHandler->ValidateStart(iv);
    if (!err)
    {
        return err;
    }

    auto res = m_handler->Start(iv);
    if (!res)
    {
        return res;
    }

    m_DigestService->getServiceData().setIvSize(iv.size());
    m_DigestService->getServiceData().setActualIvBitLength(iv.size());
    m_DigestService->getServiceData().setStarted(true);
    m_DigestService->getServiceData().setFinished(false);

    return {};
}

core::Result<void> AuthCipherCtxImpl::Start(const SecretSeed& iv) noexcept
{
    auto err = m_ErrorHandler->ValidateStartSecretSeed(iv);
    if (!err)
    {
        return err;
    }

    auto setSeedRes = m_handler->setSeed(ipc::ReqID::StartWithSeed, iv.GetObjectId().mHandleId);
    if (!setSeedRes)
    {
        CLOG_ERROR("SetSeed failed: %s", setSeedRes.Error().Message().data());
        return setSeedRes;
    }

    m_DigestService->getServiceData().setIvSize(iv.GetPayloadSize());
    // Use 8 for conversion from bit to byte instead of AES_KEYWRAP_BLOCK_SIZE, which is the
    // AES-KeyWrap block size of 8-Byte. Why? What if size of AES_KEYWRAP_BLOCK_SIZE is changed?
    m_DigestService->getServiceData().setActualIvBitLength(iv.GetPayloadSize() *
                                                           8U); // byte conversion to bit
    m_DigestService->getServiceData().setStarted(true);
    m_DigestService->getServiceData().setFinished(false);

    return core::Result<void>::FromValue();
}

core::Result<void> AuthCipherCtxImpl::UpdateAssociatedData(const RestrictedUseObject& in) noexcept
{
    auto err = m_ErrorHandler->ValidateUpdateAssociatedData();
    if (!err)
    {
        return err;
    }

    auto setKeyRes =
        m_handler->setKey(ipc::ReqID::UpdateWithRestrictedObj, in.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        CLOG_ERROR("SetKey failed: %s", setKeyRes.Error().Message().data());
        return setKeyRes;
    }

    return {};
}

core::Result<void> AuthCipherCtxImpl::UpdateAssociatedData(ReadOnlyMemRegion in) noexcept
{
    auto err = m_ErrorHandler->ValidateUpdateAssociatedData();
    if (!err)
    {
        return err;
    }

    auto res = m_handler->Update(in);
    if (!res)
    {
        m_DigestService->getServiceData().setUpdated(false);
        return res;
    }

    return {};
}

core::Result<void> AuthCipherCtxImpl::UpdateAssociatedData(std::uint8_t in) noexcept
{
    auto err = m_ErrorHandler->ValidateUpdateAssociatedData();
    if (!err)
    {
        return err;
    }
    auto res = m_handler->Update(in);
    if (!res)
    {
        m_DigestService->getServiceData().setUpdated(false);
        return res;
    }
    return {};
}

core::Result<core::Vector<core::Byte>>
AuthCipherCtxImpl::ProcessConfidentialData(ReadOnlyMemRegion in,
                                           core::Optional<ReadOnlyMemRegion> expectedTag) noexcept
{
    auto err = m_ErrorHandler->ValidateProcessConfidentialData();
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    if (m_DirectTransform == CryptoTransform::kEncrypt)
    {
        auto resEncrypt = m_handler->Encrypt(in);
        if (!resEncrypt)
        {
            return resEncrypt;
        }
        m_DigestService->getServiceData().setFinished(true);
        return resEncrypt;
    }

    err = m_ErrorHandler->ValidateExpectedTag(expectedTag);
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    auto resDecrypt = m_handler->Decrypt(in, *expectedTag);
    if (!resDecrypt)
    {
        return resDecrypt;
    }

    m_DigestService->getServiceData().setFinished(true);

    return resDecrypt;
}

core::Result<void>
AuthCipherCtxImpl::ProcessConfidentialData(ReadWriteMemRegion inOut,
                                           core::Optional<ReadOnlyMemRegion> expectedTag) noexcept
{
    auto err = m_ErrorHandler->ValidateProcessConfidentialDataVoid();
    if (!err)
    {
        return err;
    }

    if (m_DirectTransform == CryptoTransform::kEncrypt)
    {
        auto resEncrypt = m_handler->Encrypt(inOut);
        if (!resEncrypt)
        {
            return resEncrypt;
        }

        m_DigestService->getServiceData().setFinished(true);
        return resEncrypt;
    }

    err = m_ErrorHandler->ValidateExpectedTag(expectedTag);
    if (!err)
    {
        return err;
    }

    auto resDecrypt = m_handler->Decrypt(inOut, *expectedTag);
    if (!resDecrypt)
    {
        return resDecrypt;
    }

    m_DigestService->getServiceData().setFinished(true);

    return resDecrypt;
}

core::Result<core::Vector<core::Byte>>
AuthCipherCtxImpl::GetDigest(std::size_t offset) const noexcept
{
    static_cast<void>(offset); // static_cast added to avoid SCA warnings (unused_parameter)

    auto err = m_ErrorHandler->ValidateGetDigest();
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }
    return m_handler->GetDigest();
}

core::Result<void> AuthCipherCtxImpl::Reset() noexcept
{
    m_DigestService->getServiceData().setKeyAvailable(false);
    m_DigestService->getServiceData().setFinished(false);
    return {};
}

core::Result<bool> AuthCipherCtxImpl::Check(const Signature& expected) const noexcept
{
    auto err = m_ErrorHandler->ValidateCheck();
    if (!err)
    {
        return err;
    }

    auto rawSignature = expected.ExportPublicly();
    if (!rawSignature)
    {
        return core::Result<bool>::FromError(rawSignature.Error());
    }
    // clang-format off
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Required because the constructor of ReadOnlyMemRegion needs uint8_t* but rawSignature->data() is ara::core::Byte*", true)
    // clang-format on
    ReadOnlyMemRegion expectedMem(reinterpret_cast<const uint8_t*>(rawSignature->data()),
                                  rawSignature->size());

    return m_DigestService->Compare(expectedMem);
}

CryptoPrimitiveId::Uptr AuthCipherCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

bool AuthCipherCtxImpl::IsInitialized() const noexcept
{
    return m_DigestService->getServiceData().isKeyAvailable();
}

CryptoProvider& AuthCipherCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
