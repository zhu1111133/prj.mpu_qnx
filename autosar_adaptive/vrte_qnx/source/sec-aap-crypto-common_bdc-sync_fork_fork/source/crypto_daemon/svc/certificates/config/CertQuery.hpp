#ifndef CERTQUERY_HPP
#define CERTQUERY_HPP

#include "ara/core/optional.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

namespace svc
{
namespace crypto
{
namespace certstore
{
// https://hackernoon.com/design-patterns-builder-pattern-in-modern-c-x1283uy3

class CertQuery
{
    ara::core::Optional<ara::core::String> mIssuerDn;
    ara::core::Optional<ara::core::String> mSubjectDn;
    ara::core::Optional<ara::core::Vector<ara::core::Byte>> mAuthorityKeyId;
    ara::core::Optional<ara::core::Vector<ara::core::Byte>> mSubjectKeyId;
    ara::core::Optional<ara::core::Vector<ara::core::Byte>> mSerialNumber;
    ara::core::Optional<time_t> mValidityTimePoint;

public:
    CertQuery();
    class Builder;
    static Builder Create();
    const ara::core::Optional<ara::core::String>& GetIssuerDn() const
    {
        return mIssuerDn;
    }

    const ara::core::Optional<ara::core::String>& GetSubjectDn() const
    {
        return mSubjectDn;
    }

    const ara::core::Optional<ara::core::Vector<ara::core::Byte>>& GetAuthorityKeyId() const
    {
        return mAuthorityKeyId;
    }

    const ara::core::Optional<ara::core::Vector<ara::core::Byte>>& GetSubjectKeyId() const
    {
        return mSubjectKeyId;
    }

    const ara::core::Optional<ara::core::Vector<ara::core::Byte>>& GetSerialNumber() const
    {
        return mSerialNumber;
    }

    const ara::core::Optional<time_t>& GetValidityTimePoint() const
    {
        return mValidityTimePoint;
    }
};

class CertQuery::Builder
{
    CertQuery mCertQuery;

public:
    /* RULECHECKER_comment(3, 1, check_min_instructions,
    "check_min_instructions is not a required rule in PWI. Empty constructor should not be  \
    considered as a rule violation anyway", false) */
    Builder(): mCertQuery{}
    {
    }

    explicit operator CertQuery() const
    {
        return mCertQuery;
    }

    CertQuery GetQuery() const
    {
        return mCertQuery;
    }

    Builder& SetIssuerDn(const ara::core::String& issuerDn);
    Builder& SetSubjectDn(const ara::core::String& subjectDn);
    Builder& SetAuthorityKeyId(const ara::core::Vector<ara::core::Byte>& authorityKeyId);
    Builder& SetSubjectKeyId(const ara::core::Vector<ara::core::Byte>& subjectKeyId);
    Builder& SetSerialNumber(const ara::core::Vector<ara::core::Byte>& serialNumber);
    Builder& SetValidityTimePoint(time_t validityTimePoint);
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* CERTQUERY_HPP */
