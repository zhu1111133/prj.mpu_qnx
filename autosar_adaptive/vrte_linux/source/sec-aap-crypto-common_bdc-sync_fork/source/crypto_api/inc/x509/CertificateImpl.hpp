#ifndef SOURCE_CRYPTO_API_INC_CERTIFICATEIMPL
#define SOURCE_CRYPTO_API_INC_CERTIFICATEIMPL

#include "ara/crypto/x509/certificate.h"
#include "x509/CertificateHandler.hpp"
#include "x509/X509DNImpl.hpp"
#include "x509/X509PublicKeyInfoImpl.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
class CertificateImpl : public Certificate
{
public:
    using Uptr = std::unique_ptr<CertificateImpl>;

    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
    "fine here because CertificateImpl needs to take over ownership of the unique_ptr,\
    which is created by the factory CertificateCreator", true) */
    CertificateImpl(X509Provider& provider,
                    ipc::Connection::Uptr conn,
                    uint32_t certInterfaceHandle,
                    const ara::crypto::ipc::certificateAttributes& decodedCert);
    CertificateImpl(const CertificateImpl&) = delete;
    CertificateImpl(CertificateImpl&&) = delete;
    CertificateImpl& operator=(const CertificateImpl&) = delete;
    CertificateImpl& operator=(CertificateImpl&&) = delete;

    ~CertificateImpl() override;
    // Serializable
    core::Result<core::Vector<core::Byte>>
    ExportPublicly(FormatId formatId = kFormatDefault) const noexcept override;

    // X509Object
    X509Provider& MyProvider() const noexcept override;

    // BasicCertInfo
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    const X509PublicKeyInfo&
    SubjectPubKey(cryp::CryptoProvider::Uptr cryptoProvider = nullptr) const noexcept override;

    const X509DN& SubjectDn() const noexcept override;
    bool IsCa() const noexcept override;
    std::uint32_t GetPathLimit() const noexcept override;
    KeyConstraints GetConstraints() const noexcept override;

    // Certificate

    /// @brief Version This field describes the version of the encoded certificate.  When
    /// extensions are used, as expected in this profile, version MUST be 3 (value is 2).  If no
    /// extensions are present, but a UniqueIdentifier is present, the version SHOULD be 2 (value is
    /// 1); however, the version MAY be 3.  If only basic fields are present, the version SHOULD be
    /// 1 (the value is omitted from the certificate as the default    value); however, the version
    /// MAY be 2 or 3.    Implementations SHOULD be prepared to accept any version certificate. At a
    /// minimum, conforming implementations MUST recognize version 3 certificates. Generation of
    /// version 2 certificates is not expected by implementations based on this profile.
    std::uint32_t X509Version() const noexcept override;

    bool IsRoot() const noexcept override;
    const X509DN& IssuerDn() const override;
    time_t StartTime() const noexcept override;
    time_t EndTime() const noexcept override;
    core::Result<core::Vector<core::Byte>> SerialNumber() const noexcept override;
    core::Result<core::Vector<core::Byte>> AuthorityKeyId() const noexcept override;
    core::Result<core::Vector<core::Byte>> SubjectKeyId() const noexcept override;
    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    bool VerifyMe(ara::core::Optional<const Certificate::Uptr> caCert) const noexcept override;
    core::Result<std::size_t>
    GetFingerprint(ReadWriteMemRegion fingerprint,
                   cryp::HashFunctionCtx& hashCtx) const noexcept override;
    Certificate::Status GetStatus() const noexcept override;
    void SetStatus(Certificate::Status status) noexcept;

    uint32_t GetCertInterfaceHandle() const noexcept;

private:
    ipc::Connection::Uptr mConn;
    CertificateHandler mCertHandler;
    uint32_t mCertInterfaceHandle;
    X509Provider& mX509Provider;
    const time_t mStartTime;
    const time_t mEndTime;
    core::Vector<core::Byte> mSerialNumber;
    core::Vector<core::Byte> mAuthorityKeyId;
    core::Vector<core::Byte> mSubjectKeyId;
    std::uint32_t mVersion;
    const ara::crypto::CryptoAlgId mAlgId;
    const cryp::CryptoPrimitiveId::AlgId mHashAlgId;
    const cryp::CryptoPrimitiveId::AlgId mSignatureAlgId;
    size_t mHashSize;
    size_t mSignatureSize;
    Certificate::Status mStatus;
    bool m_IsRoot = false;
    X509DN::Uptrc mObjX509IssuerDN;
    X509DN::Uptrc mObjX509SubjectDN;
    mutable std::vector<ara::crypto::x509::X509PublicKeyInfoImpl::Uptrc> mPublicKeyInfo;
    ara::core::Vector<std::uint8_t> mRawKey;
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif /* SOURCE_CRYPTO_API_INC_CERTIFICATEIMPL */
