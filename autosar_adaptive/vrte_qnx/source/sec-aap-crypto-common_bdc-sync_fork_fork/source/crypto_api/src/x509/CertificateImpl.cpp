//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#include "x509/CertificateImpl.hpp"

#include "CryptoLog.hpp"

#include <iomanip>

#include "ObjectAllocator.hpp"

#include "ara/crypto/common/entry_point.h"
#include "IpcConnectionHelper.hpp"
#include "CryptoProviderImpl.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
/* RULECHECKER_comment(5, 1, check_max_parameters,
"OK in this time for clarity. Not directly called by user, just by factory.",true) */
/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"CertificateImpl has to take ownership of the unique_ptrs created by the factory in \
CertificateCreator::CreateCertificate. ", true) */
CertificateImpl::CertificateImpl(
    X509Provider& provider,
    ipc::Connection::Uptr conn,
    uint32_t certInterfaceHandle,
    const ara::crypto::ipc::certificateAttributes& decodedCert):
    Certificate{},
    mObjX509SubjectDN{},
    mConn{std::move(conn)},
    mCertHandler(*mConn),
    mCertInterfaceHandle(certInterfaceHandle),
    mX509Provider{provider},
    mStartTime{decodedCert.startTime},
    mEndTime{decodedCert.endTime},
    mSerialNumber{0},
    mAuthorityKeyId{},
    mSubjectKeyId{},
    mVersion{decodedCert.x509Version},
    mAlgId{decodedCert.algId},
    mHashAlgId{decodedCert.hashAlgId},
    mSignatureAlgId{decodedCert.signatureAlgId},
    mHashSize{decodedCert.hashSize},
    mSignatureSize{decodedCert.signatureSize},
    mStatus{Certificate::Status::kUnknown},
    m_IsRoot{false},
    mObjX509IssuerDN{},
    mPublicKeyInfo{},
    mRawKey{},
    m_IsCa{decodedCert.isCA}

{
    // subject domain
    // clang-format off
    // RULECHECKER_comment(5, 1, check_function_return_unused, "Function return value not used", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto subjectDnImpl = std::make_unique<X509DNImpl>(provider);
    // clang-format off
    // RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "Here reinterpret_cast needed to convert type of the subjectDn.data() to const char*", true)
    // clang-format on
    ara::core::StringView t{reinterpret_cast<const char*>(decodedCert.subjectDn.data()), decodedCert.subjectDnSize};
    subjectDnImpl->SetDn(t);
    mObjX509SubjectDN = std::move(subjectDnImpl);

    // Issuer domain
    // X509DNImpl issuerDnImpl{provider};
    // clang-format off
    // RULECHECKER_comment(4, 1, check_function_return_unused, "Function return value not used", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto issuerDnImpl = std::make_unique<X509DNImpl>(provider);
    // clang-format off
    // RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "Here reinterpret_cast needed to convert type of the subjectDn.data() to const char*", true)
    // clang-format on
    issuerDnImpl->SetDn(ara::core::StringView{reinterpret_cast<const char*>(decodedCert.issuerDn.data()), decodedCert.issuerDnSize});
    mObjX509IssuerDN = std::move(issuerDnImpl);

    // serial number
    mSerialNumber.clear();
    for (size_t i{0U}; i < decodedCert.serialNumberSize; i++)
    {
        core::Byte objByte{decodedCert.serialNumber.at(i)};
        mSerialNumber.push_back(objByte);
    }

    // subject KeyID
    mSubjectKeyId.clear();
    for (size_t i{0U}; i < decodedCert.subjectKeyIdSize; i++)
    {
        core::Byte objByteSub{decodedCert.subjectKeyId.at(i)};
        mSubjectKeyId.push_back(objByteSub);
    }

    // Authority KeyID
    mAuthorityKeyId.clear();
    for (size_t i{0U}; i < decodedCert.authorityKeyIdSize; i++)
    {
        core::Byte objByteAuth{decodedCert.authorityKeyId.at(i)};
        mAuthorityKeyId.push_back(objByteAuth);
    }

    // raw key
    mRawKey.clear();
    for (size_t i{0U}; i < decodedCert.rawKeySize; i++)
    {
        std::uint8_t rawKeyOctet{decodedCert.rawKey.at(i)};
        mRawKey.push_back(rawKeyOctet);
    }
}

CertificateImpl::~CertificateImpl()
{
    // clang-format off
// RULECHECKER_comment(3, 1, check_function_return_unused, "Function return value not used", true)
    // clang-format on
    LOG_INFO << "~CertificateImpl";
    mCertHandler.ReleaseCertInterface(mCertInterfaceHandle);
}

