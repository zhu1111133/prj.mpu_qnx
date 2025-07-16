//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================================

#include "x509/X509PublicKeyInfoImpl.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "CryptoLog.hpp"
#include "importfmt_xaap/Encoder.hpp"
#include "ObjectAllocator.hpp"
#include "AlgId.hpp"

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
    LOG_INFO << "Destructor Called " <<  "~X509PublicKeyInfoImpl";
}

core::Result<core::Vector<core::Byte>>
X509PublicKeyInfoImpl::ExportPublicly(ara::crypto::Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(formatId);
    return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrorDomain::Errc::kUnsupported);
}

cryp::CryptoPrimitiveId::Uptrc X509PublicKeyInfoImpl::GetAlgorithmId()
{
    LOG_INFO << "GetAlgorithmId: " << mPublicKeyInfoProps->keySlotContentProps.mAlgId;
    ara::crypto::cryp::CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<ara::crypto::cryp::CryptoPrimitiveIdImpl>(
            mPublicKeyInfoProps->signatureAlgId)};
    return aPrimitive;
}

std::size_t X509PublicKeyInfoImpl::GetRequiredHashSize() const noexcept
{
    LOG_INFO << "GetRequiredHashSize: " << mPublicKeyInfoProps->hashSize;
    return mPublicKeyInfoProps->hashSize;
}

CryptoAlgId X509PublicKeyInfoImpl::GetRequiredHashAlgId() const noexcept
{
    LOG_INFO << "GetRequiredHashAlgId: " << mPublicKeyInfoProps->hashAlgId;
    return mPublicKeyInfoProps->hashAlgId;
}

std::size_t X509PublicKeyInfoImpl::GetSignatureSize() const noexcept
{
    LOG_INFO << "GetSignatureSize: " << mPublicKeyInfoProps->signatureSize;
    return mPublicKeyInfoProps->signatureSize;
}

core::Result<cryp::PublicKey::Uptrc> X509PublicKeyInfoImpl::GetPublicKey() const noexcept
{
    if (!mKeyContainer)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto encodedKeyRes = encodePublicKey();
        if (!encodedKeyRes.HasValue())
        {
            LOG_ERROR << "Cannot encodePublicKey";
            return ara::core::Result<cryp::PublicKey::Uptrc>::FromError(encodedKeyRes.Error());
        }
        LOG_INFO << "encodingSize= " << encodedKeyRes.Value().size();
        ara::crypto::ReadOnlyMemRegion inData{encodedKeyRes.Value().data(),
                                              encodedKeyRes.Value().size()};

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto containerRes = mProvider->AllocVolatileContainer(encodedKeyRes.Value().size());

        if (!containerRes.HasValue())
        {
            LOG_ERROR << "Cannot AllocVolatileContainer";
            return ara::core::Result<cryp::PublicKey::Uptrc>::FromError(containerRes.Error());
        }
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto& ioi = containerRes.Value()->GetIOInterface();

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto importRes =
            mProvider->ImportPublicObject(ioi, inData, ara::crypto::CryptoObjectType::kUndefined);

        if (!importRes.HasValue())
        {
            LOG_ERROR << "Cannot ImportPublicObject";
            return ara::core::Result<cryp::PublicKey::Uptrc>::FromError(importRes.Error());
        }

        mKeyContainer = std::move(containerRes).Value();
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& ioi = mKeyContainer->GetIOInterface();
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto publicKeyRes = mProvider->LoadPublicKey(ioi);

    return publicKeyRes;
}

bool X509PublicKeyInfoImpl::IsSameKey(const cryp::PublicKey& publicKey) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto publicKeyRes = GetPublicKey();
    if (!publicKeyRes.HasValue())
    {
        LOG_ERROR << "Cannot GetPublicKey";
        // api does not foresee returning an error, just return false...
        return false;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto algId = mProvider->ConvertToAlgId(static_cast<ara::core::StringView>("SHA-256"));
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto hashCtxRes = mProvider->CreateHashFunctionCtx(algId);
    if (!hashCtxRes.HasValue())
    {
        LOG_ERROR << "Cannot CreateHashFunctionCtx";
        // api does not foresee returning an error, just return false...
        return false;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto hashKey1Res = publicKey.HashPublicKey(*(hashCtxRes.Value()));
    if (!hashKey1Res.HasValue())
    {
        LOG_ERROR << "Cannot HashPublicKey 1";
        // api does not foresee returning an error, just return false...
        return false;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto hashKey2Res = (*publicKeyRes.Value()).HashPublicKey(*(hashCtxRes.Value()));
    if (!hashKey2Res.HasValue())
    {
        LOG_ERROR << "Cannot HashPublicKey 2";
        // api does not foresee returning an error, just return false...
        return false;
    }

    return (hashKey1Res.Value() == hashKey2Res.Value());
}

core::Result<ara::core::Vector<std::uint8_t>>
X509PublicKeyInfoImpl::encodePublicKey() const noexcept
{
    ara::core::Vector<std::uint8_t> encodedBuf{};
    encodedBuf.resize(kMaxPublicKeySize);

    size_t encodingLength {0U};

    if(mPublicKeyInfoProps->keySlotContentProps.mAlgId == ara::crypto::KeyAlgId::kSecp256R1)
    {
        LOG_INFO << "ECDSA SECP256R1 Public key\n";
        LOG_INFO << "RAW Public KeySize Qx(32) + Qy(32) = 64\n";
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto fmt = svc::crypto::importfmt::Format{mPublicKeyInfoProps->keySlotContentProps,
                                              svc::crypto::importfmt::Encoding::raw,
                                              true,  // is session
                                              false, // is exportable
                                              mRawKey.data() + 27,
                                              // coverity[autosar_cpp14_a4_7_1_violation] mRawKey.size() will be at least 27U
                                              mRawKey.size() - 27U};
        if (!svc::crypto::importfmt::encoder::Encode(fmt, encodedBuf, encodingLength))
        {
            return ara::core::Result<ara::core::Vector<std::uint8_t>>::FromError(
                CryptoErrc::kRuntimeFault);
        }
    }
    else
    {
        LOG_INFO << "RSA Public Key\n";
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto fmt = svc::crypto::importfmt::Format{mPublicKeyInfoProps->keySlotContentProps,
                                              svc::crypto::importfmt::Encoding::der,
                                              true,  // is session
                                              false, // is exportable
                                              mRawKey.data(),
                                              mRawKey.size()};
        
        if (!svc::crypto::importfmt::encoder::Encode(fmt, encodedBuf, encodingLength))
        {
            return ara::core::Result<ara::core::Vector<std::uint8_t>>::FromError(
                CryptoErrc::kRuntimeFault);
        }
    }

    if (encodingLength > kMaxPublicKeySize)
    {
        return ara::core::Result<ara::core::Vector<std::uint8_t>>::FromError(
            CryptoErrc::kInsufficientCapacity);
    }

    LOG_INFO << "encodingLength= " << encodingLength;

    encodedBuf.resize(encodingLength);

    return encodedBuf;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* X509PublicKeyInfoImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoX509Impl(count);
}

void X509PublicKeyInfoImpl::operator delete(void* ptr) noexcept
{
    GetObjectAllocator().FreeCryptoX509Impl(ptr);
}

} // namespace x509
} // namespace crypto
} // namespace ara
