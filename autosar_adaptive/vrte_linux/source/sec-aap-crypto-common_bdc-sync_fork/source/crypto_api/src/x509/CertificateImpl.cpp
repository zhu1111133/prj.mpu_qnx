#include "x509/CertificateImpl.hpp"

#include "CryptoLog.hpp"

#include <iomanip>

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
CertificateImpl::CertificateImpl(X509Provider& provider,
                                 ipc::Connection::Uptr conn,
                                 uint32_t certInterfaceHandle,
                                 const ara::crypto::ipc::certificateAttributes& decodedCert):
    Certificate{},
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
    mObjX509SubjectDN{},
    mPublicKeyInfo{},
    mRawKey{}

{
    // subject domain
    std::string subjectDn(decodedCert.subjectDn.data(),
                          decodedCert.subjectDn.data() +
                              decodedCert.subjectDn.size() / sizeof(decodedCert.subjectDn[0U]));

    auto subjectDnImpl = std::make_unique<X509DNImpl>(provider);
    ara::core::StringView t{subjectDn};
    subjectDnImpl->SetDn(t);
    mObjX509SubjectDN = std::move(subjectDnImpl);

    // Issuer domain
    std::string issuerDn(decodedCert.issuerDn.data(),
                         decodedCert.issuerDn.data() +
                            decodedCert.issuerDn.size() / sizeof(decodedCert.issuerDn[0U]));

    // X509DNImpl issuerDnImpl{provider};
    auto issuerDnImpl = std::make_unique<X509DNImpl>(provider);
    issuerDnImpl->SetDn(ara::core::StringView{issuerDn});
    mObjX509IssuerDN = std::move(issuerDnImpl);

    // serial number
    mSerialNumber.clear();
    for (size_t i = 0U; i < decodedCert.serialNumberSize; i++)
    {
        core::Byte objByte(decodedCert.serialNumber.at(i));
        mSerialNumber.push_back(objByte);
    }

    // subject KeyID
    mSubjectKeyId.clear();
    for (size_t i = 0U; i < decodedCert.subjectKeyIdSize; i++)
    {
        core::Byte objByteSub(decodedCert.subjectKeyId.at(i));
        mSubjectKeyId.push_back(objByteSub);
    }

    // Authority KeyID
    mAuthorityKeyId.clear();
    for (size_t i = 0U; i < decodedCert.authorityKeyIdSize; i++)
    {
        core::Byte objByteAuth(decodedCert.authorityKeyId.at(i));
        mAuthorityKeyId.push_back(objByteAuth);
    }

    // raw key
    mRawKey.clear();
    for (size_t i = 0U; i < decodedCert.rawKeySize; i++)
    {
        std::uint8_t rawKeyOctet(decodedCert.rawKey.at(i));
        mRawKey.push_back(rawKeyOctet);
    }
}

CertificateImpl::~CertificateImpl()
{
    CLOG_INFO("~CertificateImpl");
    mCertHandler.ReleaseCertInterface(mCertInterfaceHandle);
}

core::Result<core::Vector<core::Byte>>
CertificateImpl::ExportPublicly(Serializable::FormatId formatId) const noexcept
{
    // todo
    static_cast<void>(formatId);
    return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrorDomain::Errc::kUnsupported);
}

X509Provider& CertificateImpl::MyProvider() const noexcept
{
    return (mX509Provider);
}

/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"it cannot be avoided, the unique_ptr will be owned by the created X509PublicKeyInfoImpl\
 object ",true) */
const X509PublicKeyInfo&
CertificateImpl::SubjectPubKey(cryp::CryptoProvider::Uptr cryptoProvider) const noexcept
{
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
    if (publicKeyProps)
    {
        publicKeyProps->keySlotContentProps.mContentAllowedUsage =
            kAllowSignature | kAllowVerification | kAllowDataDecryption | kAllowDataEncryption |
            kAllowKeyAgreement;
        publicKeyProps->keySlotContentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        // since key is session and cannot be exported, all mObjectUid are 0
        publicKeyProps->keySlotContentProps.mObjectUid.mGeneratorUid.mQwordLs = 0ULL;
        publicKeyProps->keySlotContentProps.mObjectUid.mGeneratorUid.mQwordMs = 0ULL;
        publicKeyProps->keySlotContentProps.mObjectUid.mVersionStamp = 0U;
        publicKeyProps->keySlotContentProps.mAlgId = mAlgId;
        publicKeyProps->keySlotContentProps.mObjectSize = mRawKey.size();
        publicKeyProps->hashAlgId = mHashAlgId;
        publicKeyProps->signatureAlgId = mSignatureAlgId;
        publicKeyProps->hashSize = mHashSize;
        publicKeyProps->signatureSize = mSignatureSize;

        auto publicKeyInfo = X509PublicKeyInfoImpl::Uptrc{
            std::make_unique<X509PublicKeyInfoImpl>(std::move(cryptoProvider),
                                                    std::move(publicKeyProps),
                                                    mRawKey)};

        mPublicKeyInfo.push_back(std::move(publicKeyInfo));
    }
    return *(mPublicKeyInfo.back());
}

const X509DN& CertificateImpl::SubjectDn() const noexcept
{
    if (mObjX509SubjectDN->GetDnString().HasValue())
    {
        CLOG_INFO("SubjectDn: %s", mObjX509SubjectDN->GetDnString().Value().c_str());
    }
    return *mObjX509SubjectDN;
}

bool CertificateImpl::IsCa() const noexcept
{
    return false;
}

std::uint32_t CertificateImpl::GetPathLimit() const noexcept
{
    return 0U;
}

BasicCertInfo::KeyConstraints CertificateImpl::GetConstraints() const noexcept
{
    return 0U;
}

std::uint32_t CertificateImpl::X509Version() const noexcept
{
    CLOG_INFO("X509Version: %u", mVersion);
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
    CLOG_INFO("Start time: %ld", mStartTime);
    return mStartTime;
}

time_t CertificateImpl::EndTime() const noexcept
{
    CLOG_INFO("End time: %ld", mEndTime);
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
};

} // namespace x509
} // namespace crypto
} // namespace ara
