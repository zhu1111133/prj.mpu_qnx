#include "OpenSSLCertLib.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

ara::crypto::x509::Certificate::Status
opensslCertLib::VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
                           ara::crypto::ReadOnlyMemRegion rootcert,
                           bool skipFlag,
                           time_t rootCertCustomTime,
                           time_t userCertCustomTime,
                           ara::crypto::Serializable::FormatId formatId) const
{
    return ara::crypto::x509::Certificate::Status::kUnknown;
}

ara::core::Result<void>
opensslCertLib::DecodeCertificate(ara::crypto::ReadOnlyMemRegion rawCert,
                                  ara::crypto::ipc::certificateAttributes& decodedCert) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

ara::core::Result<std::vector<uint8_t>>
opensslCertLib::CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const
{
    return ara::core::Result<std::vector<std::uint8_t>>::FromError(
        ara::crypto::CryptoErrc::kInsufficientResource);
}

ara::core::Result<std::vector<uint8_t>>
opensslCertLib::CertificateDerToPem(ara::crypto::ReadOnlyMemRegion rawDerCert) const
{
    return ara::core::Result<std::vector<std::uint8_t>>::FromError(
        ara::crypto::CryptoErrc::kInsufficientResource);
}

ara::core::Result<bool>
opensslCertLib::MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                                           const CertQuery& certQuery) const
{
    return false;
}

ara::core::Result<void>
opensslCertLib::ParseCustomCertExtensions(ara::crypto::ReadOnlyMemRegion rawCert,
                                          ara::crypto::ipc::BuffInOut_t& buffExtensionOid) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}


} // namespace certstore
} // namespace crypto
} // namespace svc
