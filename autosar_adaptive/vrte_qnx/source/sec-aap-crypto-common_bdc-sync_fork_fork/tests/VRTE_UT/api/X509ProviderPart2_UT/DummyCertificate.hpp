#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_STUBCERTIFICATE_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_STUBCERTIFICATE_HPP_

#include "ara/crypto/x509/certificate.h"
#include "gmock/gmock.h"

namespace ara
{
namespace crypto
{
namespace x509
{
namespace ut
{
class DummyCertificate : public Certificate
{
public:
    core::Result<core::Vector<core::Byte>>
    ExportPublicly(Serializable::FormatId formatId) const noexcept
    {
        return core::Result<core::Vector<core::Byte>>::FromError(
            CryptoErrorDomain::Errc::kUnsupported);
    }

    X509Provider& MyProvider() const noexcept
    {
        X509Provider* x509Provider = nullptr;
        return *x509Provider;
    }

    ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>> SubjectPubKey(cryp::CryptoProvider::Uptr cryptoProvider) const noexcept
    {
        X509PublicKeyInfo* x509PublicKeyInfo = nullptr;
        return ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>::FromValue(std::cref(*(x509PublicKeyInfo)));
    }

    const X509DN& SubjectDn() const noexcept
    {
        X509DN* x509DN = nullptr;
        return *x509DN;
    }

    bool IsCa() const noexcept
    {
        return false;
    }

    std::uint32_t GetPathLimit() const noexcept
    {
        return 0U;
    }

    BasicCertInfo::KeyConstraints GetConstraints() const noexcept
    {
        return 0U;
    }

    std::uint32_t X509Version() const noexcept
    {
        return 0;
    }

    bool IsRoot() const noexcept
    {
        return true;
    }

    const X509DN& IssuerDn() const
    {
        X509DN* x509DN = nullptr;
        return *x509DN;
    }

    core::Result<core::Vector<core::Byte>> SerialNumber() const noexcept
    {
        return core::Result<core::Vector<core::Byte>>::FromError(
            CryptoErrorDomain::Errc::kUnsupported);
        ;
    }

    core::Result<core::Vector<core::Byte>> AuthorityKeyId() const noexcept
    {
        return core::Result<core::Vector<core::Byte>>::FromError(
            CryptoErrorDomain::Errc::kUnsupported);
    }

    core::Result<core::Vector<core::Byte>> SubjectKeyId() const noexcept
    {
        return core::Result<core::Vector<core::Byte>>::FromError(
            CryptoErrorDomain::Errc::kUnsupported);
    }

    time_t StartTime() const noexcept
    {
        return 0;
    }

    time_t EndTime() const noexcept
    {
        return 5;
    }

    bool VerifyMe(ara::core::Optional<const Certificate::Uptr> caCert) const noexcept
    {
        static_cast<void>(caCert);
        return false;
    }

    core::Result<std::size_t> GetFingerprint(ReadWriteMemRegion fingerprint,
                                             cryp::HashFunctionCtx& hashCtx) const noexcept
    {
        static_cast<void>(fingerprint);
        static_cast<void>(hashCtx);
        return 0;
    }

    Certificate::Status GetStatus() const noexcept
    {
        return Certificate::Status::kUnknown;
    }

    void SetStatus(Certificate::Status status) noexcept
    {
    }

    uint32_t GetCertInterfaceHandle() const noexcept
    {
        return 0;
    }

    void skipValidityDateCheck(X509CustomExtensionsParser::Oid oid) noexcept
    {

    }

    void CertUseTimeValue(time_t CurrentTime) noexcept
    {

    }

    void ResetSkipCheckTimeValidation() noexcept
    {

    };
};

} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara

#endif // SRC_CRYPTO_API_UNIT_TESTS_MOCKS_STUBCERTIFICATE_HPP_
