#include "certificates/certlib/wolfssl/wolfsslCertLib.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

ara::crypto::x509::Certificate::Status
wolfsslCertLib::VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
                           ara::crypto::ReadOnlyMemRegion rootCert,
                           bool skipFlag,
                           time_t rootCertCustomTime,
                           time_t userCertCustomTime,
                           ara::crypto::Serializable::FormatId formatId) const
{
    return ara::crypto::x509::Certificate::Status::kValid;
}

ara::core::Result<void>
wolfsslCertLib::DecodeCertificate(ara::crypto::ReadOnlyMemRegion rawCert,
                                  ara::crypto::ipc::certificateAttributes& decodedCert) const
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

ara::core::Result<std::vector<uint8_t>>
wolfsslCertLib::CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const
{
    std::vector<std::uint8_t> rawDerData;

    return rawDerData;
}

ara::core::Result<std::vector<uint8_t>>
wolfsslCertLib::CertificateDerToPem(ara::crypto::ReadOnlyMemRegion rawDerCert) const
{
    std::vector<std::uint8_t> rawDerData;

    return rawDerData;
}

ara::core::Result<bool>
wolfsslCertLib::MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                                           const CertQuery& certQuery) const
{
    return false;
}

ara::core::Result<void> 
wolfsslCertLib::ParseCustomCertExtensions(ara::crypto::ReadOnlyMemRegion rawCert,
                              ara::crypto::ipc::BuffInOut_t& buffExtensionOid) const
{
    return {};
}

ara::core::Result<std::size_t> wolfsslCertLib::decodeRsaPublicKeyLength(const byte* input,
                                                                        word32 len)
{
    return ara::core::Result<std::size_t>::FromError(
        ara::crypto::CryptoErrc::kInsufficientResource);
}

} // namespace certstore
} // namespace crypto
} // namespace svc