core::Result<core::Vector<core::Byte>>
CertificateImpl::ExportPublicly(Serializable::FormatId formatId) const noexcept
{
    if (!((formatId == kFormatDefault) || (formatId == kFormatRawValueOnly) ||
          (formatId == kFormatDerEncoded) || (formatId == kFormatPemEncoded)))
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUnknownIdentifier);
    }

    if ((formatId == kFormatDefault) || (formatId == kFormatRawValueOnly))
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUnsupportedFormat);
    }
    // clang-format off
    // RULECHECKER_comment(4, 1, check_reinterpret_cast_extended, "Here reinterpret_cast needed to convert type of the serialNumber.data() to const uint8_t*", true)
    // clang-format on
    auto result = SerialNumber();
    ara::core::Vector<ara::core::Byte> serialNumber = result.Value();
    // clang-format off
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Here reinterpret_cast needed to convert type of the serialNumber.data() to const uint8_t*", true)
    // clang-format on
    ReadOnlyMemRegion serialNumberSpan(reinterpret_cast<const std::uint8_t*>(serialNumber.data()), serialNumber.size());

    return mCertHandler.ExportPublicly(mCertInterfaceHandle, formatId, serialNumberSpan, IssuerDn());
}

X509Provider& CertificateImpl::MyProvider() const noexcept
{
    return (mX509Provider);
}

