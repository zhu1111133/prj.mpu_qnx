#ifndef IRAMCERTCONTAINER_HPP
#define IRAMCERTCONTAINER_HPP

#include <memory>

#include <iomanip>
#include <iostream>
#include <map>

#include "ara/core/result.h"
#include "ara/crypto/common/serializable.h"
#include "certificates/config/ICertManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
using RamCertId = std::uint32_t;
class CertMaterialProperties
{
public:
    CertMaterialProperties() : mCertSlotProps{},mIsSession{false},mIsCachedCopy{false}{};

    /// @brief for certificates imported into persistent storage this attribute contains the
    /// properties of the certificate slot
    CertSlotContentProps mCertSlotProps;

    /// @brief This attribute defines whether the certificate has been imported into
    /// volatile storage. it is mutually exclusive with mIsCachedCopy. A parsed, but
    /// not yet imported, certificate, has both mIsSession, mIsCachedCopy false.
    bool mIsSession = false;

    /// @brief This attribute defines whether the certificate is a cached copy of a
    /// certificate in persistent storage. it is mutually exclusive with mIsSession
    bool mIsCachedCopy = false;
};

// This interface is added, just for dependency injection during testing.
// It's not meant to have variants.
class IRamCertContainer
{
protected:
    IRamCertContainer() = default;

public:
    IRamCertContainer(IRamCertContainer&&) = delete;
    IRamCertContainer& operator=(IRamCertContainer&&) = delete;
    IRamCertContainer(const IRamCertContainer&) = delete;
    virtual ~IRamCertContainer() = default;
    IRamCertContainer& operator=(const IRamCertContainer&) = delete;

    class CertificateTableRow;
    using CertificateReferenceCount = std::uint32_t;

    // Insert existing elements
    virtual ara::core::Result<RamCertId> Insert(ara::crypto::ReadOnlyMemRegion serializedCert,
                                                const CertificateTableRow& certTableRow) = 0;
    // Find cert material (Only RO elements) ..
    virtual ara::core::Result<ara::crypto::ReadOnlyMemRegion>
    GetCertMaterial(RamCertId ramCertId) const = 0;
    virtual ara::core::Result<ara::crypto::Serializable::FormatId>
    GetCertFormat(RamCertId ramCertId) const = 0;

    virtual ara::core::Result<RamCertId> FindCert(const CertQuery& certQuery) const = 0;

    // Allocate empty RW element ..
    virtual ara::core::Result<RamCertId> AllocateElement(const size_t len = 0U) = 0;

    // Modify elements (Only RW elements) ..
    virtual ara::core::Result<void> SetValue(RamCertId ramCertId,
                                             ara::crypto::ReadOnlyMemRegion serializedCert,
                                             ara::crypto::Serializable::FormatId formatId) = 0;

    virtual ara::core::Result<void> PopulateFromCertSlot(RamCertId ramCertId,
                                                         CertSlotId certSlotId,
                                                         CertMaterialProperties& propsToBeSet) = 0;
    virtual ara::core::Result<void> SetContentProps(RamCertId ramCertId,
                                                    const CertMaterialProperties props) = 0;
    // RW / RO state handling ..
    virtual ara::core::Result<void> MarkElementReadOnly(RamCertId ramCertId) = 0;
    virtual ara::core::Result<bool> IsElementReadOnly(RamCertId ramCertId) const = 0;

    // Management operations ..
    virtual ara::core::Result<void> DecrementRefCountAll() = 0;
    virtual ara::core::Result<void> IncrementRefCount(RamCertId ramCertId) = 0;
    virtual ara::core::Result<void> DecrementRefCount(RamCertId ramCertId) = 0;

    // New ..
    virtual ara::core::Result<bool> IsElementEmpty(RamCertId ramCertId) const = 0;
    virtual ara::core::Result<CertMaterialProperties>
    GetContentProps(RamCertId ramCertId) const = 0;
};

class IRamCertContainer::CertificateTableRow
{
public:
    CertificateTableRow():
        mRefCount{0U},
        mContentProps{},
        mCertificate{},
        mFormatId{ara::crypto::Serializable::kFormatDerEncoded},
        mReadOnly{false} {};

    // fluent setters to construct a CertificateTableRow
    CertificateTableRow& SetContentProps(CertMaterialProperties contentProps)
    {
        mContentProps = contentProps;
        return *this;
    }

    CertificateTableRow& SetFormatId(ara::crypto::Serializable::FormatId formatId)
    {
        mFormatId = formatId;
        return *this;
    }

    CertificateTableRow& SetReadOnly(bool readOnly)
    {
        mReadOnly = readOnly;
        return *this;
    }

    CertificateReferenceCount mRefCount;
    CertMaterialProperties mContentProps;
    ara::crypto::ReadWriteMemRegion mCertificate;
    ara::crypto::Serializable::FormatId mFormatId;
    bool mReadOnly;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
