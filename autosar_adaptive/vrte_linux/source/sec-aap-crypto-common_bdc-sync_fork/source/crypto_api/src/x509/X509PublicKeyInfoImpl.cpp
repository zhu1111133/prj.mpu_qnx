#include "x509/X509PublicKeyInfoImpl.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "CryptoLog.hpp"
#include "importfmt_xaap/Encoder.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
/* RULECHECKER_comment(4, 3, check_expensive_to_copy_in_parameter,
"X509PublicKeyInfoImpl has to take ownership of the unique_ptrs created by the function \
SubjectPubKey in file CertificateImpl.cpp CertificateCreator::CreateCertificate. ", true) */
X509PublicKeyInfoImpl::X509PublicKeyInfoImpl(
    cryp::CryptoProvider::Uptr provider,
    std::unique_ptr<ara::crypto::x509::X509PublicKeyInfoImpl::PublicKeyInfoProps>
        publicKeyInfoProps,
    ara::crypto::ReadOnlyMemRegion rawKey):
    X509PublicKeyInfo{},
    mProvider{std::move(provider)},
    mRawKey{rawKey},
    mPublicKeyInfoProps{std::move(publicKeyInfoProps)},
    mKeyContainer{nullptr}

{
}

X509PublicKeyInfoImpl::~X509PublicKeyInfoImpl()
{
    CLOG_INFO("Destructor Called %s", "~X509PublicKeyInfoImpl");
}

core::Result<core::Vector<core::Byte>>
X509PublicKeyInfoImpl::ExportPublicly(ara::crypto::Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(formatId);
    return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrorDomain::Errc::kUnsupported);
}

cryp::CryptoPrimitiveId::Uptrc X509PublicKeyInfoImpl::GetAlgorithmId()
{
    CLOG_INFO("GetAlgorithmId:%lu", mPublicKeyInfoProps->keySlotContentProps.mAlgId);
    ara::crypto::cryp::CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<ara::crypto::cryp::CryptoPrimitiveIdImpl>(
            mPublicKeyInfoProps->signatureAlgId)};
    return aPrimitive;
}

std::size_t X509PublicKeyInfoImpl::GetRequiredHashSize() const noexcept
{
    CLOG_INFO("GetRequiredHashSize:%zu", mPublicKeyInfoProps->hashSize);
    return mPublicKeyInfoProps->hashSize;
}

CryptoAlgId X509PublicKeyInfoImpl::GetRequiredHashAlgId() const noexcept
{
    CLOG_INFO("GetRequiredHashAlgId:%lu", mPublicKeyInfoProps->hashAlgId);
    return mPublicKeyInfoProps->hashAlgId;
}

std::size_t X509PublicKeyInfoImpl::GetSignatureSize() const noexcept
{
    CLOG_INFO("GetSignatureSize:%zu", mPublicKeyInfoProps->signatureSize);
    return mPublicKeyInfoProps->signatureSize;
}

core::Result<cryp::PublicKey::Uptrc> X509PublicKeyInfoImpl::GetPublicKey() const noexcept
{
    if (!mKeyContainer)
    {
        auto encodedKeyRes = encodePublicKey();
        if (!encodedKeyRes.HasValue())
        {
            CLOG_ERROR("Cannot encodePublicKey");
            return ara::core::Result<cryp::PublicKey::Uptrc>::FromError(encodedKeyRes.Error());
        }

        ara::crypto::ReadOnlyMemRegion inData{encodedKeyRes.Value().data(),
                                              encodedKeyRes.Value().size()};

        auto containerRes = mProvider->AllocVolatileContainer(encodedKeyRes.Value().size());

        if (!containerRes.HasValue())
        {
            CLOG_ERROR("Cannot AllocVolatileContainer");
            return ara::core::Result<cryp::PublicKey::Uptrc>::FromError(containerRes.Error());
        }
        auto& ioi = containerRes.Value()->GetIOInterface();

        auto importRes =
            mProvider->ImportPublicObject(ioi, inData, ara::crypto::CryptoObjectType::kUndefined);

        if (!importRes.HasValue())
        {
            CLOG_ERROR("Cannot ImportPublicObject");
            return ara::core::Result<cryp::PublicKey::Uptrc>::FromError(importRes.Error());
        }

        mKeyContainer = std::move(containerRes).Value();
    }

    auto& ioi = mKeyContainer->GetIOInterface();
    auto publicKeyRes = mProvider->LoadPublicKey(ioi);

    return publicKeyRes;
}

bool X509PublicKeyInfoImpl::IsSameKey(const cryp::PublicKey& publicKey) const noexcept
{
    auto publicKeyRes = GetPublicKey();
    if (!publicKeyRes.HasValue())
    {
        CLOG_ERROR("Cannot GetPublicKey");
        // api does not foresee returning an error, just return false...
        return false;
    }

    auto algId = mProvider->ConvertToAlgId(static_cast<ara::core::StringView>("SHA-256"));
    auto hashCtxRes = mProvider->CreateHashFunctionCtx(algId);
    if (!hashCtxRes.HasValue())
    {
        CLOG_ERROR("Cannot CreateHashFunctionCtx");
        // api does not foresee returning an error, just return false...
        return false;
    }
    auto hashKey1Res = publicKey.HashPublicKey(*(hashCtxRes.Value()));
    if (!hashKey1Res.HasValue())
    {
        CLOG_ERROR("Cannot HashPublicKey 1");
        // api does not foresee returning an error, just return false...
        return false;
    }
    auto hashKey2Res = (*publicKeyRes.Value()).HashPublicKey(*(hashCtxRes.Value()));
    if (!hashKey2Res.HasValue())
    {
        CLOG_ERROR("Cannot HashPublicKey 2");
        // api does not foresee returning an error, just return false...
        return false;
    }

    return (hashKey1Res.Value() == hashKey2Res.Value());
}

core::Result<ara::core::Vector<std::uint8_t>>
X509PublicKeyInfoImpl::encodePublicKey() const noexcept
{
    auto fmt = svc::crypto::importfmt::Format{mPublicKeyInfoProps->keySlotContentProps,
                                              svc::crypto::importfmt::Encoding::raw,
                                              true,  // is session
                                              false, // is exportable
                                              mRawKey.data(),
                                              mRawKey.size()};

    ara::core::Vector<std::uint8_t> encodedBuf;
    encodedBuf.resize(kMaxPublicKeySize);

    size_t encodingLength = 0U;
    if (!svc::crypto::importfmt::encoder::Encode(fmt,
                                                 static_cast<uint8_t*>(encodedBuf.data()),
                                                 encodedBuf.size(),
                                                 encodingLength))
    {
        return ara::core::Result<ara::core::Vector<std::uint8_t>>::FromError(
            CryptoErrc::kRuntimeFault);
    }

    if (encodingLength > kMaxPublicKeySize)
    {
        return ara::core::Result<ara::core::Vector<std::uint8_t>>::FromError(
            CryptoErrc::kInsufficientCapacity);
    }

    CLOG_INFO("encodingLength=%ld", encodingLength);

    encodedBuf.resize(encodingLength);

    return encodedBuf;
}

} // namespace x509
} // namespace crypto
} // namespace ara