/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"it cannot be avoided, the unique_ptr will be owned by the created X509PublicKeyInfoImpl\
 object ",true) */
ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>
CertificateImpl::SubjectPubKey(cryp::CryptoProvider::Uptr cryptoProvider) const noexcept
{
    // If cryptoProvider is nullptr, use default cryptoprovider
    if ((cryptoProvider == nullptr))
    {
        LOG_ERROR << "cryptoProvider is nullptr";
        // coverity[autosar_cpp14_a7_1_5_violation] variable serviceProvider has the same type as return type of a function call
        const auto serviceProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
        auto connection = NewIpcConnection(ipc::CtxID::CryptoProvider, serviceProvider);
        if (!connection)
        {
            LOG_ERROR << "Failed to create ipc connection" << connection.Error().Message();
            return ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>::FromError(connection.Error());
        }
        cryptoProvider = std::make_unique<cryp::CryptoProviderImpl>(serviceProvider,
                                                      std::move(connection).Value());

    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto publicKeyProps = std::unique_ptr<X509PublicKeyInfoImpl::PublicKeyInfoProps>{
        std::make_unique<X509PublicKeyInfoImpl::PublicKeyInfoProps>()};

    // todo: KeyUsage is defined in the key usage extension, which is not yet implemented
    // possible values are:
    //    digitalSignature        (0),
    //    nonRepudiation          (1), -- recent editions of X.509 have
    //                         -- renamed this bit to contentCommitment
    //    keyEncipherment         (2),
    //    dataEncipherment        (3),
    //    keyAgreement            (4),
    //    keyCertSign             (5),
    //    cRLSign                 (6),
    //    encipherOnly            (7),
    //    decipherOnly            (8)

    // unique_ptr::bool Returns whether an object is currently managed by the unique_ptr

    publicKeyProps->keySlotContentProps.mContentAllowedUsage =
        kAllowSignature | kAllowVerification | kAllowDataDecryption | kAllowDataEncryption |
        kAllowKeyAgreement;
    publicKeyProps->keySlotContentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
    // since key is session and cannot be exported, all mObjectUid are 0
    const std::uint64_t mObjectUid_mQwordLs_value{0ULL};
    const std::uint64_t mObjectUid_mQwordMs_value{0ULL};
    const std::uint64_t mObjectUid_mVersionStamp_value{0ULL};
    publicKeyProps->keySlotContentProps.mObjectUid.mGeneratorUid.mQwordLs = mObjectUid_mQwordLs_value;
    publicKeyProps->keySlotContentProps.mObjectUid.mGeneratorUid.mQwordMs = mObjectUid_mQwordMs_value;
    publicKeyProps->keySlotContentProps.mObjectUid.mVersionStamp = mObjectUid_mVersionStamp_value;
    publicKeyProps->keySlotContentProps.mAlgId = mAlgId;
    publicKeyProps->keySlotContentProps.mObjectSize = mRawKey.size();
    publicKeyProps->hashAlgId = mHashAlgId;
    publicKeyProps->signatureAlgId = mSignatureAlgId;
    publicKeyProps->hashSize = mHashSize;
    publicKeyProps->signatureSize = mSignatureSize;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto publicKeyInfo = X509PublicKeyInfoImpl::Uptrc{
        std::make_unique<X509PublicKeyInfoImpl>(std::move(cryptoProvider),
                                                std::move(publicKeyProps),
                                                mRawKey)};

    if(!publicKeyInfo)
    {
        return core::Result<std::reference_wrapper<const X509PublicKeyInfo>>::FromError(CryptoErrorDomain::Errc::kBusyResource);
    }                                            

    mPublicKeyInfo.push_back(std::move(publicKeyInfo));

    return ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>::FromValue(std::cref(*(mPublicKeyInfo.back())));
}

const X509DN& CertificateImpl::SubjectDn() const noexcept
{
    if (mObjX509SubjectDN->GetDnString().HasValue())
    {
        LOG_INFO << "SubjectDn: " <<  mObjX509SubjectDN->GetDnString().Value().c_str();
    }
    return *mObjX509SubjectDN;
}

bool CertificateImpl::IsCa() const noexcept
{
    return m_IsCa;
}

std::uint32_t CertificateImpl::GetPathLimit() const noexcept
{
    const std::uint32_t GetPathLimit_value{0U};
    return GetPathLimit_value;
}

BasicCertInfo::KeyConstraints CertificateImpl::GetConstraints() const noexcept
{
    const std::uint32_t GetConstraints_value{0U};
    return  GetConstraints_value;
}

std::uint32_t CertificateImpl::X509Version() const noexcept
{
    LOG_INFO << "X509Version: " << mVersion;
    return mVersion;
}

bool CertificateImpl::IsRoot() const noexcept
{
    return m_IsRoot;
}

const X509DN& CertificateImpl::IssuerDn() const
{
    return *mObjX509IssuerDN;
}

core::Result<core::Vector<core::Byte>> CertificateImpl::SerialNumber() const noexcept
{
    return core::Result<core::Vector<core::Byte>>::FromValue(mSerialNumber);
}

core::Result<core::Vector<core::Byte>> CertificateImpl::AuthorityKeyId() const noexcept
{
    return core::Result<core::Vector<core::Byte>>::FromValue(mAuthorityKeyId);
}

core::Result<core::Vector<core::Byte>> CertificateImpl::SubjectKeyId() const noexcept
{
    return core::Result<core::Vector<core::Byte>>::FromValue(mSubjectKeyId);
}

time_t CertificateImpl::StartTime() const noexcept
{
    LOG_INFO << "Start time: " <<  mStartTime;
    return mStartTime;
}

time_t CertificateImpl::EndTime() const noexcept
{
    LOG_INFO << "End time: " << mEndTime;
    return mEndTime;
}

/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
bool CertificateImpl::VerifyMe(ara::core::Optional<const Certificate::Uptr> caCert) const noexcept
{
    static_cast<void>(caCert);
    return false;
}

core::Result<std::size_t>
CertificateImpl::GetFingerprint(ReadWriteMemRegion fingerprint,
                                cryp::HashFunctionCtx& hashCtx) const noexcept
{
    static_cast<void>(fingerprint);
    static_cast<void>(hashCtx);
    return 0;
}

Certificate::Status CertificateImpl::GetStatus() const noexcept
{
    return mStatus;
}

void CertificateImpl::SetStatus(Certificate::Status status) noexcept
{
    mStatus = status;
}

uint32_t CertificateImpl::GetCertInterfaceHandle() const noexcept
{
    return mCertInterfaceHandle;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* CertificateImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoX509Impl(count);
}

void CertificateImpl::operator delete(void* ptr) noexcept
{
    GetObjectAllocator().FreeCryptoX509Impl(ptr);
}

uint32_t CertificateImpl::GetSkipValidityDateCheck() const noexcept
{
    return mValidationFlag;
}


time_t CertificateImpl::GetCertUseTimeValue() const noexcept
{
    return mCurrentTime;
}

void CertificateImpl::skipValidityDateCheck(X509CustomExtensionsParser::Oid oid) noexcept
{
    mValidationFlag = false;
    auto flag = mX509Provider.skipValidityDateCheck(oid);
    mValidationFlag = static_cast<bool>(flag.Value());
}


void CertificateImpl::CertUseTimeValue(time_t currentTime) noexcept
{
    mCurrentTime = currentTime;
}

void CertificateImpl::ResetSkipCheckTimeValidation() noexcept
{
   mCurrentTime = 0;
   mValidationFlag = false;
}

} // namespace x509
} // namespace crypto
} // namespace ara
