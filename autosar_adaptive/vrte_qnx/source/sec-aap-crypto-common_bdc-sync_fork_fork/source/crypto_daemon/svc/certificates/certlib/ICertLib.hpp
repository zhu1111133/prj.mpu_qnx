//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef ICERTLIB_HPP
#define ICERTLIB_HPP

#include "IpcCommonTypes.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/crypto/x509/certificate.h"
#include "certificates/config/CertQuery.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
class ICertLib
{
public:
    using Sptr = std::shared_ptr<ICertLib>;

    ICertLib() = default;
    virtual ~ICertLib() = default;
    ICertLib(ICertLib const&) = delete;
    ICertLib(ICertLib&&) = delete;
    ICertLib& operator=(ICertLib const&) = delete;
    ICertLib& operator=(ICertLib&&) = delete;

    virtual ara::crypto::x509::Certificate::Status
    VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
               ara::crypto::ReadOnlyMemRegion rootCert,
               bool skipFlag,
               time_t rootCertCustomTime,
               time_t userCertCustomTime,
               ara::crypto::Serializable::FormatId formatId =
                   ara::crypto::Serializable::kFormatDerEncoded) const = 0;
    virtual ara::core::Result<void>
    DecodeCertificate(ara::crypto::ReadOnlyMemRegion rawCert,
                      ara::crypto::ipc::certificateAttributes& decodedCert) const = 0;

    virtual ara::core::Result<std::vector<uint8_t>>
    CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const = 0;

    virtual ara::core::Result<std::vector<uint8_t>>
    CertificateDerToPem(ara::crypto::ReadOnlyMemRegion rawDerCert) const = 0;


    virtual ara::core::Result<bool>
    MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                               const CertQuery& certQuery) const = 0;
    
    virtual ara::core::Result<void> 
    ParseCustomCertExtensions(ara::crypto::ReadOnlyMemRegion rawCert,
                              ara::crypto::ipc::BuffInOut_t& buffExtensionOid) const = 0;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
