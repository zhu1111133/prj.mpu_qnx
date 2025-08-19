#include "certificates/config/CertQuery.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

/* RULECHECKER_comment(3, 1, check_min_instructions,
"check_min_instructions is not a required rule in PWI. Empty constructor should not be  \
considered as a rule violation anyway", false) */
CertQuery::CertQuery():
    mIssuerDn{ara::core::nullopt},
    mSubjectDn{ara::core::nullopt},
    mAuthorityKeyId{ara::core::nullopt},
    mSubjectKeyId{ara::core::nullopt},
    mSerialNumber{ara::core::nullopt},
    mValidityTimePoint{ara::core::nullopt}
{
}
CertQuery::Builder CertQuery::Create()
{
    return Builder{};
}

CertQuery::Builder&
CertQuery::Builder::SetIssuerDn(const ara::core::String& issuerDn)
{
    mCertQuery.mIssuerDn = issuerDn;
    return *this;
}

CertQuery::Builder&
CertQuery::Builder::SetSubjectDn(const ara::core::String& subjectDn)
{
    mCertQuery.mSubjectDn = subjectDn;
    return *this;
}

CertQuery::Builder& CertQuery::Builder::SetAuthorityKeyId(
    const ara::core::Vector<ara::core::Byte>& authorityKeyId)
{
    mCertQuery.mAuthorityKeyId = authorityKeyId;
    return *this;
}

CertQuery::Builder& CertQuery::Builder::SetSubjectKeyId(
    const ara::core::Vector<ara::core::Byte>& subjectKeyId)
{
    mCertQuery.mSubjectKeyId = subjectKeyId;
    return *this;
}

CertQuery::Builder& CertQuery::Builder::SetSerialNumber(
    const ara::core::Vector<ara::core::Byte>& serialNumber)
{
    mCertQuery.mSerialNumber = serialNumber;
    return *this;
}

CertQuery::Builder&
CertQuery::Builder::SetValidityTimePoint(time_t validityTimePoint)
{
    mCertQuery.mValidityTimePoint = validityTimePoint;
    return *this;
}

} // namespace certstore
} // namespace crypto
} // namespace svc