#ifndef opensslCertLib_HPP
#define opensslCertLib_HPP

#include "ara/crypto/common/crypto_error_domain.h"
#include "certificates/certlib/ICertLib.hpp"
namespace svc
{
namespace crypto
{
namespace certstore
{

class opensslCertLib : public ICertLib
{
public:
    ara::crypto::x509::Certificate::Status
    VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
               ara::crypto::ReadOnlyMemRegion rootCert,
               bool skipFlag,
               time_t rootCertCustomTime,
               time_t userCertCustomTime,
               ara::crypto::Serializable::FormatId formatId =
                   ara::crypto::Serializable::kFormatDerEncoded) const override;
    ara::core::Result<void>
    DecodeCertificate(ara::crypto::ReadOnlyMemRegion rawCert,
                      ara::crypto::ipc::certificateAttributes& decodedCert) const override;

    ara::core::Result<std::vector<uint8_t>>
    CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const override;

    ara::core::Result<std::vector<uint8_t>>
    CertificateDerToPem(ara::crypto::ReadOnlyMemRegion rawPemCert) const override;

    ara::core::Result<bool> MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                                                       const CertQuery& certQuery) const override;

    ara::core::Result<void> 
    ParseCustomCertExtensions(ara::crypto::ReadOnlyMemRegion rawCert,
                              ara::crypto::ipc::BuffInOut_t& buffExtensionOid) const override;

};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
